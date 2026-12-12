using RGB=vector<V>;
template<class T> void boxblur(vector<T>&in,int w,int h,int r){
    if(!r)return;
    float a=1.f/(2*r+1);
    vector<T>tmp(w*h);
    // differences rather than two large accumulated integrals
    for(int y=0,k=0;y<h;y++,k+=w){
        T s=in[k]*(r+1.f);
        for(int x=1;x<=r;x++)s+=in[k+x];
        for(int x=0;x<w;x++){
            tmp[k+x]=s*a;
            s+=in[k+min(w-1,x+r+1)]-in[k+max(0,x-r)];
        }
    }
    for(int j=0;j<w;j+=128){
        T sums[128];
        int last=min(128,w-j);
        for(int x=0;x<last;x++)sums[x]=tmp[j+x]*(r+1.f);
        for(int y=1;y<=r;y++)for(int x=0;x<last;x++)sums[x]+=tmp[y*w+j+x];
        for(int y=0;y<h;y++){
            int k=min(h-1,y+r+1)*w+j,l=max(0,y-r)*w+j;
            for(int x=0;x<last;x++){
                in[y*w+j+x]=sums[x]*a;
                sums[x]+=tmp[k+x]-tmp[l+x];
            }
        }
    }
}
inline RGB halfImage(const RGB&c,int w,int h){
    RGB b(w/2*(h/2));
    for(int y=0;y<h/2;y++)for(int x=0;x<w/2;x++){
        int k=2*y*w+2*x;b[y*(w/2)+x]=(c[k]+c[k+1]+c[k+w]+c[k+w+1])*.25f;
    }
    return b;
}
