V burnished(V p,V n,V e,V pigment,V diffuse,V local,float ao,float grain,bool silverTone){
    float x=p.x,y=p.y,z=p.z;
    float dust=noise(537*x+177*z,613*y),hair=noise(82*x,5261*y+231*z);
    float scr=ss(.802f,.953f,hair)*ss(.27f,.69f,noise(x*961,y*733));
    float g=fb(51*x+19*z,46*y),pock=noise(1340*x,1429*y+446*z);
    float pits=ss(.75f,.923f,pock*.74f+dust*.37f)*ss(.36f,.699f,g);
    float patina=ss(.547f,.777f,.61f*g+.32f*dust+.18f*pock);
    // Tarnish gathers in tool marks, at the join of the bezel and in
    // hollows between links. The exposed crests still polish up brightly.
    float dx=x+(silverTone?.904f:.701f),dy=y-(silverTone?.81f:.831f);
    float radius=sqrtf(dx*dx+dy*dy);
    float grooves=noise(radius*3672,23*dx+41*dy);
    float brassAge=sat(.91f*patina+.53f*pits+.97f*sq(1.f-ao));
    float bite=.012f+.049f*brassAge;
    n=unit(n+X*((dust-.5f)*bite+.042f*scr)+Y*((pock-.5f)*bite+.066f*scr)
             +V(dx,dy,0)*((grooves-.5f)*.48f+.86f*pits));
    V r=n*(2*dot(n,e))-e;
    float a=atan2f(r.x,r.z),b=r.y;
    float u=a+.91f*p.x+.16f*sin(6*p.y),v=b+.37f*(p.y-.8f);
    auto rect=[](float x,float c,float w,float d){return ss(w+d,w-d,abs(x-c));};
    V env=V(.024,.022,.017)*(.33f+.67f*noise(a*3,b*3));
    env+=V(.29,.164,.092)*ss(.12f,.73f,-b)*(.16f+.77f*noise(5*a,3*b));
    env+=V(.92,1.035,1.12)*ss(.65f,.954f,b)*(.51f+.36f*sinf(7*a));
    env+=V(.63,.78,.97)*rect(u,-1.036f,.361f,.063f)*rect(v,.21f,.725f,.147f);
    env+=V(.251,.313,.372)*rect(u,-.46f,.273f,.036f)*rect(v,.29f,.57f,.172f);
    env+=V(2.79,2.187,1.017)*rect(v+.221f*r.x,.53f,.057f,.033f)*rect(u,.04f,1.9f,.125f);
    env+=V(1.17,.748,.296)*rect(u,1.221f,.117f,.044f)*rect(v,.137f,.59f,.072f);
    env+=V(5.14,4.53,3.74)*rect(u,-1.296f,.027f,.017f)*rect(v,.03f,.414f,.14f);
    env+=V(3.72,2.62,1.148)*rect(v,-.427f,.024f,.017f)*rect(u,-.38f,1.05f,.09f);
    float sun=sat(dot(r,unit(V(-.652,.238,.705))));
    env+=V(3.06,2.16,1.17)*quad(quad(quad(sun)));
    V tint=silverTone?V(.642,.679,.694):V(.842,.547,.218);
    tint*=.48f+.71f*sat(pigment.x*1.7f);
    tint=mix(tint,V(.829,.857,.855),.74f*quad(1.f-sat(dot(n,e))));
    V c=env*tint*(.42f+.57f*ao)+diffuse*.168f+local*.247f;
    V oxide=silverTone?V(.094,.116,.123):mix(V(.125,.056,.021),V(.062,.074,.047),ss(.737f,.96f,brassAge)*ss(.581f,.721f,g));
    c=mix(c,oxide*(.29f+ao),brassAge*(silverTone?.607f:.796f));
    c+=V(.222,.147,.091)*(scr*.58f);
#ifdef TRACE_WATCH
    CaseLight::collect(CaseLight::current,p,n,r,tint,env,ao,brassAge*(silverTone?.607f:.796f),
        .87f+.077f*grain+.092f*grooves-.27f*pits, .016f+.056f*brassAge+.025f*scr+.019f*pits);
#endif
    return c*(.87f+.077f*grain+.092f*grooves-.27f*pits);
}
