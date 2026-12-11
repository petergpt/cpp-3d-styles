# C++ 3D Styles

Coding agents are surprisingly good at making 3D films with C++. They can model a scene, light it, animate it and render every frame. Because the scene is code, you can change the timing of one movement and keep everything else in the shot.

This library gives you and your agent **[630 styles to choose from](https://cpp-3d-styles.petergostev.chatgpt.site/)**. Each one comes with a six-second film, a short recipe for the look and the C++ that made it.

## Make a film with your agent

Give your agent the link and a story. Try this prompt or swap in your own idea.

```text
Use the Code to Video (C++) skill in this repository
https://github.com/petergpt/cpp-3d-styles

Make a 12-second film. The last ferry has just left. We see its
lights receding in a puddle on the pier. A bicycle wheel rolls
up and stops. Hold for a beat. The lights come back.

Suggest a few styles and show me why you'd pick one. Once I choose,
make the film and give me the MP4 and the editable C++.
```

## What the agent does

1. **Finds a look.** It suggests a few styles and explains how each would change the feel of the film.
2. **Builds your scene.** Say you pick **#503 · Wet streets at night**. The agent studies the code behind the tram’s reflection in the clip below and adapts it to the ferry lights on the pier.
3. **Tests the shot in motion.** It renders a short preview. Can you tell the ferry is coming back without ever seeing the boat?
4. **Finishes the film.** It renders the frames, assembles the MP4, reviews the result and gives you the code so you can direct another take.

Already have a look in mind? Pick a clip in the [viewer](https://cpp-3d-styles.petergostev.chatgpt.site/), click **Copy recipe** and paste it into your prompt instead of asking for suggestions.

[![The style viewer zooms in on a rainy street. A tram passes and its headlamp ripples across the road.](docs/viewer.webp)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/demo.mp4)

[Browse the styles](https://cpp-3d-styles.petergostev.chatgpt.site/) · [Watch the 20-second demo](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/demo.mp4)

<details>
<summary>Private access, offline use and technical details</summary>

Your agent needs access to this private repository and an environment where it can run C++. If it can’t open the link, attach the [standalone skill (33 MB)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/code-to-video-cpp.zip) and ask it to use the attachment. It includes all 630 recipes and C++ projects, with two sample films.

The hosted viewer has its own access list. To browse offline, [download the complete library (1.1 GB)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/cpp-3d-styles.zip), extract it and open **index.html**.

[Agent instructions](AGENTS.md) · [Code to Video skill](skills/code-to-video-cpp/SKILL.md) · [Render a frame yourself](docs/maintainers.md#render-a-frame-yourself)

</details>
