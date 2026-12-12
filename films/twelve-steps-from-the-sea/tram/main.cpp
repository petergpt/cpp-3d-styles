#include "sequence.h"
#include <signal.h>
Pose camera(float t){
    Pose q;
    float j=.0022f*sinf(12.58f*t)+.00083f*sinf(36.36f*t);
    float yaw=.691f-.175f*ss(.38,3.76,t)-.177f*ss(3.32,5.07,t)+.121f*ss(5.39,7.72,t)-.186f*ss(7.62,10.89,t);
    float tilt=.101f+.037f*sinf(.89f*t+.45f)-.081f*ss(3.66,4.89,t)+.138f*ss(5.24,7.29,t)-.052f*ss(7.61,10.99,t);
    // Anticipate the break in the street, then follow the distinctive room
    // from the near edge of the approaching car to the far edge of its tail.
    yaw-=.108f*(ss(1.22f,2.79f,t)-ss(2.9f,4.03f,t));
    yaw-=.214f*(ss(4.623f,6.079f,t)-ss(6.213f,8.613f,t));
    tilt+=.124f*(ss(1.02f,2.723f,t)-ss(2.841f,4.322f,t))
         +.101f*(ss(3.38f,4.507f,t)-ss(4.639f,5.097f,t))
         +.041f*(ss(5.563f,6.224f,t)-ss(6.361f,7.744f,t));
    // Follow the office canyon upward, then settle back on the light in the
    // low surviving balcony before the approaching car covers the view.
    tilt+=.136f*ss(.166f,1.96f,t)*(1-ss(3.19f,4.376f,t))
         +.062f*ss(3.13f,4.047f,t)*(1-ss(4.476f,5.09f,t));
    q.p={headX(t)+windowX(t),3.742f+windowY(t)+.016f*sinf(t*4.65f)+.56f*j,12.28f+.057f*sinf(t*1.18f)};
    q.yaw=yaw+.009f*sinf(2.14f*t)-.61f*j;
    q.tilt=tilt+.0048f*sinf(3.67f*t)+j;
    q.roll=-.0054f+.0052f*sinf(2.86f*t-.81f)+.0027f*sinf(5.42f*t)+.4f*j;
    if(seatedView){q.yaw=.538f-.095f*ss(-1.5f,2.64f,t)+.011f*sinf(1.813f*t);q.tilt=.045f+.024f*cosf(.94f*t);q.p.y-=.094f;q.p.z+=.414f;}
    if(closeup){q.yaw=.495f-.136f*ss(.0f,4.6f,t)+.021f*sinf(1.61f*t);q.tilt=.127f+.031f*cosf(.94f*t);}
    q.matrix();return q;
}
int main(int argc,char**argv){
    signal(SIGPIPE,SIG_DFL);
    if(argc!=7){fprintf(stderr,"usage: render ride|panes|seat W H TOTAL FIRST COUNT\n");return 1;}
    closeup=!strcmp(argv[1],"panes");seatedView=!strcmp(argv[1],"seat");if(!seatedView&&!closeup&&strcmp(argv[1],"ride"))return 1;
    W=atoi(argv[2]);H=atoi(argv[3]);int total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(W<48||H<24||total<1||first<0||count<0||first+count>total)return 2;
    FOC=(closeup?.904f:seatedView?.667f:.585f)*W;
    Bytes output(3*W*H);
    for(int frame=first;frame<first+count;frame++){
        auto start=chrono::steady_clock::now();
        float fraction=frame/float(max(1,total-1));timeS=seatedView?fraction*4.2f-1.57f:closeup?fraction*4.06f+.14f:run*fraction;
        float timestep=(seatedView?4.2f:closeup?4.06f:run)/float(max(1,total-1));
        // Expose the projected velocity at the mastered frame cadence even for a contact still.
        timestep=clamp(timestep,1/60.f,1/24.f);
        past=timeS>=5.5f;transition=ss(4.99f,6.08f,timeS);cameraX=headX(timeS);
        Pose pose=camera(timeS),next=camera(timeS+timestep);Lens lens(pose),future(next);
        Set s;s.t=routeTime(timeS);s.ts.reserve(past?690000:499000);
        panels.clear();tramFirst=-1;vehicleStart=vehicleEnd=-1;
        if(past)era(s);else streetScene(s);
        catenary(s);if(!closeup&&timeS>3.73&&timeS<6.8)otherTram(s);
        shoot(s,lens,future,output);
        if(fwrite(output.data(),1,output.size(),stdout)!=output.size())return 3;
        if(getenv("PROFILE"))fprintf(stderr,"f%d t%.3f, %zu triangles, %zu lights, %.3fs\n",frame,timeS,s.ts.size(),s.lights.size(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
    }return ferror(stdout)!=0;
}
