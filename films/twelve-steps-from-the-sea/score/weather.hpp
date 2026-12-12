#pragma once
#include "stage.hpp"

struct Air {
    Stage &a;
    const Cut &c;
    Dice d{158118};
    explicit Air(Stage &aa):a(aa),c(aa.c){}
    enum Surface { Puddle, Canopy, Pane, Stone, Leaf };
    double contact(double t)const {
        // Rain retreats at the window and disappears in sunlight. It carries
        // over each cut by the length of a breath.
        const double window=rise(c[Paper]-.37,c[Paper]+.25,t);
        const double sunshine=rise(c.oldCity()-1.86,c.oldCity()+.56,t);
        const double modern=rise(c.green()-.012,c.green()+.135,t);
        const double tree=rise(c[Tree]-.61,c[Tree]+.96,t);
        const double close=rise(c[Niche]-.28,c[Niche]+1.52,t);
        const double lid=rise(c.click()-.11,c.click()+1.23,t);
        const double shells=rise(c[Shells]-.06,c[Shells]+2.10,t);
        return (1.-.75*window-.25*sunshine+.99*modern-.51*tree-.18*close-.19*lid-.078*shells)
             *(1.-rise(c[Shore]-1.49,c.water(),t));
    }
    // Picture-led quiet. This only withdraws the distant atmosphere; the
    // named canopy drop, footsteps, paper, clock and tin remain separate.
    double quiet(double t) const {
        const double map=win(c[Paper]-.42,c[Seat]+.37,t,.62,.69);
        const double clock=win(c[Father]-.62,c.green()+.12,t,.64,.51);
        const double clue=win(c[Clue]-.31,c.shoreEcho()+.12,t,.56,.53);
        const double paces=win(c.firstStep()-.82,c[Tree]+1.18,t,.94,.77);
        const double find=rise(c[Niche]-.89,c[Niche]+.52,t);
        return (1.-.74*map)*(1.-.86*clock)*(1.-.57*clue)
             *(1.-.57*paces)*(1.-.81*find);
    }
    // Three mic positions in the street. A shared, distant low band and two
    // independent walls of rain. Filtered stochastic modulation is deliberately
    // slower for wind than for individual showers and passing tyres.
    void bed(){
        Dice r(4273),wander(1310);
        Low wind(.19),cloud(.41),gust(1.68),flicker(4.62);
        Band floor(89.,.69),road(166.,.98);
        struct Side {
            Band low{122.,.73}, far{339.,.60}, soft{790.,.72},mid{2200.,.82}, mist{5290.,.97}, hiss{9720.,1.16};
            Low dull{4000.},blur{1050.};
            double get(double x,double drift,double city,double w,double rain,double glass) {
                const double rum=low.norm(x),car=far.norm(x),rustle=soft.norm(x);
                const double drops=mid.norm(x),spray=mist.norm(x),air=hiss.norm(x);
                const double b=dull(.48*rustle+.28*drops+.080*spray+.018*air);
                const double fixed=.00094*rum+.00069*car+.00034*rustle+.00011*drops;
                const double wet=.00085*car+.0041*(b*(1.-glass)+blur(b)*glass*.91);
                return (fixed*city+.00030*drift*car)+w*(wet*rain+.00025*rustle);
            }
        } s[2];
        a.stereo(0,c.duration,[&](Stereo &o,double t,double) {
            double x=wander.noise();
            const double g=std::clamp(1.+.25*wind(x)*353.,.56,1.44);
            const double m=std::clamp(1.+.19*cloud(wander.noise())*272.,.52,1.58);
            const double h=std::clamp(1.+.075*gust(wander.noise())*153.+.05*flicker(wander.noise())*87.,.57,1.50);
            const double sail=1.-rise(c[Crossing]-.76,c[Crossing]+.57,t);
            const double glass=rise(c[Paper]-.12,c[Paper]+.32,t)*(1.-rise(c.oldCity()-1.64,c.oldCity()+.32,t));
            const double sun=rise(c.oldCity()-1.32,c.oldCity()+.78,t)*(1.-rise(c.green()-.11,c.green()+.34,t));
            const double roof=win(c.roofs()-.44,c[Clue]+.72,t,.95,1.20);
            const double near=rise(c[Tree]-1.28,c[Niche]+1.06,t);
            const double silence=rise(c.click()-.14,c[Shells]+1.26,t);
            const double beach=rise(c[Shore]-2.05,c.water(),t);
            const double stillLife=win(c(Market,.36),c.roofs()+.45,t,1.32,.75);
            const double closeClock=win(c[Father]-.46,c[Bank]+.30,t,.61,.54);
            const double shifting=win(c.shoreEcho()-.28,c.traffic()+.17,t,.56,.61);
            const double focus=1.-.48*stillLife-.48*closeClock-.62*shifting;
            const double city=(1.-.29*sail-.46*glass-.19*sun+.14*roof-.56*near-.337*silence)*(1.-beach)*focus;
            const double f=r.noise();
            const double bass=city*g*(.00135*floor.norm(f)+.00055*road.norm(f));
            const double listening=1.-.17*win(c.firstStep()-.79,c.lastStep()+.71,t,.94,.91);
            const double intensity=h*m*contact(t)*(.85+.15*g)*listening*focus;
            const double breeze=(.68*g+.32*h)*(1.-.71*silence+.31*beach);
            const double env=1.-.82*silence+.47*beach;
            double left=s[0].get(r.noise(),breeze,city,g*env,intensity/max(.15,env),.72*glass);
            double right=s[1].get(r.noise(),breeze,city,g*env,intensity/max(.15,env),.72*glass);
            const double distance=.30*quiet(t)
                 *(1.-rise(c[Shells]+.52,c[Shore]+.39,t));
            o.add(distance*(left+bass),distance*(right+bass));
        });
    }
    // Spray bursts are air cavities and wet impact, rather than pitched notes.
    // There is a soft secondary splatter at the edge of each large drop.
    void drop(double at,double p,double level,Surface kind) {
        Dice n(d.bits());
        const double radius=d(.62,1.42);
        const double centre=radius*(kind==Pane?3090.:kind==Canopy?1360.:kind==Stone?3950.:kind==Leaf?2030.:2750.);
        const double base=radius*(kind==Pane?1310.:kind==Canopy?390.:kind==Stone?960.:kind==Leaf?640.:840.);
        const double life=d(.0027,.0065)*(kind==Canopy?1.87:kind==Leaf?1.38:1.);
        const double len=life*7.1;
        Band middle(base,d(.94,2.21)),spray(centre,.78),fizz(centre*1.96,1.22);
        Mode glass(base*1.088,life*1.83),skin(base*.677,life*.97);
        const double body=kind==Pane?.87:kind==Canopy?.88:.39;
        const double tone=kind==Pane?.30:kind==Canopy?.35:.085;
        const double second=d(.002,.0094);
        const double wet=kind==Pane?.095:kind==Canopy?.10:.21;
        a.mono(at,len,p,level,wet,[&](double t){
            double x=n.noise();
            const double thud=middle.norm(x),fl=0.44*spray.norm(x)+.115*fizz.norm(x);
            const double spike=sm(t/.00021)*exp(-t/life);
            const double splash=t>second ? sm((t-second)/.0008)*exp(-(t-second)/(.81*life)):0.;
            const double modes=tone*(glass()+.37*skin());
            return (.63*fl+.53*body*thud)*(spike+.33*splash)+modes*sm(t/.00027)*sm((len-t)/(.31*len));
        });
    }
    void shower(double start,double stop,double rate,double intensity,Surface kind,double centre=0.,double spread=.94) {
        for(double t=start; t<stop;){
            t+=d.interval(1./(rate*.54));
            const double swell=.69+.17*wave(.27*t+.15)+.12*wave(.69*t+.011);
            if(d.u()>swell+.08)continue;
            const double edge=win(start,stop,t,.39,.63);
            const double level=intensity*.50*(.19+.87*pow(d.u(),2.94))*swell*edge
                *(.40+.60*quiet(t));
            const double p=centre+spread*d.noise();
            drop(t,p,level,kind);
            if(d.u()<.069)drop(t+d(.011,.047),p+d(-.03,.03),level*.46,kind);
        }
    }
    void rain(){
        shower(-.18,c[Paper]+.29,54,.0127,Stone);
        shower(.05,c[Crossing]+.50,20,.019,Puddle);
        shower(c[Crossing]-.61,c[Paper]+.22,38,.021,Canopy);
        shower(c[Paper]-.23,c.oldCity()+.69,37,.0139,Pane,.31,.60);
        shower(c.green()-.26,c(Market,.68),49,.0138,Stone);
        shower(c[Market]-.14,c(Market,.44),31,.0139,Canopy);
        shower(c[Market]+.08,c(Market,.62),14,.0147,Leaf,.44,.31);
        shower(c.roofs()-.29,c.shoreEcho()+.14,46,.0127,Stone);
        shower(c.traffic()-.19,c[Tree]+1.29,49,.0132,Stone);
        // The fruit artist blocked one bead of water to hit on frame 120.
        drop(c.fruit(),.17,.0139,Canopy);
        drop(c.fruit()+.017,.198,.0074,Stone);
        shower(c.roofs()-.29,c[Clue]+.22,24,.0135,Puddle);
        shower(c[Clue]-.26,c.shoreEcho()+.16,27,.0139,Canopy);
        shower(c.traffic()-.23,c[Tree]+.82,25,.0123,Canopy);
        shower(c[Tree]-.36,c.click()+.19,18,.0115,Leaf);
        shower(c[Tree]+.13,c[Niche]+.23,16,.0107,Canopy);
        shower(c.click()-.13,c[Shells]+2.31,8,.0051,Leaf);
        // Water gathering at the ends of leaves and on a rain gutter.
        for(double t=c[Tree]+.72;t<c.click()-.25;t+=d(.75,2.01)){
            const double p=d.u()>.5?d(.54,.83):d(-.86,-.45);
            drop(t,p,d(.008,.013),Leaf);
            drop(t+d(.081,.23),p+.01,.0040,Stone);
        }
        drop(c.shellB()+.67,-.66,.0025,Leaf);
    }

