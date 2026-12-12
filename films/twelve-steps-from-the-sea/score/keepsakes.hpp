#pragma once
#include "objects.hpp"

struct Hands:Objects {
    explicit Hands(Stage &aa,u64 seed):Objects(aa,seed){}

    // A step is three separate contacts. A harder heel edge, flexible sole
    // and finally the small wet release of the shoe. The ground carries the
    // low resonances and the weight shifts between the shoes.
    void step(double at,double p,double g,double size,bool wet,bool floor=false) {
        const double tune=d(.863,1.125)*size,swivel=d(-.04,.043);
        const double lift=d(.165,.241),plant=d(.051,.091);
        const double wash=floor?.31:.19;
        stroke(at-d(.043,.066),d(.074,.113),p,g*d(.07,.14),wet?1720.:811.,.92,wash);
        strike(at,p,g,tune,d(.87,1.106),floor?.47:.36,wash,{
            {83,.62,.047},{139,.49,.038},{211,-.32,.027},{412,.21,.022},
            {813,.16,.012},{1743,-.12,.008},{2780,.071,.006}
        },.00147);
        strike(at+plant,p+swivel,g*d(.39,.59),tune*.91,d(1.06,1.45),.21,wash,{
              {71,.67,.052},{137,.51,.032},{273,-.41,.027},{523,.132,.014}
        },.00272);
        if(floor)strike(at+.015,p,g*.33,tune,1.,.21,.32,
            {{89,.74,.081},{181,-.41,.064},{370,.23,.041},{463,-.18,.031}},.00196);
        stroke(at+.013,lift+.074,p,g*d(.08,.135),wet?1360.:610.,.94,.16);
        if(wet){
            stroke(at+.004,d(.049,.112),p+swivel,g*.09,2770.,1.14,.13);
            stroke(at+lift,.080,p+swivel,g*.043,1560.,.95,.15);
            for(int i=0;i<7;i++){
                const double h=at+.016+.121*sq(d.u());
                strike(h,p+d(-.06,.06),g*d(.012,.052),d(.81,1.63),d(.51,1.21),.58,.11,
                   {{930,.57,.003},{1876,-.37,.002},{2461,.25,.0025}},.00021);
            }
        }
    }
    void feet(){
        // Several out-of-phase walkers fill the overhead crossing. Their
        // trajectories pass in opposite directions, each at its own gait.
        for(int j=0;j<7;j++){
            const double cadence=d(.361,.587),phase=d(-.19,.47);
            double p=d(-.81,.81),direction=(p<0?1.:-1.)*d(.061,.129);
            const double size=d(.83,1.33),base=d(.0025,.0065);
            int i=0;
            for(double t=c[Crossing]+phase;t<c[Paper]-.074;t+=cadence*d(.91,1.07)){
                const double pos=std::clamp(p+i*direction,-.94,.94);
                const double weight=win(c[Crossing]-.42,c[Paper]+.14,t,.78,.65);
                step(t,pos,base*weight*d(.63,1.22),size,true);i++;
            }
        }
        int i=0;
        for(double t=c[Crossing]+.386;t<c[Paper]-.12;t+=d(.649,.74)){
            const double p=(i++%2?-.13:.087);
            step(t,p,d(.010,.016),1.09,true);
        }
        step(c.fatherLeft(),-.29,.0245,.866,false,true);
        step(c.fatherRight(),-.19,.0191,.901,false,true);
        for(double t=c.green()+.18;t<c[Market];t+=d(.48,.586))
            step(t,d(-.42,-.09),d(.014,.022),1.05,true);
        for(double t=c[Market]+.21;t<c(Market,.38);t+=d(.58,.73))
            step(t,d(-.31,.21),d(.006,.014),d(.93,1.11),true);
        stroke(c.local(Paces,9),.49,.094,.0037,870.,.87,.13);
        stroke(c.local(Paces,21),.367,-.071,.0042,639.,1.2,.12);
        stroke(c.local(Tree,130),.63,.18,.0048,1391.,1.21,.19);
        stroke(c.local(Tree,154),.46,.063,.0035,878.,1.07,.21);
        // The first step is a correction. From the sixth the camera is across
        // the street. Follow the screen direction, letting distance thin the cloth.
        const double weight[]={.91,.81,.94,.88,.95,.88,1.04,.91,1.10,.94,1.07,1.18};
        for(int j=0;j<12;j++){
            const double t=c.pace(j);
            const double p=(j<5?-.057+(j%2?.064:-.064):.196-.023*(j-5))+d(-.021,.021);
            step(t,p,(j<5?.046:.032-.0013*(j-5))*weight[j],j%2?1.03:1.098,true);
            stroke(t+.167,d(.17,.301),-p,.00185,782.,1.12,.16);
            // Two steps on a hollow service cover, then grit in the tree pit.
            if(j==4 || j==5)
                strike(t+.011,p,.0126,j==4?.993:1.008,.87,.28,.28,
                  {{98,.73,.108},{164,-.47,.091},{395,.45,.079},{726,-.27,.035}},.0023);
            if(j>9) {
                stroke(t+.049,.143,p,.0062,2450.,1.49,.19);
                for(int k=0;k<6;k++)
                    strike(t+d(.069,.166),p+d(-.14,.14),d(.002,.0053),d(.54,1.42),.79,.45,.16,
                       {{711,.63,.009},{1456,-.41,.005},{2694,.25,.004}},.00029);
            }
        }
    }

