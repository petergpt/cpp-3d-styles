#pragma once
#define NOMINMAX
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <gdiplus.h>
#include <vector>
#include <cstdio>
#include <cstdint>
using Pixel=uint32_t;
using Pixels=std::vector<Pixel>;
void ck(HRESULT hr){if(FAILED(hr)){fprintf(stderr,"Media Foundation error %08lx\n",hr);exit(1);}}
struct Video{
 IMFSinkWriter* writer=nullptr;
 DWORD stream=0;
 int w,h;
 int n=0;
 Video(const wchar_t* name,int W,int H):w(W),h(H){
  ck(MFCreateSinkWriterFromURL(name,nullptr,nullptr,&writer));
  for(int i=0;i<2;i++){
   IMFMediaType* m;ck(MFCreateMediaType(&m));
   ck(m->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video));
   ck(m->SetGUID(MF_MT_SUBTYPE,i?MFVideoFormat_RGB32:MFVideoFormat_H264));
   ck(m->SetUINT32(MF_MT_INTERLACE_MODE,MFVideoInterlace_Progressive));
   ck(MFSetAttributeSize(m,MF_MT_FRAME_SIZE,w,h));
   ck(MFSetAttributeRatio(m,MF_MT_FRAME_RATE,30,1));
   ck(MFSetAttributeRatio(m,MF_MT_PIXEL_ASPECT_RATIO,1,1));
   if(i){
    ck(m->SetUINT32(MF_MT_DEFAULT_STRIDE,UINT32(-w*4)));
    ck(writer->SetInputMediaType(stream,m,nullptr));
   }else{
    ck(m->SetUINT32(MF_MT_AVG_BITRATE,w*h*4));
    ck(writer->AddStream(m,&stream));
   }
   m->Release();
  }
  ck(writer->BeginWriting());
 }
 void push(const Pixels& p){
  IMFSample* s; IMFMediaBuffer* b;BYTE* data;
  ck(MFCreateMemoryBuffer(w*h*4,&b));ck(b->Lock(&data,nullptr,nullptr));
  for(int y=0;y<h;y++)memcpy(data+(h-y-1)*w*4,p.data()+y*w,w*4);
  ck(b->Unlock()); ck(b->SetCurrentLength(w*h*4));ck(MFCreateSample(&s));ck(s->AddBuffer(b));
  long long t=n*10000000LL/30;n++;
  ck(s->SetSampleTime(t));ck(s->SetSampleDuration(n*10000000LL/30-t));
  ck(writer->WriteSample(stream,s));s->Release();b->Release();
 }
 ~Video(){ck(writer->Finalize());writer->Release();}
};
void savePNG(const wchar_t* name,Pixels& p,int w,int h){
 Gdiplus::Bitmap b(w,h,w*4,PixelFormat32bppRGB,(BYTE*)p.data());
 CLSID id={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0x0,0x0,0xf8,0x1e,0xf3,0x2e}};
 if(b.Save(name,&id)!=Gdiplus::Ok)exit(6);
}
struct Init{
 ULONG_PTR token;
 Init(){
  ck(CoInitializeEx(nullptr,COINIT_MULTITHREADED));ck(MFStartup(MF_VERSION));
  Gdiplus::GdiplusStartupInput in;Gdiplus::GdiplusStartup(&token,&in,nullptr);
 }
 ~Init(){Gdiplus::GdiplusShutdown(token); MFShutdown();CoUninitialize();}
};
