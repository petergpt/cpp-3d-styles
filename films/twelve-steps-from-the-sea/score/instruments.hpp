#pragma once
#include "stage.hpp"

struct Instruments {
    Stage &a;
    Dice d{325641};
    // The action is heard through a wood case. Both felt pads and key travel
    // make sound, even on the hammered notes whose treble barely speaks.
    void touch(double t,double p,double g,double weight) {
        Dice n(d.bits());
        Band frame(152*weight,2.8),key(436*weight,1.7),pad(1580*weight,1.2);
        Low cloth(2150);
        Mode knock(87.5*weight,.014,-.8);
        a.source(t,.145,p,g,0.,.18,[&](double s){
            const double x=n.noise();
            const double k=frame.norm(x),b=key.norm(x),h=pad.norm(x);
            return (.35*knock()+cloth((.30*k+.35*b)*exp(-s*69.)+.25*h*exp(-s*186.)))*sm(s/.0019);
        });
    }

    // Partial amplitudes come from hammer contact width, bridge pickup, strike
    // position, string stiffness and soundboard response. The vertical and
    // horizontal motions decay at different speeds. Unisons beat independently.
    void key(double at,int m,double v,double held,double pedal=.6) {
        const double f0=hz(m)*cents(.031*(m-60)*fabs(m-60)*.10 + 1.2*sin(1.73*m));
        const double pos=std::clamp((m-59)*.014,-.34,.36);
        const double lo=sat((60.-m)/31.),hi=sat((m-59.)/24.);
        const double gain=v*(.139+.030*lo-.022*hi);
        const double life=1.00+1.06*lo+.42*(1.-hi);
        const double release=.055+.048*lo+.081*pedal;
        const double len=min(held+release*6.45,life*6.70);
        const int N=frames(len);
        if(at>=a.c.duration || at+len<=0 || N<1)return;
        const int strings=m<37?1:(m<50?2:3);
        const double b=.000135+.000125*lo+.00034*pow(hi,2.35);
        const double impact=.0098-.0051*hi+.0039*lo;
        const double hammer=.128+.004*sin(3.8*m);
        const double brightness=1230.+1410.*v+300.*hi;
        const double resonance=(.46+.34*pedal)*gain;
        touch(at-.014,pos,.133*gain,.95+d(-.028,.028));
        touch(at+held+.012,pos,.071*gain,.71+d(-.02,.02));
        for(int j=0;j<strings;j++){
            const double det=(j-.5*(strings-1))*(.98+.21*sin(m*1.78)) + d(-.14,.14);
            const double f=f0*cents(det);
            const double spread=(j-.5*(strings-1))*.132;
            vector<float> z(N);
            const double width=d(.965,1.025);
            const double t0=d(.00001,.00019);
            const double pluck=hammer+d(-.002,.002);
            for(int k=1;k<=43;k++){
                const double partial=f*k*sqrt((1.+b*k*k)/(1.+b));
                if(partial>9700.)break;
                const double pickup=sin(pi*pluck*k)/sin(pi*pluck);
                const double wood=.74+.22*sq(sin(.00931*partial+.536))+.08*sin(.046*partial);
                const double felt=1./(1.+pow(partial/(brightness*width),2.45));
                const double bass=(k==1?1.-.67*lo*lo:1.);
                const double amp=d(.925,1.07)*pickup*wood*bass*felt*pow(k,-1.49+.235*lo+.07*v);
                if(fabs(amp)<.00042)continue;
                // Two polarisations, a short bright attack and the long
                // coupled aftersound of the unstruck length of each wire.
                const double t60=life*d(.93,1.045)/(1.+.125*(k-1)+.00038*max(0.,partial-700.));
                const double ph=tau*partial*t0+d(-.16,.16)+.11*k;
                const double early=.29+.47*sat(k/7.);
                for(int h=0;h<2;h++){
                    const double freq=h?partial*cents(.55+.27*sin(k*6.3+m)):partial;
                    const double strength=amp*(h?1.-early:early);
                    const double decay=t60*(h?1.21:.23)*width;
                    const double phase=ph+(h?.008*k:0.);
                    const int stop=min(N,frames(max(.016,decay*(9.15+log(fabs(strength)+.000012)))));
                    const double alpha=exp(-dt/decay), beta=tau*freq*dt;
                    const double A=2.*alpha*cos(beta),B=alpha*alpha;
                    double s1=strength*sin(phase),s2=strength*sin(phase-beta)/alpha;
                    for(int i=0;i<stop;i++){
                        double s=A*s1-B*s2; s2=s1; s1=s; z[i]+=float(s);
                    }
                }
            }
            // Paired mics close to the hammers. The stereo spread comes from
            // the physical strings before they reach the diffuse room.
            Stage::Spot mic(a,at,pos+spread,gain/strings,0.,.49+.10*pedal);
            double damp=1.,dm=exp(-dt/release);
            const int latch=frames(held),fade=frames(impact);
            for(int i=0;i<N;i++){
                if(i>latch)damp*=dm;
                mic.put(z[i]*damp*(i<fade?sm(double(i)/fade):1.));
            }
        }
        // A short, extremely soft soundboard bloom and the air of the
        // surrounding open wires. These are excited by the same hammer.
        Dice n(d.bits());
        Band rib(191,1.77),box(511,1.2),felt(1510+v*1000,1.);
        Mode ring(f0*2.0013,.43+.25*pedal),back(f0*3.006,.26+.15*pedal);
        Low body(3250.);
        a.source(at,.74+pedal*.74,-.33*pos,resonance,0.,.72,[&](double s){
            const double w=n.noise();
            const double h=(.058*rib.norm(w)+.042*box.norm(w)+.034*felt.norm(w))*exp(-s*38.);
            return sm(s/.005)*sm((.74+pedal*.74-s)/.16)*body(h + .034*ring()+.023*back());
        });
    }

