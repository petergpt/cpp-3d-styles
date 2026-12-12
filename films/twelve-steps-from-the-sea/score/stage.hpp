#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "cues.hpp"

using std::min;
using std::max;
using std::vector;
using u64 = uint64_t;
constexpr int SR = 48000;
constexpr double pi = 3.14159265358979323846, tau = pi * 2, dt = 1. / SR;
inline int frames(double t) { return int(std::llround(t*SR)); }
inline double sat(double a) { return std::clamp(a,0.,1.); }
inline double sm(double x) { x=sat(x); return x*x*(3-2*x); }
inline double rise(double a,double b,double t) { return sm((t-a)/(b-a)); }
inline double win(double a,double b,double t,double in,double out) { return rise(a,a+in,t)*(1.-rise(b-out,b,t)); }
inline double sq(double v) { return v*v; }
inline double cents(double c) {return exp2(c/1200.);}
inline double hz(double midi) { return 439.5*exp2((midi-69.)/12.); }
inline double db(double decibel) {return exp(decibel*.11512925464970229);}
inline double dB(double a) {return 20.*log10(max(a,1.e-12));}

struct Dice {
    u64 state;
    Dice(u64 seed=1):state(seed+0x9e3779b97f4a7c15ULL){for(int i=0;i<3;i++) bits();}
    uint32_t bits() {
        state^=state>>12; state^=state<<25; state^=state>>27;
        return uint32_t((state*2685821657736338717ULL)>>32);
    }
    double u(){return (bits()+.5)*0x1p-32;}
    double noise(){return int32_t(bits())*0x1p-31;}
    double operator()(double a,double b){return a+(b-a)*u();}
    double interval(double mean){return -mean*log(u());}
};

// A single-pole acoustic shadow, and a band-limited resonant surface.
struct Low {
    double a=1,y=0;
    explicit Low(double f=12000) {set(f);}
    void set(double f) {a=-expm1(-tau*min(f,22000.)*dt);}
    double operator()(double x) {return y+=a*(x-y);}
};
struct Band {
    double a,b,c,z1=0,z2=0;
    Band(double fc=1000,double q=.8){set(fc,q);}
    void set(double fc,double q=.8) {
        double w=tau*std::clamp(fc,12.,20500.)*dt;
        double k=sin(w)/max(.05,2*q);
        a=k/(1.+k); b=2*cos(w)/(1.+k); c=(1.-k)/(1.+k);
    }
    double operator()(double x) {
        double y=a*x+z1; z1=z2+b*y; z2=-a*x-c*y;
        return y;
    }
    double power() const {return sqrt(3./a);} // unit RMS for uniform white excitation
    double norm(double x) { return power()*(*this)(x); }
};
// Complex pole with a real pickup. The damping time is for a 1/e amplitude.
struct Mode {
    double a,b,x,y;
    Mode(double f,double decay=0,double p=0,double amp=1) {
        const double q=decay>0 ? exp(-dt/decay):1.;
        a=cos(tau*f*dt)*q; b=sin(tau*f*dt)*q;
        x=cos(p)*amp; y=sin(p)*amp;
    }
    double operator()(){double t=x; x=a*t-b*y; y=b*t+a*y; return y;}
};
constexpr uint32_t LUT=1<<16;
inline std::array<float,LUT+1> table;
inline void setup() {
    for(unsigned n=0;n<=LUT;n++) table[n]=float(sin(n*tau/LUT));
}
inline double wave(double p) {
    double k=(p-floor(p))*LUT;
    const auto i=(uint32_t)k;
    return table[i]+(table[i+1]-table[i])*(k-i);
}
struct Stereo {
    float l=0,r=0;
    void add(double a,double b){l+=float(a);r+=float(b);}
};

