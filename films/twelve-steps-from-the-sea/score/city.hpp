#pragma once
#include "objects.hpp"

struct CitySounds: Objects {
    explicit CitySounds(Stage &aa):Objects(aa,5383121){}
    void horn(double at,double p,double g,double len,double detune) {
        // Two air columns fed by the same unsteady pressure.
        Dice n(d.bits());
        Band reed(522.,1.7),air(963.,.90);
        Low drift(2.3),turb(13.),distance(860.);
        double low=d.u(),high=d.u();
        a.mono(at,len,p,g,.77,[&](double t){
            const double breath=sm(t/.213)*sm((len-t)/.47);
            const double start=-.003*(1.-sm(t/.285))-.0015*sm((t-len+.28)/.28);
            const double pressure=1.+start+drift(n.noise())*.31+turb(n.noise())*.031;
            low+=dt*137.7*detune*pressure;
            high+=dt*207.55*detune*pressure;
            const double s=.71*wave(low)+.39*wave(2.*low+.02)+.235*wave(3.*low+.11)+.19*wave(4*low-.24)
                     +.50*wave(high)+.32*wave(2.*high+.16)+.16*wave(3.*high)+.105*wave(5.*low+.13);
            const double w=n.noise();
            return distance(s+.025*reed.norm(w)+.012*air.norm(w))*breath*(.87+.13*breath);
        });
    }
    void diesel(double at,double length,double gain,double p,double rps){
        Dice n(d.bits());
        Band block(73.,1.72),floor(175.,1.61),shaft(318.,2.73),brass(489.,.94);
        Low speed(.91),chop(13.),blur(620.);
        double crank=0.;
        a.mono(at,length,p,gain,.21,[&](double t) {
            double x=n.noise();
            crank+=dt*rps*(1.+speed(n.noise())*6.3+.025*wave(t*.24));
            double wobble=1.+.16*wave(crank)+.058*wave(4.*crank+.18)+.055*wave(6.*crank+.31);
            double pulse=pow(.5+.5*wave(3.*crank+.02*wave(crank)),5.);
            const double bed=.58*block.norm(x)+.25*floor.norm(x)+.13*shaft.norm(x)+.082*brass.norm(x);
            const double drive=.32*wave(3.*crank)+.17*wave(6.*crank)+.135*wave(4.*crank+.41)+.28*(pulse-.23);
            return blur((drive+bed)*wobble)*(1.+.17*chop(n.noise())*38.)*win(0.,length,t,.87,1.64);
        });
    }
    void gull(double at,double p,double g,double f,double len){
        // A very distant rough call. The two sides of the syrinx separate
        // slightly at the top of the pitch contour and rejoin at the fall.
        Dice n(d.bits());
        Band breath(1890.,1.08),res(1180.,1.23);
        Low rough(61.),vib(11.),soft(1680.);
        double x=0.,y=.27;
        a.mono(at,len,p,g,.78,[&](double t) {
            const double u=t/len;
            const double q=sm(u/.235)*(1.-sm((u-.26)/.81));
            const double jitter=rough(n.noise())*.49+vib(n.noise())*.75;
            const double hz=f*(.73+.43*q+.036*wave(12.*t)*u+jitter);
            x+=dt*hz;y+=dt*hz*(1.015+.058*q+.012*wave(7.*t));
            const double body=.44*wave(x)+.29*wave(y)+.28*wave(2.*x+.13)+.12*wave(3*y+.23)+.21*breath.norm(n.noise());
            return soft(.73*body+.56*res(body))*win(0.,1.,u,.17,.44);
        });
    }
    void harbour(){
        diesel(-1.04,c[Crossing]+1.72,.0024,-.31,13.61);
        const double h=c(Ferry,.241);
        horn(h,.36,.0021,1.76,.992);
        horn(h+.37,-.51,.0005,1.89,.9919);
        horn(h+.73,.81,.0002,1.77,.993);
        // Fender rubbing a wet pier, then a taut line and two metal shackles.
        stroke(c(Ferry,.555),.64,-.66,.0066,364.,.84,.39);
        strike(c(Ferry,.603),-.58,.022,1.,1.,.35,.36,{{78,.84,.082},{151,.53,.042},{260,.25,.037},{724,-.19,.028}},.0022);
        strike(c(Ferry,.667),-.61,.014,1.,1.,.75,.41,{{369,.48,.108},{1179,-.42,.066},{1847,.265,.051},{2641,.18,.027}});
        strike(c(Ferry,.690),-.59,.0072,1.13,.77,.62,.41,{{369,.48,.108},{1179,-.42,.066},{1847,.265,.051},{2641,.18,.027}});
        // The opening ferry is still moving, far below the apartment window.
        // Let its last echo fall away as the nearer wall cuts off the view.
        horn(c(Gap,.024),-.19,.0012,1.61,.992);
        horn(c(Gap,.128),.57,.00034,1.75,.9919);
    }
    // Wheel noise at a moving listening angle, with a different arrival time
    // and a shadow at the far ear. Engine harmonics use radial velocity.
    void pass(double centre,double width,double g,double dir,double engine,bool spray=true,double gate=-1.) {
        Dice r(d.bits()),mod(d.bits());
        const double length=width*7.8;
        g*=.48;
        Band rumble(94.,.84),cabin(216.,.85),road(567.,.72),splash(1847.,.82),mist(4520.,.82);
        Band verge(255.,.63),wall(1130.,.77);
        Low move(2.),rate(.85),left(1800.),right(1800.);
        double piston=0.;
        a.stereo(centre-.5*length,length,[&](Stereo &o,double absolute,double t) {
            const double u=(t-.5*length)/width;
            const double curtain=gate<0.?1.:.035+.965*rise(gate-.026,gate+.105,absolute);
            const double air=sqrt(1.+u*u),angle=u/air;
            const double p=dir*angle*.94;
            const double focus=(1.-.72*win(c[Paper]-.41,c[Seat]+.29,absolute,.65,.67))
                 *(1.-.62*win(c[Clue]-.37,c.shoreEcho()+.14,absolute,.59,.60))
                 *(1.-.68*rise(c[Tree]-.42,c[Tree]+1.21,absolute));
            const double radius=curtain*focus*win(0.,length,t,width*1.23,width*1.46)/pow(air,1.41);
            const double wobble=1.+.15*move(mod.noise())*154.;
            const double rev=(1.-angle*.041+.006*wave(t*.28)+.92*rate(mod.noise()));
            piston+=dt*engine*rev;
            const double w=r.noise();
            const double body=.25*rumble.norm(w)+.27*cabin.norm(w);
            const double wheels=.30*road.norm(w)+.12*splash.norm(w)+.03*mist.norm(w);
            const double motor=.15*wave(piston)+.10*wave(2.*piston+.11)+.055*wave(3.*piston+.04)+.022*wave(7.*piston+.21);
            const double tyres=wobble*wheels*(spray?1.20:.53)*(.65+.39/air);
            const double echo=.19*verge.norm(r.noise())+.089*wall.norm(r.noise());
            const double y=(body+motor+tyres)*g*radius;
            const double l=left(y),rr=right(y);
            o.add(((1.-max(0.,p))*y+max(0.,p)*l)*sqrt(1.-.81*p)+echo*g*radius,
                  ((1.+min(0.,p))*y-min(0.,p)*rr)*sqrt(1.+.81*p)+echo*g*radius*.66);
        });
    }
    void bell(double at,double p,double g,double tune) {
        strike(at,p,g,tune,1.,.88,.56,{
           {412,.195,.29},{817,.79,.411},{834,-.21,.34},{1113,.17,.238},{1604,-.39,.25},
           {2087,.32,.133},{2116,-.13,.119},{2874,.173,.14},{3349,.094,.108},{5431,.071,.055}
        },.00092);
        strike(at-.011,p,g*.34,tune,.69,.63,.22,{{158,.73,.033},{549,.22,.022},{1878,.31,.010}});
    }
    void rail(double at,double p,double g,double pitch) {
        strike(at,p,g,pitch,.96,.39,.15,{{68,.72,.059},{127,.58,.049},{252,-.36,.026},{597,.21,.025},{1547,-.107,.012}},.00128);
        strike(at+.033,p-.067,g*.43,pitch*1.25,.65,.32,.17,{{102,.88,.055},{215,-.47,.033},{716,.22,.021}},.00153);
    }
    void window(double at,double p,double g) {
        strike(at,p,g,1.,1.,.41,.12,{{288,.53,.024},{681,-.31,.056},{1418,.29,.022},{2854,-.225,.014}});
        strike(at+.029,p,g*.42,1.02,.81,.38,.1,{{288,.41,.024},{681,-.32,.056},{1418,.34,.022}});
    }
    void ride(){
        const double start=c[Paper]-.62,end=c[Shutter]+.46;
        const double slide=c.windowCentre();
        Dice r(d.bits()),mod(d.bits());
        Band rail(59.,.89),train(134.,1.52),wood(256.,2.62),whir(583.,.79),wire(812.,1.21);
        Low speed(.82),shake(4.6);
        double axle=0.,motor=0.;
        a.mono(start,end-start,-.05,.0028,.13,[&](double t){
            const double x=r.noise();
            const double flow=1.+.092*wave(.087*t)-.044*wave(.14*t)+2.26*speed(mod.noise());
            axle+=dt*2.234*flow;
            motor+=dt*89.47*(.22+.78*flow);
            const double joints=.88+.147*wave(axle)+.072*wave(2.*axle+.1)+.105*shake(mod.noise())*91.;
            const double texture=.58*rail.norm(x)+.46*train.norm(x)+.22*wood.norm(x)+.13*whir.norm(x)+.07*wire.norm(x);
            const double electric=.18*wave(motor)+.102*wave(2.*motor)+.039*wave(7.*motor+.115);
            return (texture*joints+electric)*win(0,end-start,t,.82,1.85)* (1.-.39*rise(slide,slide+1.22,start+t));
        });
        for(double t=start+.82;t<end-.54;t+=d(1.10,1.61)){
            const double pan=d(-.42,.42),level=d(.0050,.0102)*(1.-.27*rise(slide,slide+.87,t));
            this->rail(t,pan,level,d(.95,1.1));
            this->rail(t+d(.17,.235),pan+.013,level*.72,d(.94,1.17));
            if(d.u()>.16)window(t+d(.044,.117),d(.41,.79),d(.0035,.0075));
        }
        bell(c.tramDing(),.63,.0392,1.);
        bell(c.tramDing()+.293,.41,.0341,1.004);
        const double width=max(.36,c.windowWidth());
        pass(slide,width*.62,.022,-1.,58.12,false);
        stroke(c.oncoming(),width*1.79,.12,.0039,317.,.59,.14);
        for(int j=0;j<4;j++){
            const double t=c(City,.448)+width*.38*j;
            this->rail(t,.69-j*.48,d(.010,.016),d(.85,1.17));
        }
        window(slide+.23,.62,.0123);
        // Loose washing in the sun, above a wooden tram still in motion.
        stroke(c(City,.681),.48,-.71,.0037,612.,1.1,.49);
        stroke(c(City,.739),.29,-.52,.0026,840.,1.03,.42);
        stroke(c(City,.818),.71,.46,.0027,1050.,.91,.31);
    }
    void roads(){
        pass(c(Crossing,.024),.87,.0105,1.,81.);
        pass(c(Crossing,.759),.76,.0088,-1.,64.);
        pass(c(Paper,.674),1.24,.00425,1.,73.);
        pass(c.green()+.517,.75,.0109,-1.,62.,true,c.green());
        pass(c(Bank,.858),.68,.0107,1.,85.);
        pass(c(Market,.26),.87,.0058,1.,63.);
        pass(c.roofs()+.78,1.07,.0052,-1.,61.);
        pass(c(Clue,.18),.77,.0062,1.,82.);
        // The returning bus wipes the phantom surf off the tarmac.
        pass(c.traffic()+.67,.63,.0118,-1.,56.,true,c.traffic()-.09);
        pass(c(Tarmac,.791),.82,.0064,1.,79.);
        pass(c.behindTree(),.71,.0062,1.,67.);
        // A traditional percussive pedestrian signal changes pulse with
        // the green man. Kept in the far plane, behind the near footfalls.
        for(double t=c.green()+.036;t<c[Market]-.13;t+=d(.122,.132)){
            const double level=.0040*(1.-.78*rise(c.green()+.72,c[Market],t));
            strike(t,.56,level,1.,1.,.47,.50,{{541,.36,.018},{1085,-.59,.009},{1981,.42,.007},{3247,.18,.006}},.00054);
        }
    }
    void leaves(double at,double len,double pan,double amount) {
        amount*=.58;
        // Broad leaves move in clusters when a gust reaches the branches.
        // The silent intervals on either side let the small contacts read.
        stroke(at,len,pan,amount*.64,793.,.93,.28);
        stroke(at+len*.18,len*.73,-pan*.57,amount*.45,1956.,1.2,.27);
        for(double x=.05;x<len;x+=d.interval(.062)){
            const double g=amount*win(0,len,x,len*.24,len*.43);
            const double offset=d(-.32,.33);
            stroke(at+x,d(.018,.085),pan+offset,g*d(.15,.71),d(1300.,4760.),1.54,.25);
            if(d.u()<.3)
                stroke(at+x+d(.029,.076),d(.017,.054),pan+offset,g*d(.14,.44),d(931.,2360.),1.08,.28);
        }
    }
    void tree(){
        leaves(c(Tree,.22),2.11,.49,.0028);
        leaves(c(Tree,.68),1.47,-.63,.00235);
        leaves(c[Shore]-.24,2.54,.46,.00163);
        leaves(c.sun()-.82,2.16,-.56,.00283);
        leaves(c.child()+1.63,2.69,.51,.00265);
        leaves(c.lean()-.46,3.17,-.47,.00303);
        leaves(c[Title]+.59,2.18,.52,.00184);
    }
    void market(){
        // Rattling metal trolley, wood against a crate, thin ceramic bowls
        // touched together, loose canvas snapping above the stalls.
        for(double t=c(Market,.041);t<c(Market,.413);t+=d(.044,.21)){
            const double u=(t-c[Market])/(c.roofs()-c[Market]);
            const double p=-.77+1.36*u;
            strike(t,p,d(.0025,.0065)*(1.08-.29*u),d(.981,1.022),d(.65,1.12),.56,.38,
                {{139,.56,.049},{311,-.47,.034},{818,.29,.034},{1516,-.21,.031},{2848,.12,.021}});
        }
        for(double f:{.102,.166,.361,.423}){
            const double t=c(Market,f);
            strike(t,.51,d(.0075,.0135),d(.86,1.16),1.,.44,.33,{{109,.52,.064},{236,.66,.037},{507,-.27,.026},{984,.15,.016}},.0011);
        }
        for(double f:{.207,.232,.245}){
            strike(c(Market,f),-.55,d(.0045,.0081),d(.95,1.11),.78,.71,.49,
              {{917,.32,.092},{1392,-.59,.124},{2399,.28,.067},{2602,.31,.047},{3870,.21,.043}});
        }
        stroke(c(Market,.32),.59,.65,.0047,732.,.98,.34);
        stroke(c(Market,.49),.55,-.39,.0041,481.,.87,.25);
        stroke(c.roofs()+.29,1.47,.34,.0039,552.,.91,.23);
        stroke(c.fruit()-.12,.31,.16,.0017,1207.,.93,.23);
    }
};

inline void street(Stage &a) {
    if(a.section("harbour")){CitySounds f(a);f.harbour();}
    if(a.section("tram")){CitySounds f(a);f.ride();}
    if(a.section("street")){CitySounds f(a);f.roads();f.market();f.tree();}
}
