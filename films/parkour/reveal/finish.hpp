#pragma once
#include "model.hpp"
namespace study {
// Resolve sub-pixel contours. The glass and moving character are added after
// this filter, so a fine pencil rule can never creep onto the moving figure.
static inline void settle(unsigned char* src,int width,int height){
    std::vector<unsigned char> aux(3*width*height);
    int weight=width>=3100?4:5;
    auto pass=[&](const unsigned char* in,unsigned char* out,int step,int start,int end){
        for(int i=start;i<end;i++)out[i]=(in[i-step]+weight*in[i]+in[i+step]+(weight+2)/2)/(weight+2);
    };
    const int n=width*3*height;
    memcpy(aux.data(),src,3);
    memcpy(aux.data()+n-3,src+n-3,3);
    pass(src,aux.data(),3,3,n-3);
    pass(aux.data(),src,3*width,3*width,n-3*width);
}
}
