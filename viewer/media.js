// One payload per moving style, shared by the globe, index, player and Python skill.
// A script tag can read a neighbouring file in browsers that block file: fetch.
// Keep a bounded cache of compressed bytes. Each video owns its own blob URL.
const clips = new Map();
function clip(x) {
  const key = x.id + '-' + x.sha256.slice(0,14);
  const cached = clips.get(key);
  if (cached) {
    clips.delete(key);
    clips.set(key, cached);
    return cached.promise;
  }
  const record = {};
  record.promise = new Promise((resolve, reject) => {
    record.resolve = resolve;
    const page = document.createElement('script');
    page.src = x.movie;
    page.async = true;
    page.onload = page.onerror = () => {
      page.remove();
      if (record.resolve) {
        clips.delete(key);
        reject(new Error('Missing clip ' + x.number));
      }
    };
    document.head.append(page);
  });
  clips.set(key, record);
  return record.promise;
}
window.atlasCloseUp = (key, data) => {
  const record = clips.get(key);
  if (!record?.resolve) return;
  const bytes = Uint8Array.fromBase64 ? Uint8Array.fromBase64(data) :
    Uint8Array.from(atob(data), c => c.charCodeAt(0));
  record.resolve(new Blob([bytes], {type:'video/mp4'}));
  record.resolve = null;
  for (const [id, entry] of clips) {
    if (clips.size <= 32) break;
    if (!entry.resolve) clips.delete(id);
  }
};
const filmSources = new WeakMap();
function detach(el) {
  const state = filmSources.get(el);
  if (state?.url) URL.revokeObjectURL(state.url);
  filmSources.delete(el);
  el.removeAttribute('src');
  el.load();
}
function attach(el, x, alternate, ready, fail) {
  detach(el);
  const state = {id:x.id};
  filmSources.set(el, state);
  if (alternate) {
    el.src = x.other.file;
    ready?.();
    return;
  }
  clip(x).then(blob => {
    if (filmSources.get(el) !== state) return;
    state.url = URL.createObjectURL(blob);
    el.src = state.url;
    ready?.();
  }, () => {
    if (filmSources.get(el) === state) fail?.();
  });
}