    // A breaker has a low, unvoiced crest, a shorter impact at the waterline,
    // grit in the retreat, and many unrelated micro-splashes down each side.
    void breaker(double at,double scale,double g,double pan,bool quay) {
        Dice r(d.bits()),env(d.bits());
        // Preserve the wave's arrival and shape without a blanket of surf.
        g*=quay?.34:.36;
        const double len=scale*(quay?2.61:5.83);
        const double hit=quay?.34:.94, wash=quay?.24:.51, lace=quay?.86:1.59;
        const double waveLength=quay?1.14:2.65;
        Band boom(d(63.,95.),.85),curl(d(153.,234.),.85);
        Low slow(6.7),fast(23.1);
        struct Channel{
            Band roll{177.,.69},surf{516.,.76},hiss{1780.,.71},crest{3280.,.69},foam{5690.,.97};
            Low fizz{3100.},rumble{405.};
            double get(double w,double pos,double white,double grit,double sea,double p){
                const double low=roll.norm(w),rise=surf.norm(w);
                const double hi=hiss.norm(w),edge=crest.norm(w),bubbles=foam.norm(w);
                return pos*(rumble(.17*low+.11*rise)*sea
                    +fizz((.22*rise+.100*hi+.035*edge+.018*bubbles)*white
                         +(.070*hi+.045*edge+.025*bubbles)*grit)*p);
            }
        } field[2];
        const double delay[2]={d(-.11,.12),d(-.09,.18)};
        const double left=sqrt(1.-.77*pan),right=sqrt(1.+.77*pan);
        a.stereo(at,len,[&](Stereo &o,double absolute,double t){
            double s=t/scale;
            double x=r.noise();
            double contour=std::clamp(1.+.18*slow(env.noise())*79.,.53,1.51);
            double streak=std::clamp(1.+.13*fast(env.noise())*39.,.56,1.49);
            const double surge=sm(s/hit)*exp(-max(0.,s-hit)/(waveLength*.60));
            const double bass=(.20*boom.norm(x)+.19*curl.norm(x))*surge*contour;
            double y[2];
            for(int j=0;j<2;j++){
                double q=s-hit-delay[j];
                const double froth=sm((q+.095)/wash)*exp(-max(0.,q-wash)/(waveLength*.65));
                const double back=sm((q-.41)/lace)*exp(-max(0.,q-lace-.41)/(waveLength*.55));
                y[j]=field[j].get(r.noise(),j?right:left,froth,back,surge,streak);
            }
            const double shelter=1.-.29*win(c.lean()-1.04,c[Title]+.81,absolute,.94,.81);
            const double amount=g*sm((len-t)/(.56*scale))*shelter;
            o.add((bass+y[0])*amount,(bass+y[1])*amount);
        });
        double start=at+hit*scale;
        for(double t=start;t<start+scale*waveLength;t+=d.interval(.026)){
            const double center=std::clamp(pan+d(-.62,.62),-.94,.94);
            const double level=g*d(.066,.56)*exp(-(t-start)/waveLength);
            drop(t,center,level,Puddle);
        }
    }
    void water(){
        for(double t=-.39;t<c[Crossing]-.72;t+=d(.64,1.49))
            breaker(t,d(.64,1.08),d(.0067,.0151),d(-.75,.83),true);
        // A brief, impossible wave washes across the asphalt. Its direction
        // and profile return much later, in full, under the younger tree.
        const double length=c.traffic()-c.shoreEcho();
        breaker(c.shoreEcho()-.045,length/5.90,.0246,-.37,false);
        breaker(c.shoreEcho()+length*.21,length/7.04,.0143,.53,false);
        const double shore=c.sun()-.73,span=c[End]-shore;
        // The first visible water is still far away. By the time the two
        // figures resolve, the near edge of the wave is at their feet.
        breaker(shore-.34,.93,.0056,-.44,false);
        breaker(shore+span*.041,1.09,.0088,.53,false);
        breaker(c.water()-.40,1.20,.0204,-.37,false);
        breaker(c.clear()-.23,.92,.0114,.57,false);
        breaker(shore+span*.397,1.17,.0193,-.13,false);
        breaker(shore+span*.545,.81,.0099,.39,false);
        breaker(shore+span*.638,1.19,.0173,.43,false);
        breaker(shore+span*.785,1.11,.0131,-.49,false);
        breaker(shore+span*.918,.94,.0082,.16,false);
    }
};

inline void atmosphere(Stage &a){
    if(a.section("rain")){Air rain(a);rain.bed();rain.rain();}
    if(a.section("sea")){Air sea(a);sea.d=Dice(1814001);sea.water();}
}
