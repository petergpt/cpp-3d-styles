#include "stage.hpp"
#include "instruments.hpp"
#include "weather.hpp"
#include "city.hpp"
#include "keepsakes.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

namespace {
struct Rumble {
    double a,b,c,z1=0,z2=0;
    Rumble(){
        double w=tau*25.8*dt,alpha=sin(w)*.70710678;
        a=(1.+cos(w))*.5/(1.+alpha); b=2.*cos(w)/(1.+alpha); c=(1.-alpha)/(1.+alpha);
    }
    double operator()(double x) {
        const double y=a*x+z1;
        z1=z2+b*y-2.*a*x; z2=a*x-c*y;
        return y;
    }
};

void finish(Stage &a) {
    reflections(a.out,a.wall,false);
    reflections(a.out,a.wood,true);
    Rumble left,right;
    double peak=0.,pre=0.,sum=0.,buffer=0.,maxGain=0.;
    constexpr double gain=2.50,ceiling=.805;
    for(int i=0;i<a.N;i++){
        auto &s=a.out[i];
        double t=i*dt;
        const double master=gain*sm(t/.32)*sm((a.c.duration-t)/2.77);
        s.l=float(left(s.l)*master); s.r=float(right(s.r)*master);
        if(!std::isfinite(s.l) || !std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
        pre=max(pre,double(max(fabs(s.l),fabs(s.r))));
    }
    // Linked lookahead guard. The premix is set conservatively so this should
    // only catch the edge of an occasional metal-on-metal transient.
    vector<float> envelope(a.N);
    const double anticipate=exp(-dt/.021),release=exp(-dt/.109);
    for(int i=a.N-1;i>=0;--i) {
        const auto s=a.out[i];
        const double excess=max(0.,max(fabs(s.l),fabs(s.r))/ceiling-1.);
        buffer=max(excess,anticipate*buffer);
        envelope[i]=float(buffer);
    }
    buffer=0.;
    for(int i=0;i<a.N;i++) {
        auto &s=a.out[i];
        buffer=max(double(envelope[i]),release*buffer); maxGain=max(maxGain,buffer);
        double adjust=1./(1.+buffer);
        s.l*=adjust; s.r*=adjust;
        peak=max(peak,double(max(fabs(s.l),fabs(s.r))));
        sum+=.5*(sq(s.l)+sq(s.r));
    }
    if(getenv("SCORE_REPORT")) {
        fprintf(stderr,"%.4f s | %d frames | sample peak %.2f dBFS | RMS %.2f dBFS | pre %.2f dBFS | guard %.2f dB\n",
                      a.c.duration,a.N,dB(peak),dB(sqrt(sum/a.N)),dB(pre),dB(1+maxGain));
        for(int j=0;j<End;j++){
            int b=frames(a.c[j]),e=frames(a.c[j+1]);
            double mx=0.,rms=0.;
            for(int i=b;i<e;i++) {
                const auto &s=a.out[i];
                rms+=.5*(sq(s.l)+sq(s.r));mx=max(mx,double(max(fabs(s.l),fabs(s.r))));
            }
            fprintf(stderr,"%6.2f - %6.2f    RMS %6.2f    peak %6.2f\n",a.c[j],a.c[j+1],dB(sqrt(rms/max(1,e-b))),dB(mx));
        }
    }
}
double number(const char* s){
    char *e=nullptr;
    double v=strtod(s,&e);
    if(!s[0]||!e||*e||!std::isfinite(v)||v<0||v>9000.)throw std::runtime_error("Invalid time.");
    return v;
}
}
int main(int argc,char **argv) {
    static_assert(sizeof(Stereo)==8 && sizeof(float)==4,"Requires interleaved float32.");
    try {
        if(argc<2 || argc>4)throw std::runtime_error("Usage: ./render DURATION_SECONDS [START_SECONDS [LENGTH_SECONDS]]");
        const double duration=number(argv[1]);
        if(duration<.01 || duration>600.)throw std::runtime_error("Duration out of range for this cut.");
        const int start=argc>=3 ? frames(number(argv[2])):0;
        const int count=argc>=4 ? frames(number(argv[3])):frames(duration)-start;
        if(start>frames(duration))throw std::runtime_error("Offset beyond end of film.");
        setup();
        Stage stage(duration);
        if(!stage.only.empty()){
            bool ok=false;
            for(auto name:{"rain","sea","harbour","tram","street","steps","shop","paper","tin","music"})
                ok|=stage.only==name;
            if(!ok)throw std::runtime_error("Unknown SCORE_STEM.");
        }
        atmosphere(stage);
        street(stage);
        smallSounds(stage);
        compose(stage);
        finish(stage);
        const int size=min(count,stage.N-start);
        if(fwrite(stage.out.data()+start,sizeof(Stereo),size,stdout)!=size_t(size) || fflush(stdout)) {
            fprintf(stderr,"PCM output failed: %s\n",strerror(errno));return 1;
        }
    }catch(const std::exception &e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
