#pragma once
#include <algorithm>
#include <array>
#include <cmath>

// Frame-accurate edit decision list. Match the order of cut.json in the
// parent folder. End is the exclusive endpoint of the print master.
enum Shot { Ferry, Crossing, Paper, Seat, City, Shutter, Father, Bank, Market, Roofs, Gap,
            Clue, Tarmac, Paces, Tree, Niche, Lid, Shells, Shore, Title, End };
struct Cut {
    static constexpr std::array<int,End+1> frame = {
        0, 150, 324, 468, 576, 846, 984, 1062, 1236, 1296, 1392,
        1476, 1560, 1740, 1854, 2028, 2148, 2274, 2454, 2814, 2946
    };
    static constexpr double seconds(){return frame[End]/24.;}
    double duration;
    double operator[](int s) const { return frame[s] * duration / frame[End]; }
    double operator()(int s, double f) const { return (*this)[s]+f*((*this)[s+1]-(*this)[s]); }
    double local(int shot,int index) const {return (frame[shot]+index)*duration/frame[End];}
    double sync(int shot,double f) const {return local(shot,int(std::lround(f*(frame[shot+1]-frame[shot]-1))));}

    double mapBegin() const {return sync(Paper,.079);}
    double mapFold() const {return sync(Paper,.249);}
    double mapTurn() const {return sync(Paper,.579);}
    double mapSettle() const {return sync(Paper,.65);}
    double tramDing() const {return sync(City,.354);}
    double oncoming() const {return sync(City,.413);}
    double windowCentre() const {return sync(City,.497);}
    double windowWidth() const {return sync(City,.539)-sync(City,.466);}
    double oldCity() const {return sync(City,.51);}

    // The 312-frame wide shot resumes on its frame 138 after the insert.
    double wide(double sec) const {
        const int k=int(std::lround(311.*sec/13.));
        const int part=frame[Father]-frame[Shutter];
        return k<part?local(Shutter,k):local(Bank,k-part);
    }
    double raise() const {return wide(.52);}
    double pause() const {return wide(2.12);}
    double push() const {return wide(2.27);}
    double raised() const {return wide(3.48);}
    double fatherLeft() const {return wide(6.28);}
    double fatherRight() const {return wide(6.96);}
    double clockClose() const {return (*this)[Father];}
    double secondHand(int i) const {return local(Father,6+24*i);}
    double green() const {return local(Bank,73);}

    double fruit() const {return sync(Market,.873);}
    double roofs() const {return (*this)[Roofs];}
    double edgeFlex() const {return sync(Clue,.56);}
    double firstStep() const {return local(Paces,31);}
    double lastStep() const {return local(Tree,127);}
    double pace(int i) const {
        constexpr int heel[]={31,54,74,93,111,15,33,51,69,87,106,127};
        return local(i<5?Paces:Tree,heel[i]);
    }
    double shoreEcho() const {return (*this)[Tarmac];}
    double traffic() const {return shoreEcho()+2.60*duration/seconds();}
    double behindTree() const {return sync(Tree,.51);}
    double grit() const {return sync(Niche,.34);}
    double gritStop() const {return sync(Niche,.54);}
    double tinInFocus() const {return sync(Niche,.65);}
    double tryLid() const {return sync(Lid,.13);}
    double click() const {return sync(Lid,.19);}
    double caught() const {return sync(Lid,.91);}
    double rattle() const {return sync(Lid,.955);}
    double shellA() const {return sync(Shells,.205);}
    double shellB() const {return sync(Shells,.62);}
    double sun() const {return sync(Shore,.225);}
    double water() const {return sync(Shore,.33);}
    double child() const {return sync(Shore,.385);}
    double clear() const {return sync(Shore,.52);}
    double lean() const {return sync(Shore,.795);}
};
