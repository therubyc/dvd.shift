#define NOMINMAX
#include <windows.h>
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/gui/iplugview.h"
using namespace Steinberg;
using namespace Steinberg::Vst;
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
auto lib=LoadLibraryA(".\\dvd.shift02.vst3");assert(lib);
auto factory=((IPluginFactory*(*)())GetProcAddress(lib,"GetPluginFactory"))();
PClassInfo info;assert(!factory->getClassInfo(0,&info));
auto file=fopen("demo.raw","wb");
for(int sr:{44100,48000,96000})for(int k=-1;k<60;k++){
 IComponent*c=nullptr;assert(!factory->createInstance(info.cid,IComponent_iid,(void**)&c));c->initialize(nullptr);
 IAudioProcessor*a;IEditController*b;
 assert(!c->queryInterface(IAudioProcessor_iid,(void**)&a));assert(!c->queryInterface(IEditController_iid,(void**)&b));
 if(k==0){auto view=b->createView("editor");assert(view);auto h=CreateWindowA("STATIC","",WS_POPUP,0,0,740,400,nullptr,nullptr,nullptr,nullptr);assert(!view->attached(h,"HWND"));view->removed();view->release();DestroyWindow(h);}
 b->setParamNormalized(0,k<0?0:k/59.);b->setParamNormalized(5,.64);b->setParamNormalized(10,k<0);
 ProcessSetup setup{kRealtime,kSample32,128,double(sr)};assert(!a->setupProcessing(setup));c->setActive(1);a->setProcessing(1);
 float l[128],r[128],*ch[]={l,r};AudioBusBuffers buf;buf.numChannels=2;buf.channelBuffers32=ch;
 ProcessData d;d.numInputs=d.numOutputs=1;d.inputs=d.outputs=&buf;double peak=0,sum=0;
 for(int n=0;n<sr*4;n+=128){
 d.numSamples=std::min(128,sr*4-n);
 for(int j=0;j<d.numSamples;j++){
 double t=double(n+j)/sr,x=0;
 for(int z=0;z<3;z++){
 double u=t-(z==0?0:z==1?.75:1.75);if(u<0)continue;
 for(double f:{146.83,220.,261.63,329.63,349.23}){
 double w=6.283185307*f*u*(z==1?.890899:z==2?1.122462:1.);
 x+=.084*(1-exp(-u*750))*exp(-u*(z==1?6:3))*(sin(w+1.6*exp(-9*u)*sin(2.001*w))+.24*sin(3*w));}}
 l[j]=r[j]=x;}
 assert(!a->process(d));
 for(int j=0;j<d.numSamples;j++)for(auto p:ch){assert(std::isfinite(p[j]));peak=std::max(peak,fabs(p[j]));sum+=p[j]*p[j];if(sr==48000)fwrite(p+j,4,1,file);}}
 printf("%d %d %.4f %.3f\n",sr,k,peak,sum);assert(peak<4&&sum>1);
 a->setProcessing(0);c->setActive(0);b->release();a->release();c->terminate();c->release();}
fclose(file);factory->release();}
