// Optional metering pass. Reads the raw stdout of the renderer on stdin.
#include "stage.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct Meter {
    double la=0,ra=0,ll=0,rr=0,lr=0,pe=0,delta=0;
    int n=0;
    double lastL=0,lastR=0;
    void add(Stereo q){
        const double L=q.l, R=q.r;
        la+=L;ra+=R;ll+=L*L;rr+=R*R;lr+=L*R;pe=max(pe,max(fabs(L),fabs(R)));
        delta=max(delta,max(fabs(L-lastL),fabs(R-lastR))); lastL=L;lastR=R;n++;
    }
    void print(double a,double b){
        const double rms=sqrt((ll+rr)/max(1,2*n));
        printf("%6.2f–%6.2f   %5.1f   %5.1f   %5.1f   %5.2f   %5.2f   %6.1f   %5.1f\n",a,b,dB(rms),dB(pe),
            dB(sqrt((ll+rr+2.*lr)/(4*n)))-dB(rms),lr/max(1.e-18,sqrt(ll*rr)),dB(sqrt((ll+1.e-24)/(rr+1.e-24))),dB(max(fabs(la),fabs(ra))/n),dB(delta));
    }
};
int main(int argc,char** argv){
    if(argc>=2 && !strcmp(argv[1],"--duration")){
        printf("%.9f\n",Cut::seconds());return 0;
    }
    if(argc>=2 && !strcmp(argv[1],"--clips")){
        Cut t{Cut::seconds()};
        auto clip=[](const char* name,double begin,double end){
            printf("%s %.9f %.9f %.9f\n",name,begin,end,max(.01,end-begin-.132));
        };
        clip("harbour",0,t[Paper]);
        clip("map",t[Paper]-.18,t[Seat]+.16);
        clip("passing",t(City,.18),t(City,.916));
        clip("shop",t[Shutter],t[Market]);
        clip("paces",t.firstStep()-1.15,t.lastStep()+1.72);
        clip("tin",t[Lid]-.49,t[Shore]+1.5);
        clip("shore",t[Shore],t[End]);
        return 0;
    }
    if(argc>=2 && !strcmp(argv[1],"--cues")){
        Cut t{argc>2?atof(argv[2]):Cut::seconds()};
        vector<std::pair<double,std::string>> cues;
        auto mark=[&](double when,const char* what){cues.emplace_back(when,what);};
        puts("   seconds    frame     sample   cue");
        mark(0,"harbour");mark(t[Crossing],"crossing");mark(t[Paper],"map");
        mark(t.mapBegin(),"first paper movement");mark(t.mapTurn(),"second paper movement");
        mark(t[Seat],"tram seat");mark(t[City],"tram ride");mark(t.tramDing(),"tram bell");mark(t.windowCentre(),"passing tram");
        mark(t[Shutter],"shop");mark(t.raise(),"shutter moves");mark(t.pause(),"grip changes");
        mark(t.push(),"second push");mark(t.raised(),"shutter stops");
        mark(t[Father],"clock insert");mark(t[Bank],"back to wide");
        for(int i=0;i<6;i++)mark(t.secondHand(i),"clock");
        mark(t.fatherLeft(),"father left foot");mark(t.fatherRight(),"father right foot");
        mark(t.green(),"green light and modern street");mark(t[Market],"market");mark(t.fruit(),"rain off the market canopy");mark(t.roofs(),"roofs");
        mark(t[Gap],"harbour through apartments");mark(t[Clue],"map clue");mark(t.shoreEcho(),"surf on asphalt");mark(t.traffic(),"traffic returns");mark(t.edgeFlex(),"paper edge flex");
        for(int i=0;i<12;i++){char buf[18];snprintf(buf,sizeof buf,"pace %d",i+1);mark(t.pace(i),buf);}
        mark(t[Paces],"shoes on the line");mark(t[Tree],"banyan");mark(t.local(Tree,148),"umbrella lifted");mark(t.local(Tree,168),"hand reaches the roots");mark(t[Niche],"niche");mark(t.grit(),"loose grit");mark(t.tinInFocus(),"tin in focus");
        mark(t[Lid],"lid");mark(t.click(),"seal gives");mark(t.caught(),"lid at end stop");
        mark(t.rattle(),"rattle");mark(t[Shells],"painted shells");mark(t.shellB(),"sunlight");
        mark(t[Shore],"woman seated");mark(t.sun(),"light warms");mark(t.water(),"water first visible");mark(t.child(),"child and father");mark(t.clear(),"sea returned");mark(t.lean(),"lean");mark(t[Title],"title");mark(t[End],"end");
        std::stable_sort(cues.begin(),cues.end(),[](const auto &a,const auto &b){return a.first<b.first;});
        for(auto &[when,what]:cues)
            printf("%10.4f  %7d  %9d   %s\n",when,int(std::lround(when*24)),frames(when),what.c_str());
        return 0;
    }
    const Cut c{argc>1?atof(argv[1]):Cut::seconds()};
    const double hop=argc>2?atof(argv[2]):0.;
    int n=0,j=0;
    Meter all,block;
    Stereo row[1024];
    double begin=0;
    puts("  start     end     RMS     max     mono     corr    L/R      DC    step");
    while(size_t got=fread(row,sizeof(Stereo),1024,stdin)){
        for(size_t i=0;i<got;i++){
            if(!std::isfinite(row[i].l)||!std::isfinite(row[i].r))return 2;
            all.add(row[i]);block.add(row[i]);n++;
            const double end=hop>0 ? min(c.duration,(j+1)*hop) : c[min(int(End),j+1)];
            if(n>=frames(end)){
                block.print(begin,end);
                block=Meter();block.lastL=all.lastL; block.lastR=all.lastR; j++;begin=end;
            }
        }
    }
    all.print(0,c.duration);return n!=frames(c.duration);
}
