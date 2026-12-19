#import <Cocoa/Cocoa.h>
#include "vst.cpp"
extern "C" __attribute__((visibility("default"))) IPluginFactory* GetPluginFactory(){return new Factory;}
extern "C" __attribute__((visibility("default"))) bool bundleEntry(CFBundleRef){return true;}
extern "C" __attribute__((visibility("default"))) bool bundleExit(){return true;}
struct Panel;
@interface DVDShiftView020 : NSView
@property(nonatomic, assign) Panel *panel;
@property(nonatomic, strong) NSTimer *refresh;
@end
struct Panel final:IPlugView{
 LIFE
 FX* f; DVDShiftView020* __strong win=nil;bool adv=false;int drag=-1,y0;double start;
 Panel(FX*x):f(x){f->addRef();}
 ~Panel(){removed();f->release();}
 tresult queryInterface(const TUID iid,void**o)override{if(IS(FUnknown)||IS(IPlugView)){*o=this;addRef();OK}*o=nullptr;return kNoInterface;}
 tresult isPlatformTypeSupported(FIDString t)override{return t&&!strcmp(t,kPlatformTypeNSView)?kResultOk:kResultFalse;}
 void edit(int j,double x){f->v[j]=unit(x);if(f->host)f->host->performEdit(j,unit(x));}
 void end(){int j=drag;drag=-1;if(j>=0&&f->host)f->host->endEdit(j);}
 void click(int j,double x){if(f->host)f->host->beginEdit(j);edit(j,x);if(f->host)f->host->endEdit(j);}
 tresult attached(void* parent,FIDString t)override{
 if(!parent||!t||isPlatformTypeSupported(t)||win)return kResultFalse;
 win=[[DVDShiftView020 alloc] initWithFrame:NSMakeRect(0,0,740,400)];
 win.panel=this;
 [(__bridge NSView*)parent addSubview:win];
 __weak DVDShiftView020* weakView=win;
 win.refresh=[NSTimer scheduledTimerWithTimeInterval:0.065 repeats:YES block:^(NSTimer*){[weakView setNeedsDisplay:YES];}];
 return kResultOk;}
 tresult removed()override{end();[win.refresh invalidate];win.panel=nullptr;[win removeFromSuperview];win=nil;return kResultOk;}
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
@implementation DVDShiftView020
-(BOOL)isFlipped{return YES;}
-(void)choose:(NSMenuItem*)item{
 Panel*p=self.panel;if(!p)return;
 p->click(0,item.tag/59.);}
-(void)mouseDown:(NSEvent*)e{
 Panel*p=self.panel;if(!p)return;
 NSPoint pt=[self convertPoint:e.locationInWindow fromView:nil];
 int x=pt.x,y=pt.y,j=-1;
 if(y<46&&x>=632)p->click(Bypass,1-p->f->v[Bypass]);
 else if(y<46&&x>=504)p->adv=!p->adv;
 else if(y>=53&&y<219&&x<270){
 if(y>171){for(int i=1;i<Bypass;i++)p->click(i,defaults[i]);}
 else if(y>=139||y<110){
 NSMenu *menu=[[NSMenu alloc] initWithTitle:@"dvd.shift"];
 for(int u=0;u<20;u++){
 NSString *name=[NSString stringWithUTF8String:modes[u].name];
 NSMenuItem *group=[menu addItemWithTitle:name action:NULL keyEquivalent:@""];
 NSMenu *sub=[[NSMenu alloc] initWithTitle:name]; group.submenu=sub;
 for(int k=3*u;k<3*u+3;k++){
 NSMenuItem *item=[sub addItemWithTitle:[NSString stringWithUTF8String:bank[k].name] action:@selector(choose:) keyEquivalent:@""];
 item.tag=k;item.target=self;if(k==slot(p->f->v[0]))item.state=NSControlStateValueOn;}}
 [menu popUpMenuPositioningItem:nil atLocation:pt inView:self];
 }else p->click(0,((slot(p->f->v[0])+(x<125?59:1))%60)/59.);
 }else if(y>=237&&y<367&&x>=20&&x<720)j=1+(x-20)/142;
 else if(p->adv&&y>=65&&y<201&&x>270)j=Cross+(y-65)/34;
 if(j>=0){if(e.clickCount>=2)p->click(j,defaults[j]);else{
 p->drag=j;p->y0=y;p->start=p->f->v[j];if(p->f->host)p->f->host->beginEdit(j);}}}
-(void)mouseDragged:(NSEvent*)e{
 Panel*p=self.panel;if(!p||p->drag<0)return;
 NSPoint pt=[self convertPoint:e.locationInWindow fromView:nil];
 p->edit(p->drag,p->start+(p->y0-pt.y)/145.);}
-(void)mouseUp:(NSEvent*)e{if(self.panel)self.panel->end();}
-(void)drawRect:(NSRect)dirty{
 if(!self.panel)return;
 FX*f=self.panel->f;bool adv=self.panel->adv;
 auto RGB=[](int r,int g,int b){return [NSColor colorWithSRGBRed:r/255. green:g/255. blue:b/255. alpha:1];};
 auto box=[](int x,int y,int w,int h,NSColor*c){[c setFill];NSRectFill(NSMakeRect(x,y,w,h));};
 auto txt=[](int x,int y,const char*s,int size,NSColor*c){
 [[NSString stringWithUTF8String:s] drawAtPoint:NSMakePoint(x,y) withAttributes:@{NSFontAttributeName:[NSFont monospacedSystemFontOfSize:size*.88 weight:NSFontWeightSemibold],NSForegroundColorAttributeName:c}];};
 auto ink=RGB(25,33,36),paper=RGB(231,231,219),hot=RGB(252,87,38),mint=RGB(178,242,196);
 box(0,0,740,400,paper);txt(20,10,"dvd.shift 02",30,ink);txt(193,21,"MULTI FX    /    20 + 60",14,ink);
 box(504,12,120,28,adv?hot:ink);txt(517,18,adv?"< SIMPLE":"ADVANCED >",16,paper);
 box(632,12,88,28,f->v[Bypass]>.5?hot:ink);txt(649,18,f->v[Bypass]>.5?"BYPASS":"ACTIVE",16,paper);
 box(20,53,700,166,ink);int id=slot(f->v[0]);char s[90];sprintf(s,"%02d   %s",id+1,bank[id].name);
 txt(40,68,s,20,mint);txt(40,94,modes[id/3].name,15,hot);txt(40,115,"< PREV     NEXT >",18,paper);txt(40,147,"BROWSE  /  60   +",16,paper);txt(40,179,"RESET MACROS",14,hot);
 if(!adv){
 for(int x=300;x<707;x+=8)for(int y=65;y<215;y+=8)box(x,y,1,1,RGB(82,91,84));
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
@end