// A bus carries the two close microphones and a stereo send to each of the
// exterior reflections and the wooden room. Air and Foley use different sends.
using Pair=vector<Stereo>;
struct Stage {
    Cut c;
    const int N;
    Pair out,wall,wood;
    std::string only;
    bool active=true;
    Stage(double duration):c{duration},N(frames(duration)),out(N),wall(N),wood(N) {
        if(const char *s=std::getenv("SCORE_STEM")) only=s;
    }
    bool section(const char *s){return active=(only.empty() || only==s);}
    struct Spot {
        Stage& stage;
        int ix,off,rare;
        double L,R,refl,room;
        Low shade;
        Spot(Stage& a,double at,double azimuth,double level,double outdoor,double indoor):
          stage(a),ix(frames(at)),refl(outdoor),room(indoor),shade(19000.-8000.*fabs(azimuth)) {
            const double p=std::clamp(azimuth,-1.,1.);
            off=frames(.00053*fabs(p)); rare=p<0 ? 1:0;
            L=level*sqrt(1.-.885*p); R=level*sqrt(1.+.885*p);
        }
        void put(double x) {
            const double farEar=shade(x);
            const int i=ix++,j=i+off;
            if(i<0 || j>=stage.N) return;
            const int l=rare?i:j, r=rare?j:i;
            const double A=L*(rare?x:farEar), B=R*(rare?farEar:x);
            stage.out[l].l+=float(A); stage.out[r].r+=float(B);
            if(refl>0)stage.wall[i].add(x*L*refl,x*R*refl);
            if(room>0)stage.wood[i].add(x*L*room,x*R*room);
        }
    };
    template<typename F>
    void source(double at,double length,double azimuth,double level,double exterior,double interior,F f){
        if(!active || at>=c.duration || length<=0 || at+length<0)return;
        Spot spot(*this,at,azimuth,level,exterior,interior);
        const int n=min(frames(length),N-spot.ix);
        for(int i=0;i<n;i++)spot.put(f(i*dt));
    }
    template<typename F>
    void mono(double at,double length,double azimuth,double level,double wet,F f){
        source(at,length,azimuth,level,wet,0.,f);
    }
    // Long stereo fields already contain their own diffuse component.
    template<typename F>
    void stereo(double at,double length,F f){
        if(!active || at>=c.duration || length<=0)return;
        const int start=frames(at),end=min(N,start+frames(length));
        for(int i=max(0,start); i<end; ++i) f(out[i],i*dt,(i-start)*dt);
    }
};
struct Ear {
    vector<float> v;
    int at=0;
    double feedback;
    Low hf;
    Ear(int delay,double t60,double cutoff):v(delay),feedback(exp(-6.90776*delay*dt/t60)),hf(cutoff){}
    double read(){return hf(v[at]);}
    void write(double a){v[at]=float(a); if(++at==(int)v.size())at=0;}
};

// Eight mutually coupled acoustic paths, with a signed Hadamard scattering
// matrix. Summing different projections for either ear keeps the tail diffuse.
inline void reflections(Pair &out,const Pair &send,bool hall) {
    const int n=int(out.size());
    const int t=hall?1:0;
    const int delays[][8]={{1193,1427,1777,2357,2879,3061,3709,4283},
                           {1667,1877,2269,2549,2801,3343,3659,4021}};
    vector<Ear> room;
    for(int j=0;j<8;j++)room.emplace_back(delays[t][j],hall?2.8:1.24,(hall?5300.:3350.)-120*j);
    const int predelay=frames(hall?.0173:.0089);
    const double k=.3535533905932738;
    const double early[2][8]={{.014,.022,.034,.049,.078,.110,.162,.206},
                              {.008,.013,.019,.027,.033,.043,.052,.061}};
    const double earlyG[2][8]={{.29,-.22,.20,.15,-.12,.096,.075,-.055},
                               {.25,-.17,.14,.18,-.12,.095,.075,-.056}};
    Low eqL(hall?9100:4800),eqR(hall?9200:4650);
    int tap[8];for(int j=0;j<8;j++)tap[j]=frames(early[t][j]);
    for(int i=0;i<n;i++) {
        double a=0,b=0;
        for(int j=0;j<8;j++) if(i>=tap[j]) {
            const auto &e=send[i-tap[j]];
            if(j&1) a+=earlyG[t][j]*(.6*e.r+.4*e.l);
            else b+=earlyG[t][j]*(.6*e.l+.4*e.r);
        }
        double r[8];
        for(int j=0;j<8;j++) r[j]=room[j].read();
        a+=k*(r[0]-r[1]-r[2]+r[3]+r[4]-r[5]-r[6]+r[7]);
        b+=k*(r[0]+r[1]-r[2]-r[3]-r[4]-r[5]+r[6]+r[7]);
        out[i].add(eqL(a),eqR(b));
        for(int q=1;q<8;q*=2) for(int j=0;j<8;j+=2*q) for(int m=0;m<q;m++){
            double x=r[j+m],y=r[j+m+q];
            r[j+m]=x+y; r[j+m+q]=x-y;
        }
        const auto src=(i>=predelay ? send[i-predelay] : Stereo{});
        const double l=src.l*.37,rgt=src.r*.37;
        const double inj[8]={l,-rgt,l,-l,rgt,rgt,-l,-rgt};
        for(int j=0;j<8;j++) room[j].write(inj[j]+k*r[j]*room[j].feedback);
    }
}