    // A single cello, played sul tasto. The bow contacts one point on the
    // string, the bridge drives a resonating wooden body. Finger movement,
    // bow hair and pressure have independent, continuous variations.
    void bow(double at,int m,double len,double gain,double arrival=.38,double fall=.67) {
        Dice motion(d.bits()),bowhair(d.bits());
        const double f=hz(m)*cents(d(-2.7,2.7)), edge=d(.119,.153);
        const int count=min(37,int(7250./f));
        double harm[38]={};
        for(int j=1;j<=count;j++){
            const double fr=f*j;
            const double br=.71+.60*exp(-sq((fr-279.)/74.))+.34*exp(-sq((fr-440.)/103.))
                                +.30*exp(-sq((fr-565.)/56.))+.32*exp(-sq((fr-1470.)/420.));
            harm[j]=d(.91,1.095)*br*sin(j*pi*edge)/(j*pi*edge)*pow(j,-.68)/(1.+sq(fr/2110.));
        }
        Low smooth(16.),grain(7.),drag(4.),slow(1.1);
        Band rasp(1850,.88),res(430,1.87),hair(2170.,1.14),rib(278,3.);
        double phase=0.,vibrato=motion.u(),initial=d(-8.,-2.),rate=d(4.24,5.14);
        double amp=0.,pitch=0.,speed=0.,wiggle=0.;
        a.source(at,len,-.22,gain,.0,.89,[&](double s){
            const double w=motion.noise(),h=bowhair.noise();
            amp=grain(w)*31.; pitch=smooth(motion.noise())*27.;
            speed=drag(motion.noise())*39.; wiggle=slow(motion.noise())*100.;
            vibrato+=dt*(rate+.23*speed+.16*wiggle);
            const double contact=sm(s/arrival)*(1.-sm((s-len+fall)/fall));
            const double bend=initial*exp(-s*9.)+2.*pitch+2.4*wiggle+
                 sm((s-.28)/.54)*(5.2+1.4*amp)*wave(vibrato);
            phase+=dt*f*(1.+bend*(.0005776)+h*.0013);
            const double t=phase+.000055*rasp(h);
            const double c=2.*wave(t+.25);
            double s1=wave(t),s2=0.,q=0.;
            for(int j=1;j<=count;j++){q+=harm[j]*s1; double v=c*s1-s2;s2=s1;s1=v;}
            const double body=.84*q+.25*res(q)+.25*rib(q)+.023*(2.-contact)*hair.norm(h);
            return body*contact*(.82+.079*amp+.045*speed+.17*wave(.57*s/len+.04));
        });
    }
};

