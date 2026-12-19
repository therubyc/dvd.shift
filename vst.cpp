#define NOMINMAX
#ifdef _WIN32
#include <windows.h>
#endif
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/gui/iplugview.h"
using namespace Steinberg;
using namespace Steinberg::Vst;
#include "shift.h"
#include "pluginterfaces/vst/ivstevents.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#define IS(T) (!memcmp(iid,T##_iid,16))
#define LIFE std::atomic<uint32> refs{1};uint32 addRef() override{return ++refs;} uint32 release() override{auto n=--refs;if(!n)delete this;return n;}
#define Q(T) if(IS(T)){*o=static_cast<T*>(this);addRef();return kResultOk;}
#define OK return kResultOk;
#define FAILVST return kResultFalse;
static const TUID cid=INLINE_UID(0xDD551943,0x65164767,0x9284B022,0xBB11AF92);
void str16(TChar* dst,const char* s){while(*s)*dst++=*s++;*dst=0;}
struct FX final:IComponent,IAudioProcessor,IEditController{
 LIFE
 Engine eng; std::atomic<double> v[N];IComponentHandler* host=nullptr;
 FX(){for(int j=0;j<N;j++)v[j]=defaults[j];}
 ~FX(){setComponentHandler(nullptr);}
 tresult queryInterface(const TUID iid,void**o)override{
 if(IS(FUnknown)||IS(IPluginBase)){*o=static_cast<IComponent*>(this);addRef();OK}
 Q(IComponent) Q(IAudioProcessor) Q(IEditController) *o=nullptr;return kNoInterface;}
 tresult initialize(FUnknown*)override{OK}
 tresult terminate()override{setComponentHandler(nullptr);OK}
 tresult getControllerClassId(TUID)override{FAILVST}
 tresult setIoMode(IoMode)override{OK}
 int32 getBusCount(MediaType t,BusDirection dir)override{return t==kAudio||(t==kEvent&&dir==kInput);}
 tresult getBusInfo(MediaType t,BusDirection d,int32 i,BusInfo& b)override{
 if(i||!getBusCount(t,d))return kInvalidArgument;b={};b.mediaType=t;b.direction=d;b.channelCount=t==kEvent?16:2;b.busType=kMain;b.flags=BusInfo::kDefaultActive;str16(b.name,t==kEvent?"Tune":d?"Stereo Out":"Stereo In");OK}
 tresult getRoutingInfo(RoutingInfo&,RoutingInfo&)override{return kNotImplemented;}
 tresult activateBus(MediaType t,BusDirection,int32 i,TBool)override{return !i&&(t==kAudio||t==kEvent)?kResultOk:kResultFalse;}
 tresult setActive(TBool)override{OK}
 tresult setState(IBStream*s)override{double a[N];int32 n;if(!s||s->read(a,sizeof a,&n)||n!=sizeof a)return kResultFalse;for(double x:a)if(!std::isfinite(x))return kResultFalse;for(int j=0;j<N;j++)v[j]=unit(a[j]);OK}
 tresult getState(IBStream*s)override{double a[N];for(int j=0;j<N;j++)a[j]=v[j];return s?s->write(a,sizeof a):kResultFalse;}
 tresult setBusArrangements(SpeakerArrangement*a,int32 n,SpeakerArrangement*b,int32 m)override{return n==1&&m==1&&*a==3&&*b==3?kResultOk:kResultFalse;}
 tresult getBusArrangement(BusDirection,int32 i,SpeakerArrangement&a)override{if(i)return kInvalidArgument;a=3;OK}
 tresult canProcessSampleSize(int32 s)override{return s==kSample32?kResultOk:kResultFalse;}
 uint32 getLatencySamples()override{return 0;}
 uint32 getTailSamples()override{return uint32(eng.sr*30);}
 tresult setupProcessing(ProcessSetup&s)override{if(s.sampleRate<8000||s.sampleRate>768000||s.symbolicSampleSize!=kSample32)return kResultFalse;eng.init(s.sampleRate);OK}
 tresult setProcessing(TBool)override{OK}
 tresult process(ProcessData&d)override{
 if(auto c=d.inputParameterChanges)for(int j=0;j<c->getParameterCount();j++)if(auto q=c->getParameterData(j)){int32 t;double x;if(q->getPointCount()&&!q->getPoint(q->getPointCount()-1,t,x))setParamNormalized(q->getParameterId(),x);}
 if(!d.numInputs||!d.numOutputs||!d.numSamples){OK}
 if(d.symbolicSampleSize!=kSample32||eng.mask==0||d.inputs->numChannels!=2||d.outputs->numChannels!=2){FAILVST}
 auto a=d.inputs->channelBuffers32,b=d.outputs->channelBuffers32;double p[N];for(int j=0;j<N;j++)p[j]=v[j];
 int ei=0,ne=d.inputEvents?d.inputEvents->getEventCount():0; Event ev{};
 auto next=[&](){if(ei>=ne||d.inputEvents->getEvent(ei++,ev)!=kResultOk)ev.sampleOffset=d.numSamples;};next();
 for(int j=0;j<d.numSamples;j++){while(ev.sampleOffset<=j){if(ev.type==Event::kNoteOnEvent&&ev.noteOn.velocity>0)eng.note=ev.noteOn.pitch;next();}eng.tick(p,a[0][j],a[1][j],b[0][j],b[1][j]);}d.outputs->silenceFlags=0;OK}
 tresult setComponentState(IBStream*s)override{return setState(s);}
 int32 getParameterCount()override{return N;}
 tresult getParameterInfo(int32 j,ParameterInfo&b)override{
 if(unsigned(j)>=N)return kInvalidArgument;b={};b.id=j;str16(b.title,labels[j]);str16(b.shortTitle,labels[j]);b.defaultNormalizedValue=defaults[j];b.stepCount=j==0?59:j==Cross?3:j==Bypass?1:0;b.flags=ParameterInfo::kCanAutomate|(j==Bypass?ParameterInfo::kIsBypass:0)|((j==0||j==Cross)?ParameterInfo::kIsList:0);OK}
 tresult getParamStringByValue(ParamID j,double x,String128 s)override{if(j>=N)return kInvalidArgument;char a[32];sprintf(a,"%.1f %%",100*x);const char* routes[]={"Stereo","Mono In","Mid/Side","Swap Out"};str16(s,j==Cross?routes[int(unit(x)*3+.5)]:j==0?bank[slot(x)].name:j==Bypass?(x>.5?"On":"Off"):a);OK}
 tresult getParamValueByString(ParamID,TChar*,double&)override{FAILVST}
 double normalizedParamToPlain(ParamID j,double x)override{return x*(j==0?59:j==Cross?3:j==Bypass?1:100);}
 double plainParamToNormalized(ParamID j,double x)override{return x/normalizedParamToPlain(j,1);}
 double getParamNormalized(ParamID j)override{return j<N?v[j].load():0;}
 tresult setParamNormalized(ParamID j,double x)override{if(j>=N||!std::isfinite(x))return kInvalidArgument;v[j]=unit(x);OK}
 tresult setComponentHandler(IComponentHandler*h)override{if(h)h->addRef();if(host)host->release();host=h;OK}
 IPlugView* createView(FIDString)override;
};
struct Factory final:IPluginFactory{
 LIFE
 tresult queryInterface(const TUID iid,void**o)override{if(IS(FUnknown)||IS(IPluginFactory)){*o=this;addRef();OK}*o=nullptr;return kNoInterface;}
 tresult getFactoryInfo(PFactoryInfo*b)override{*b=PFactoryInfo("dvd","","",0);OK}
 int32 countClasses()override{return 1;}
 tresult getClassInfo(int32 i,PClassInfo*b)override{if(i)return kInvalidArgument;*b=PClassInfo(cid,PClassInfo::kManyInstances,kVstAudioEffectClass,"dvd.shift 02");OK}
 tresult createInstance(FIDString c,FIDString i,void**o)override{if(memcmp(c,cid,16))return kNoInterface;auto f=new FX;auto r=f->queryInterface(i,o);f->release();return r;}
};
#ifdef _WIN32
extern "C" __declspec(dllexport) IPluginFactory* GetPluginFactory(){return new Factory;}
extern "C" __declspec(dllexport) bool InitDll(){return true;}
extern "C" __declspec(dllexport) bool ExitDll(){return true;}
struct Panel final:IPlugView{
 LIFE
 FX* f; HWND win=nullptr;bool adv=false;int drag=-1,y0;double start;
 Panel(FX*x):f(x){f->addRef();}
 ~Panel(){removed();f->release();}
 tresult queryInterface(const TUID iid,void**o)override{if(IS(FUnknown)||IS(IPlugView)){*o=this;addRef();OK}*o=nullptr;return kNoInterface;}
 tresult isPlatformTypeSupported(FIDString t)override{return !strcmp(t,kPlatformTypeHWND)?kResultOk:kResultFalse;}
 void edit(int j,double x){f->v[j]=unit(x);if(f->host)f->host->performEdit(j,unit(x));}
 void end(){int j=drag;drag=-1;if(j>=0&&f->host)f->host->endEdit(j);}
 void click(int j,double x){if(f->host)f->host->beginEdit(j);edit(j,x);if(f->host)f->host->endEdit(j);}
 void paint(HDC d){
 auto ink=RGB(25,33,36),paper=RGB(231,231,219),hot=RGB(252,87,38),mint=RGB(178,242,196);
 auto box=[&](int x,int y,int w,int h,COLORREF c){RECT r{x,y,x+w,y+h};SetDCBrushColor(d,c);FillRect(d,&r,(HBRUSH)GetStockObject(DC_BRUSH));};
 auto txt=[&](int x,int y,const char*s,int size,COLORREF c){auto font=CreateFontA(-size,0,0,0,600,0,0,0,0,0,0,0,0,"Consolas");auto old=SelectObject(d,font);SetBkMode(d,TRANSPARENT);SetTextColor(d,c);TextOutA(d,x,y,s,strlen(s));SelectObject(d,old);DeleteObject(font);};
 box(0,0,740,400,paper);txt(20,10,"dvd.shift 02",30,ink);txt(193,21,"MULTI FX    /    20 + 60",14,ink);
 box(504,12,120,28,adv?hot:ink);txt(517,18,adv?"< SIMPLE":"ADVANCED >",16,paper);
 box(632,12,88,28,f->v[Bypass]>.5?hot:ink);txt(649,18,f->v[Bypass]>.5?"BYPASS":"ACTIVE",16,paper);
 box(20,53,700,166,ink);int id=slot(f->v[0]);char s[90];sprintf(s,"%02d   %s",id+1,bank[id].name);
 txt(40,68,s,20,mint);txt(40,94,modes[id/3].name,15,hot);txt(40,115,"< PREV     NEXT >",18,paper);txt(40,147,"BROWSE  /  60   +",16,paper);txt(40,179,"RESET MACROS",14,hot);
 if(!adv){
 for(int x=300;x<707;x+=8)for(int y=65;y<215;y+=8)SetPixel(d,x,y,RGB(82,91,84));
 int mode=id/3;
 double a=value(id,1,f->v[1]),b=value(id,2,f->v[2]),c=value(id,3,f->v[3]),r=value(id,4,f->v[4]);
 for(int i=0;i<2;i++)for(int x=0;x<390;x++){
 double t=x/390.,v=t*6.2831853,shape=0;
 if(mode==12||mode==13||mode==15||mode==16){int step=12+int(35*a+i*6*b);shape=(x%step<2?1:0)*exp(-t*(3-2*r))*(i?-1:1);}
 else if(mode>=6&&mode<=8)shape=std::tanh((1+4*c)*sin(v*(1+5*a)+i*3.14*r))*b;
 else if(mode==3||mode==4)shape=.7-1.6*pow(fabs(cos(v*(2+3*a)+i*b)),4+24*r);
 else if(mode==18)shape=sin(floor(t*(10+100*a))*(.2+b)+i);
 else shape=sin(v*(2+4*(i?b:a))+i*2*r+c*sin(v*3))*(.5+.45*cos(v*r));
 box(305+x,134+int(48*shape)+i*6,2,2,i?mint:hot);}
 }else for(int k=0;k<4;k++){
 int j=Cross+k,y=72+34*k;txt(289,y,labels[j],16,mint);box(376,y+6,244,4,RGB(70,80,74));box(376,y+5,int(244*f->v[j]),6,hot);if(k==0){const char* routes[]={"ST","MONO","M/S","SWAP"};sprintf(s,"%s",routes[int(f->v[j]*3+.5)]);}else sprintf(s,"%3d",int(f->v[j]*100+.5));txt(645,y,s,16,paper);}
 for(int j=1;j<=5;j++){
 int x=20+(j-1)*142;double v=j<=4?value(id,j,f->v[j]):f->v[j].load();box(x,238,131,2,ink);txt(x,248,j==5?"Mix":modes[id/3].knobs[j-1],19,ink);
 for(int k=0;k<49;k++){double a=2.35+k*4.72/48;box(x+62+41*cos(a),317+41*sin(a),3,3,k<=48*v?hot:ink);}
 double a=2.35+v*4.72;for(int z=25;z<=36;z++)box(x+62+z*cos(a),317+z*sin(a),4,4,hot);
 sprintf(s,"%03d",int(v*100+.5));txt(x+45,306,s,22,ink);}
 txt(20,373,"DRAG UP / DOWN     DOUBLE CLICK TO RESET",13,ink);txt(575,373,"STEREO   0.2.0",13,ink);
 }
 static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
 auto p=(Panel*)GetWindowLongPtr(h,GWLP_USERDATA);if(!p)return DefWindowProcA(h,m,w,l);
 int x=short(LOWORD(l)),y=short(HIWORD(l));
 if(m==WM_PAINT){PAINTSTRUCT ps;auto dc=BeginPaint(h,&ps);auto d=CreateCompatibleDC(dc);auto b=CreateCompatibleBitmap(dc,740,400);auto old=SelectObject(d,b);p->paint(d);BitBlt(dc,0,0,740,400,d,0,0,SRCCOPY);SelectObject(d,old);DeleteObject(b);DeleteDC(d);EndPaint(h,&ps);return 0;}
 if(m==WM_TIMER){InvalidateRect(h,nullptr,FALSE);return 0;}
 if(m==WM_LBUTTONDOWN||m==WM_LBUTTONDBLCLK){
 int j=-1;
 if(y<46&&x>=632)p->click(Bypass,1-p->f->v[Bypass]);
 else if(y<46&&x>=504)p->adv=!p->adv;
 else if(y>=53&&y<219&&x<270){
 if(y>171){for(int i=1;i<Bypass;i++)p->click(i,defaults[i]);}
 else if(y>=139||y<110){
 HMENU menu=CreatePopupMenu();int id=slot(p->f->v[0]);
 for(int u=0;u<20;u++){HMENU sub=CreatePopupMenu();for(int k=3*u;k<3*u+3;k++)AppendMenuA(sub,MF_STRING|(id==k?MF_CHECKED:0),k+1,bank[k].name);
 AppendMenuA(menu,MF_POPUP,(UINT_PTR)sub,modes[u].name);}
 POINT pt{x,y};ClientToScreen(h,&pt);int sel=TrackPopupMenu(menu,TPM_RETURNCMD,pt.x,pt.y,0,h,nullptr);DestroyMenu(menu);if(sel)p->click(0,(sel-1)/59.);
 }else p->click(0,((slot(p->f->v[0])+(x<125?59:1))%60)/59.);
 }else if(y>=237&&y<367&&x>=20&&x<720)j=1+(x-20)/142;
 else if(p->adv&&y>=65&&y<201&&x>270)j=Cross+(y-65)/34;
 if(j>=0){if(m==WM_LBUTTONDBLCLK)p->click(j,defaults[j]);else{p->drag=j;p->y0=y;p->start=p->f->v[j];SetCapture(h);if(p->f->host)p->f->host->beginEdit(j);}}
 return 0;}
 if(m==WM_MOUSEMOVE&&p->drag>=0){p->edit(p->drag,p->start+(p->y0-y)/145.);return 0;}
 if(m==WM_CAPTURECHANGED||m==WM_LBUTTONUP){p->end();if(GetCapture()==h)ReleaseCapture();return 0;}
 return DefWindowProcA(h,m,w,l);}
 tresult attached(void* parent,FIDString t)override{
 if(!parent||isPlatformTypeSupported(t)||win){FAILVST}
 HMODULE mod;GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,(LPCSTR)&proc,&mod);
 WNDCLASSA wc{};wc.hInstance=mod;wc.style=CS_DBLCLKS;wc.lpfnWndProc=proc;wc.lpszClassName="dvdShift020";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassA(&wc);
 win=CreateWindowExA(0,wc.lpszClassName,"",WS_CHILD|WS_VISIBLE,0,0,740,400,(HWND)parent,nullptr,mod,nullptr);if(!win){FAILVST}
 SetWindowLongPtr(win,GWLP_USERDATA,(LONG_PTR)this);SetTimer(win,1,80,nullptr);OK}
 tresult removed()override{end();if(win&&IsWindow(win)){KillTimer(win,1);DestroyWindow(win);}win=nullptr;OK}
 tresult onWheel(float)override{FAILVST}
 tresult onKeyDown(Steinberg::char16,int16,int16)override{FAILVST}
 tresult onKeyUp(Steinberg::char16,int16,int16)override{FAILVST}
 tresult getSize(ViewRect*r)override{*r=ViewRect(0,0,740,400);OK}
 tresult onSize(ViewRect*)override{OK}
 tresult onFocus(TBool)override{OK}
 tresult setFrame(IPlugFrame*)override{OK}
 tresult canResize()override{FAILVST}
 tresult checkSizeConstraint(ViewRect*)override{FAILVST}
};
IPlugView* FX::createView(FIDString s){return s&&!strcmp(s,"editor")?new Panel(this):nullptr;}

#endif