    // Corrugated shop door. The rollers accelerate after the first tug and
    // each interlocking slat gives a short irregular pair of impacts.
    void roll(double start,double end,double gain,int push) {
        const double length=end-start;
        if(length<.024)return;
        double phase=0.;
        Dice r(d.bits());
        Band body(118.,2.32),rattle(412.,2.57),grit(1576.,.83),wheel(624.,3.71),spring(851.,5.76);
        Low grain(69.),motion(12.);
        a.mono(start,length,-.11,gain,.42,[&](double t){
            const double x=r.noise(),y=r.noise();
            const double u=t/length;
            const double speed=sm(u/.25)*(1.-sm((u-.68)/.32));
            const double tremor=grain(r.noise())*21.,wavelet=motion(r.noise())*49.;
            phase+=dt*(8.7+10.4*speed+1.09*wavelet);
            const double contacts=.84+.193*wave(phase)+.104*wave(phase*2.17)+.14*tremor;
            const double shudder=.51*body.norm(x)+.29*rattle.norm(x)+.18*grit.norm(x);
            const double squeak=(.17*wheel.norm(y)+.116*spring.norm(y))*sm((u-.14)/.25)*(.79+.31*wavelet);
            return (shudder*contacts+squeak)*(.34+.66*speed)*win(0.,1.,u,.072,.105);
        });
        double t=start+.042;
        int j=0;
        while(t<end-.025){
            const double u=(t-start)/length;
            const double speed=sm(u/.27)*(1.-sm((u-.63)/.37));
            const double g=gain*d(.71,1.51)*(.63+.37*speed);
            const double p=(j%2?-.23:.06)+d(-.08,.08);
            const double tune=d(.937,1.076)*(1.+.09*push+.057*u);
            strike(t,p,g,tune,d(.74,1.17),.53,.38,
                {{112,.78,.066},{184,-.48,.073},{268,.58,.044},{478,.24,.032},{929,-.24,.041},{1558,.21,.033},{2448,-.17,.012}});
            if(d.u()>.24)strike(t+d(.006,.022),p+.041,g*.62,tune*1.081,.83,.66,.34,
                {{253,.52,.049},{471,-.32,.046},{859,.34,.034},{1894,-.24,.014},{2711,.17,.011}});
            t+=d(.049,.077)/(speed+.46);j++;
        }
    }
    void stop(double at,double p,double level) {
        strike(at,p,level,.97,1.12,.52,.47,
            {{74,.67,.132},{143,.62,.095},{188,-.32,.087},{312,.31,.072},{529,-.19,.062},{970,.27,.049},{2140,-.12,.032}},.00104);
        strike(at+.048,p+.121,level*.42,1.,1.,.56,.46,
             {{138,.55,.071},{277,-.66,.058},{782,.33,.069},{1278,-.28,.046},{1782,.19,.03}});
    }
    void tick(double at,double p,double g,double tune,bool alternating){
        const double k=alternating?1.132:1.;
        strike(at,p,g,tune*k,.96,.75,.35,
               {{504,.17,.014},{1262,-.52,.010},{2187,.43,.008},{3161,-.24,.006},{5507,.16,.003}},.00023);
        strike(at+(alternating?.0082:.0128),p,g*.62,tune,.73,.49,.24,
               {{364,.34,.022},{1089,-.39,.014},{2488,.42,.006},{3511,.26,.004}},.00021);
    }
    void shop(){
        const double t=c.raise(),pause=c.pause(),push=c.push(),stopTime=c.raised();
        stroke(t-.165,.196,-.23,.0054,836.,.67,.25);
        stop(t-.015,-.1,.028);
        roll(t,pause,.0103,0);
        stop(pause,-.16,.022);
        strike(push-.026,.11,.027,1.02,.95,.45,.31,
          {{141,.65,.078},{341,.57,.037},{958,-.33,.026},{2191,.13,.016}});
        roll(push,stopTime,.0114,1);
        stop(stopTime,.01,.040);
        for(double f:{3.54,3.64,3.77,3.87}){
            const double t=c.wide(f);
            strike(t,d(-.25,.17),.018*(1.-.69*(f-3.54)/.33),d(.91,1.13),.91,.56,.41,
                  {{183,.58,.081},{492,-.56,.062},{1031,.23,.048},{1751,-.13,.036}});
        }
        // The nearest wall clock is tied to the changing second hand.
        // More distant clocks simply fade in as light reaches the room.
        const double start=c.raised()+.18,end=c.green();
        // The close-up plays at real time. A quieter tail follows it back
        // into the wide shot, with the last escapement lost at the light.
        for(int j=-2;j<=5;j++)
            tick(c.secondHand(j),-.22,j<0?.0124:j<3?.0334:j==3?.0205:.0124,1.,j%2);
        for(int j=0;j<3;j++){
            const double stride=j==0?.5011:j==1?.3996:.2493;
            const double tune=j==0?.68:j==1?1.37:1.86;
            const double p=j==0?.39:j==1?-.63:.61;
            int i=0;
            for(double x=start+d(.01,.37);x<end-.026;x+=stride){
                const double zoom=win(c[Father]-.23,c[Bank]+.23,x,.36,.37);
                const double g=.32*(j==0?.0096:j==1?.0051:.0028)*win(start,end,x,.86,.33)*(.76+.24*zoom);
                tick(x,p,g,tune,i++%2);
            }
        }
        stroke(c.wide(3.85),.58,.17,.0031,1160.,.96,.19);
        stroke(c.wide(5.71),.42,-.13,.0027,764.,.91,.23);
    }
    void paper(double at,double len,double p,double g) {
        g*=.74;
        stroke(at,len,p,g*.38,1764.,.96,.15);
        stroke(at+len*.09,len*.69,p+.06,g*.15,2550.,1.41,.13);
        stroke(at+len*.24,len*.65,p-.06,g*.19,449.,1.12,.12);
        for(double x=.023;x<len-.013;x+=d.interval(.022)){
            const double strength=win(0,len,x,len*.28,len*.22);
            strike(at+x,p+d(-.084,.084),g*d(.055,.58)*strength,d(.68,1.72),d(.33,.87),.46,.13,
              {{541,.27,.012},{1128,-.38,.007},{2187,.45,.005},{4252,.24,.004}},.00018);
        }
    }
    void maps(){
        paper(c.mapBegin(),c.mapFold()-c.mapBegin(),-.12,.0158);
        paper(c.mapTurn(),c.mapSettle()-c.mapTurn(),.21,.0124);
        paper(c(Clue,.041),.53,-.11,.0167);
        paper(c.edgeFlex()-.16,.41,.21,.0128);
        paper(c.edgeFlex()+.26,.18,.19,.0086);
    }
    // The lid and base vibrate separately. Held in a hand, the body of the
    // tin has much less sustain than the unsecured lid.
    void tin(double at,double p,double level,double note,double life,double hard){
        strike(at,p,level,note,life,hard,.20,
          {{217,.57,.074},{389,-.53,.067},{576,.39,.073},{764,.21,.047},{1077,-.32,.056},
           {1469,.19,.038},{2397,-.21,.027},{3112,.14,.017},{4223,.087,.012}},.00063);
    }
    void lid(double at,double p,double level,double life) {
        strike(at,p,level,1.,life,.78,.24,
         {{403,.53,.118},{646,-.63,.113},{890,-.43,.086},{1266,.33,.108},{1681,.18,.092},
          {1967,-.26,.072},{3259,.19,.046},{4517,.107,.021},{5710,-.066,.019}},.00032);
    }
    void effort(double at,double len,double p,double g) {
        // An uneven, gritty hinge. Breaches in the friction occur in clumps.
        Dice r(d.bits());
        Band low(477.,1.79),edge(2467.,1.47),bolt(1338.,3.93),grit(4280.,.87);
        Low noise(26.),catching(4.8);
        a.mono(at,len,p,g,.21,[&](double s){
            const double u=s/len,w=r.noise();
            const double rough=std::clamp(.96+.27*noise(r.noise())*44.+.42*catching(r.noise())*93.,0.,2.26);
            const double v=.32*low.norm(w)+.23*bolt.norm(w)+.13*edge.norm(w)+.035*grit.norm(w);
            return v*win(0.,1.,u,.15,.29)*rough;
        });
        for(double x=.03;x<len-.011;x+=d.interval(.055)) {
            double g1=g*d(.4,2.07)*win(0,len,x,.041,.067);
            strike(at+x,p,g1,d(.84,1.12),d(.41,.91),.64,.21,
                {{573,.56,.019},{1023,-.67,.013},{1534,.34,.012},{2671,.27,.007}},.00031);
        }
    }
    void air(double at,double len,double p,double g,bool out) {
        // Unvoiced close breath, with only the moving formants of the mouth.
        Dice r(d.bits());
        Band throat(out?399.:592.,1.35),mouth(out?943.:1220.,1.86),hiss(out?2328.:3081.,1.02);
        Low modulation(12.),soft(2260.);
        g*=.42;
        a.mono(at,len,p,g,.12,[&](double s){
            const double w=r.noise();
            const double v=(.29*throat.norm(w)+.45*mouth.norm(w)+.23*hiss.norm(w));
            return soft(v)*(1.+.17*modulation(r.noise())*51.)*win(0.,1.,s/len,out?.24:.53,out?.67:.32);
        });
    }
    void box(){
        // A lens moving past stone and roots. The tin is still untouched.
        const double len=c.gritStop()-c.grit();
        stroke(c.grit(),len,-.11,.0026,1310.,1.38,.26);
        stroke(c.grit()+.065,len*.67,-.09,.0018,389.,.97,.28);
        for(double t=c.grit()+.06;t<c.gritStop();t+=d.interval(.086)){
            const double w=win(c.grit(),c.gritStop(),t,.18,.32);
            const double p=d(-.21,.047);
            strike(t,p,d(.0021,.0082)*w,d(.67,1.33),d(.55,.93),.46,.31,
                 {{428,.41,.013},{869,-.52,.009},{1798,.39,.006},{2391,.18,.004}},.00031);
        }
        // Only now is the object in her hands.
        stroke(c[Lid]+.04,.38,.03,.0034,656.,.94,.15);
        // The thumb tries the edge once before the seal gives.
        tin(c.tryLid(),-.026,.0138,.94,.53,.41);
        effort(c.tryLid()+.014,max(.023,c.click()-c.tryLid()-.014),.096,.0042);
        tin(c.click()-.013,.03,.0218,.99,.59,.65);
        lid(c.click(),.072,.052,1.);
        lid(c.click()+.041,.038,.0142,.69);
        stroke(c.click()+.22,.49,-.14,.00321,896.,.72,.17);
        effort(c(Lid,.318),c(Lid,.545)-c(Lid,.318),.09,.0019);
        effort(c(Lid,.637),c(Lid,.801)-c(Lid,.637),.05,.00125);
        tin(c.caught(),-.02,.0189,.975,.63,.54);
        lid(c.caught()+.008,.082,.0236,.97);
        lid(c.rattle(),.09,.0065,.73);
        // An intake and a very slow release are the only close sounds as
        // the shells come into focus. Leave their stillness undisturbed.
        air(c[Shells]+.28,1.02,-.087,.0029,false);
        air(c.shellB()-.51,1.86,.041,.00268,true);
        stroke(c.shellA()+.23,.29,-.19,.00127,671.,.73,.16);
    }
};
inline void smallSounds(Stage &a){
    if(a.section("steps")){Hands h(a,9841);h.feet();}
    if(a.section("shop")){Hands h(a,28317);h.shop();}
    if(a.section("paper")){Hands h(a,47881);h.maps();}
    if(a.section("tin")){Hands h(a,3211);h.box();}
}