inline void compose(Stage &a) {
    if(!a.section("music"))return;
    Instruments p{a};
    const auto &c=a.c;
    const double B=c.duration/Cut::seconds();
    auto phrase=[&](double anchor, std::initializer_list<std::array<double,5>> notes) {
        for(auto n:notes)p.key(anchor+B*n[0],int(n[1]),n[2],max(.17,n[3]*B),n[4]);
    };
    // A-flat rising to D-flat. The child's hand on the map, the same
    // interval an octave down at the watch, and a pianissimo recollection.
    auto pair=[&](double t,int low,double strength,double wait,double finish) {
        p.key(t,low,strength,B*(finish+.07),.81);
        p.key(t+wait*B,low+5,strength*.93,B*(finish-wait),.88);
    };
    // Harbour unscored. A hint of a lower voice at the crossing.
    phrase(c[Crossing],{
        {1.14, 58,.38,4.42,.79},{1.27,65,.42,4.34,.76},
        {3.44, 63,.30,3.21,.81},{5.17,61,.24,2.34,.81}
    });
    pair(c[Paper]+2.08*B,68,.452,1.326,4.32);
    // Her eyes lift from the map. The pair has an answer, though not yet
    // a resting place. Leave the bell and the passing car clear.
    phrase(c[Seat],{
        {.30, 46,.34,5.31,.86},{.41,53,.28,5.15,.85},{.77,72,.40,4.77,.79},
        {2.39,65,.35,3.16,.83},{3.48,61,.26,2.15,.78}
    });
    phrase(c.oldCity(),{
        { .19, 42,.46,5.13,.85},{ .31,53,.32,4.99,.82},{ .54,70,.56,4.76,.87},
        {2.43, 68,.39,2.72,.81},{3.58,65,.32,1.92,.82},{4.87,61,.26,1.35,.71}
    });
    p.bow(c.oldCity()-.71*B,53,B*5.87,.0112,1.02,1.52);
    // Hands on the shutter. A pair of low keys, slipped between the visible
    // watch ticks. By the time the light goes green the room has gone silent.
    pair(c.clockClose()+.56*B,56,.187,1.354,3.49);
    phrase(c.roofs(),{
        {.29,49,.36,4.13,.83},{.41,56,.27,3.98,.80},{.64,65,.40,3.86,.80},
        {1.87,68,.32,2.72,.82},{3.24,63,.24,2.49,.76},{3.37,58,.21,2.38,.76}
    });
    // The first five steps have the pavement to themselves. The old tune only
    // returns as the pillar clears and the branches come into view.
    phrase(c[Tree]+.08*B,{
        { .51, 63,.34,3.81,.80},{1.76,65,.44,4.12,.89},{1.88,42,.36,4.03,.85},
        {2.05, 58,.27,3.87,.85},{2.94,66,.36,3.28,.83},{4.17,65,.30,2.79,.84},
        {5.78, 63,.23,2.21,.82}
    });
    p.bow(c[Tree]+.90*B,49,5.95*B,.0098,1.52,1.78);
    // No score at all for the hidden tin, its hinge or the first sight of
    // the shells. Their two very soft notes have the same rhythm as the map.
    pair(c[Shells]+2.70*B,68,.122,1.331,4.77);
    phrase(c[Shore],{
        {.71,72,.222,3.91,.91},{2.29,65,.298,3.83,.85},{2.41,58,.17,3.61,.83}
    });
    // A single bowed line enters under the light. Resolve as the child rests
    // her head. Leave the last movement in the water to carry into the title.
    const double reunion=c.lean()-7.80*B;
    phrase(reunion,{
        {-.53,42,.45,4.81,.88},{-.41,49,.31,4.68,.87},{-.24,65,.34,4.51,.86},
        {1.62,70,.56,2.64,.88},{2.58,68,.43,1.75,.83},{3.41,65,.34,1.10,.81},
        {4.42,44,.39,3.04,.82},{4.59,51,.29,2.92,.82},{4.75,60,.34,2.77,.83},
        {4.91,63,.37,2.68,.84},{5.61,68,.48,1.99,.81},{6.51,72,.34,1.12,.79},
        {7.60,37,.47,6.25,.96},{7.73,56,.32,6.13,.91},{7.84,65,.43,5.90,.94},
        {8.07,73,.49,5.75,.93}
    });
    p.bow(reunion-.98*B,49,5.91*B,.0148,1.36,.78);
    p.bow(reunion+4.18*B,48,3.99*B,.0121,.51,.77);
    p.bow(reunion+7.45*B,53,5.43*B,.0109,.74,2.33);
    pair(c[Title]+.48*B,56,.159,1.442,4.41);
}
