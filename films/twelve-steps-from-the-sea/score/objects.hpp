#pragma once
#include "stage.hpp"
#include <initializer_list>

struct Resonance {
    double frequency, weight, decay;
};

struct Objects {
    Stage &a;
    const Cut &c;
    Dice d;
    Objects(Stage &aa,u64 seed):a(aa),c(aa.c),d(seed){}
    // Broadband contact excites a small, inharmonic collection of damped
    // structural modes. Negative weights represent the reverse side of a mode.
    void strike(double at,double p,double g,double tune,double decay,double hard,double wet,
                std::initializer_list<Resonance> modes,double onset=.00046) {
        if(g<=0. || at>=c.duration)return;
        Dice r(d.bits());
        const double det=d(.995,1.005)*tune;
        double longest=.014;
        for(auto h:modes)longest=max(longest,h.decay*decay);
        const int samples=frames(min(4.7,6.81*longest));
        if(samples<2)return;
        vector<float> sound(samples);
        for(auto h:modes){
            const double f=h.frequency*det*d(.998,1.002);
            if(f>16100.)continue;
            const double life=h.decay*decay*d(.955,1.03);
            const int end=min(samples,frames(7.6*life));
            Mode m(f,life,d(-.52,.52),h.weight*d(.90,1.09));
            for(int i=0;i<end;i++) sound[i]+=float(m());
        }
        Band click(1660.+3010.*hard,.93),thump(691.*min(tune,1.8),1.16);
        Low top(2250.+10080.*hard);
        Stage::Spot s(a,at,p,g,wet,0);
        const double press=1./(SR*onset),end=15./samples;
        const int span=min(samples,frames(.059));
        double noise=1.,atten=exp(-dt/(.0036+.0019*(1.-hard)));
        for(int i=0;i<samples;i++){
            double attack=0.;
            if(i<span) {
                const double x=r.noise();
                attack=(.39*hard*click.norm(x)+.158*thump.norm(x))*noise;
                noise*=atten;
            }
            s.put(top((sound[i]+attack)*sm(i*press)*sm((samples-i)*end)));
        }
    }
    // Cloth, wood and dry paper have a broadband scrape, with a softly
    // fluctuating contact point. Individual grains may be added on top.
    void stroke(double at,double len,double p,double g,double fc,double rough,double wet) {
        if(len<=.0001)return;
        Dice r(d.bits()),mod(d.bits());
        Band a1(fc,.79),a2(fc*1.84,.92),a3(fc*.45,1.12);
        Low scrape(41.),drift(10.),cloth(min(13900.,fc*2.63));
        const double attack=min(.096,len*.22),release=min(.196,len*.47);
        a.mono(at,len,p,g,wet,[&](double t){
            const double w=r.noise();
            const double body=.55*a1.norm(w)+.26*a2.norm(w)+.31*a3.norm(w);
            const double change=std::clamp(1.+rough*(scrape(mod.noise())*11.+drift(mod.noise())*23.),.16,1.93);
            return cloth(body)*win(0,len,t,attack,release)*change;
        });
    }
};
