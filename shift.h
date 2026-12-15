#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
struct Mode{const char* name;const char* knobs[4];};
struct Patch{const char* name;double val[4];};
constexpr Mode modes[]={
{"MicroPitch",{"Detune","Offset","Drift","Width"}},
{"Double",{"Left","Right","Drift","Rate"}},
{"Ensemble",{"Voices","Depth","Rate","Spread"}},
{"Phaser",{"Center","Depth","Rate","Return"}},
{"Flanger",{"Delay","Depth","Rate","Return"}},
{"Vibrato",{"Speed","Depth","Flutter","Wear"}},
{"Pan",{"Rate","Depth","Shape","Offset"}},
{"Tremolo",{"Rate","Depth","Shape","React"}},
{"Split Trem",{"Rate","Depth","Split","Stereo"}},
{"Harmony",{"Voice A","Voice B","Delay","Return"}},
{"Pitch Echo",{"Interval","Time","Cross","Return"}},
{"Reverse",{"Window","Pitch","Scatter","Return"}},
{"Resonator",{"Tune","Structure","Damping","Decay"}},
{"Six Combs",{"Size","Spread","Sweep","Decay"}},
{"Rotor",{"Speed","Doppler","Level","Balance"}},
{"Reflections",{"Size","Scatter","Tone","Spread"}},
{"Diffusion",{"Size","Density","Damping","Decay"}},
{"Ring Mod",{"Carrier","Stereo","Depth","Return"}},
{"Clock",{"Clock","Bits","Jitter","Filter"}},
{"Pitch Room",{"Detune","Size","Return","React"}}
};
constexpr Patch bank[]={
{"Twin Glass",{0.32,0.12,0.05,0.95}},
{"Air Pair",{0.13,0.04,0,0.76}},
{"Unsteady",{0.77,0.3,0.55,1}},
{"Double Take",{0.23,0.41,0,0.28}},
{"Slap Back",{0.66,0.84,0.07,0.22}},
{"Loose Reel",{0.35,0.52,0.75,0.37}},
{"Silk 96",{0.65,0.33,0.29,0.85}},
{"String Pool",{0.98,0.57,0.42,1}},
{"Sea Legs",{0.29,0.89,0.21,0.55}},
{"Slow Phase",{0.38,0.55,0.16,0.24}},
{"Liquid Stone",{0.53,0.89,0.39,0.68}},
{"Needle",{0.74,0.35,0.65,0.83}},
{"Tin Foil",{0.24,0.78,0.24,0.68}},
{"Jet Stream",{0.48,0.93,0.47,0.84}},
{"Wire",{0.08,0.28,0.12,0.9}},
{"Tape Garden",{0.21,0.42,0.32,0.16}},
{"Bent Motor",{0.57,0.67,0.87,0.46}},
{"Heat Haze",{0.35,0.16,0.12,0.06}},
{"Pendulum",{0.33,0.92,0.04,0.5}},
{"Hard Cut",{0.6,0.99,0.97,0.5}},
{"Left Bank",{0.15,0.68,0.45,0.26}},
{"Breathing",{0.24,0.87,0.16,0}},
{"Pulse Gate",{0.76,1,0.95,0}},
{"Dynamic AM",{0.56,0.98,0.34,0.85}},
{"Brown Velvet",{0.43,0.9,0.44,0.14}},
{"Band Flip",{0.6,1,0.6,0.95}},
{"Slow Fade",{0.18,0.8,0.28,0.6}},
{"Fifth Sky",{0.79,0.5,0,0}},
{"Minor Ghost",{0.63,0.79,0.09,0.07}},
{"Sub Shadow",{0,0.5,0.02,0}},
{"Pacific Stair",{0.79,0.44,0.28,0.61}},
{"Falling Keys",{0.29,0.68,0.73,0.66}},
{"Archive Bloom",{1,0.5,0.7,0.82}},
{"Crystal Rain",{0.4,1,0.45,0.6}},
{"Back Room",{0.71,0.5,0.16,0.28}},
{"Night Train",{0.56,0.29,0.73,0.68}},
{"Steel String",{0.5,0,0.24,0.95}},
{"Glass Bottle",{0.81,0.53,0.14,0.88}},
{"Copper Pipe",{0.28,0.78,0.64,0.92}},
{"Aluminium",{0.09,0.64,0.07,0.87}},
{"Robot Choir",{0.33,0.75,0.6,0.83}},
{"Deep Hull",{0.82,0.96,0.26,0.72}},
{"Rotary Air",{0.46,0.64,0.82,0.57}},
{"Fast Cabinet",{0.82,0.43,0.96,0.41}},
{"Slow Boat",{0.2,0.85,0.48,0.66}},
{"Tiny Chamber",{0.15,0.4,0.76,0.83}},
{"Empty Office",{0.43,0.75,0.55,0.6}},
{"Back Wall",{0.92,0.89,0.36,0.97}},
{"Soft Tiles",{0.37,0.74,0.29,0.55}},
{"Long Tunnel",{0.92,0.96,0.44,0.88}},
{"Muted Room",{0.54,0.48,0.85,0.78}},
{"Sidebands",{0.55,0.02,0.96,0}},
{"Broken Bell",{0.73,0.23,1,0.42}},
{"Beat Radio",{0.18,0.45,0.77,0.19}},
{"Old Memory",{0.43,0.57,0.11,0.64}},
{"Data Leak",{0.22,0.35,0.77,0.9}},
{"Dust",{0.69,0.44,0.33,0.43}},
{"Velvet Room",{0.3,0.37,0.86,1}},
{"Wide Halo",{0.5,0.62,0.7,0.46}},
{"Ghost Routine",{0.88,0.9,0.78,0.08}}
};
enum {Program,Shift,Time,Motion,Return,Mix,Cross,Tone,Spread,React,Bypass,N};
constexpr double defaults[N]={0,.5,.5,.5,.5,.52,0,.5,1,.5,0};
constexpr const char* labels[]={"Program","Macro A","Macro B","Macro C","Macro D","Mix","Route","Tone","Width","Env > B","Bypass"};
inline double unit(double x){return std::clamp(x,0.,1.);}
inline int slot(double x){return int(unit(x)*59+.5);}
inline double value(int id,int k,double x){double v=bank[id].val[k-1];return x<.5?2*x*v:v+(2*x-1)*(1-v);}
struct State{
 int pos=0,age=0;
 double ph[2]{},lfo=0,env=0,mem[2]{},low[2]{},tone[2]{},ap[2][10]{},hold[2]{},damp[6]{},gain=0;
 unsigned seed=74219;
};
struct Engine:State{
 static constexpr double tau=6.283185307179586;
 std::vector<float> buf[8];int mask[8]{},last=-1;double sr=48000,u[N]{},note=48;
 void init(double fs){*this=Engine();sr=fs;for(int j=0;j<8;j++){int n=1;while(n<fs*(j<2?1.6:.16))n*=2;mask[j]=n-1;buf[j].resize(n);}}
 double tap(int i,double delay){
 double d=std::clamp(delay*sr*.001,1.,double(mask[i]-2));int k=int(d);
 if(age<=k)return 0;
 int j=pos-k;double x=d-k;
 return buf[i][j&mask[i]]*(1-x)+buf[i][(j-1)&mask[i]]*x;
 }
 void write(int i,double x){buf[i][pos&mask[i]]=float(x);}
 double osc(double x){return sin(tau*x);}
 double frac(double x){return x-floor(x);}
 double pitch(int i,double st,double dt,double win=36,bool reverse=false){
 double r=exp2(st/12);if(!reverse&&fabs(st)<.00001)return tap(i,dt);
 auto& h=ph[i];h=frac(h+(reverse?1+r:1-r)*1000/(sr*win));
 double w=.5-.5*cos(tau*h);
 return w*tap(i,dt+h*win)+(1-w)*tap(i,dt+frac(h+.5)*win);
 }
 void tick(double*p,float L,float R,float&outL,float&outR){
 int id=slot(p[0]),m=id/3;
 if(id!=last){static_cast<State&>(*this)=State{};last=id;std::copy(p,p+N,u);}
 for(int j=1;j<N;j++)u[j]+=(p[j]-u[j])*130/sr;
 double x[]={L,R},y[2]{},amp=std::max(fabs(L),fabs(R));
 env+=(amp-env)*(amp>env?400:12)/sr;double e=unit(env*5);
 double a=value(id,1,u[1]),b=unit(value(id,2,u[2])+(2*u[React]-1)*e),c=value(id,3,u[3]),d=value(id,4,u[4]);
 int path=int(u[Cross]*3+.5);
 if(path==1)x[0]=x[1]=(L+R)*.5;
 if(path==2){x[0]=(L+R)*.5;x[1]=(L-R)*.5;}
 double rate=.08*exp2(7*((m>=2&&m<=4)?c:a));
 if(m==0||m==10||m==11||m==13||m==19)rate=.21;
 if(m==1)rate=.08*exp2(6*d);
 if(m==7)rate*=1+3*d*e;
 lfo=frac(lfo+rate/sr);
 seed=1664525u*seed+1013904223u;double noise=seed/2147483648.-1;
 for(int i=0;i<2;i++){
 double input=x[i],side=i?1:-1,t=lfo+i*.29,w=osc(t),z=0,fb=0,cr=0;
 switch(m){
 case 0:z=pitch(i,side*.19*a,2+24*b+1.6*c*w,22);break;
 case 1:z=tap(i,5+125*(i?b:a)+4*c*w);break;
 case 2:{int n=2+int(4*a+.5);for(int j=0;j<n;j++)z+=tap(i,13+j*2+8*b*osc(lfo+double(j)/n+i*.31*d+.09*osc(lfo*2+j)))/n;break;}
 case 3:{double hz=std::min(.39*sr,75*exp2(5*a+3*b*w)),k=tan(.5*tau*hz/sr),g=(k-1)/(k+1);
 z=input+.83*d*tanh(mem[i]);for(auto&stage:ap[i]){double h=g*z+stage;stage=z-g*h;z=h;}break;}
 case 4:z=tap(i,.13+6*a*(1+.96*b*w));fb=.92*d;break;
 case 5:z=tap(i,9+6*b*w+1.1*c*osc(5*t)+.18*d*noise);break;
 case 6:case 7:case 8:{
 double v=osc(lfo+(m==8?i*d*.5:0));
 if(m!=8)v=tanh((1+10*c*c)*v)/tanh(1+10*c*c);
 if(m==6)z=input*sqrt(unit(.5+side*(.5*b*v+d-.5))*2);
 if(m==7)z=input*(1-b*.5*(1+v));
 if(m==8){low[i]+=(input-low[i])*(1-exp(-tau*120*exp2(5*c)/sr));z=input+b*v*(2*low[i]-input);}
 break;}
 case 9:z=pitch(i,round(24*(i?b:a)-12),1+130*c*(1+i*.36));fb=.86*d;break;
 case 10:z=pitch(i,round(24*a-12)*(i?-1:1),25+550*b*(1+i*.5));fb=.91*d;cr=c;break;
 case 11:z=pitch(i,round(24*b-12),5+70*c*(1+w),45+420*a,true);fb=.9*d;cr=.65;break;
 case 12:case 13:{
 for(int j=0;j<3;j++){int k=2+3*i+j;
 double ms=m==12?1000/(440*exp2((note-69+48*(a-.5)+j*b*12+i*b*.18)/12)):(1+22*a)*(1+b*k*.31+.31*c*osc(lfo+k*.23));
 double h=tap(k,ms);damp[k]+=(h-damp[k])*(m==12?1-.94*c:.85);
 write(k,tanh(input+.985*d*damp[k]));z+=h/3;}break;}
 case 14:low[i]+=(input-low[i])*(1-exp(-tau*730/sr));z=2*((1-d)*low[i]*(1+.4*c*side*osc(lfo))+d*(tap(i,4+3*b*side*osc(lfo))-tap(i,4.7+3*b*side*osc(lfo)))*(.65+.35*c*w));break;
 case 15:for(int j=1;j<=7;j++)z+=tap(i,2+(4+27*a)*(j+b*.4*osc(.73*j)+side*d*.24*osc(.38*j)))/7;low[i]+=(z-low[i])*(.05+.95*c);z=low[i];break;
 case 16:z=input+.88*d*tanh(mem[1-i]);for(int j=0;j<3;j++){int k=2+3*i+j;double h=tap(k,(.14+a)*(9+j*14+i*2.7)),g=.21+.57*b;double v=h-g*z;write(k,z+g*v);z=v;}
 low[i]+=(z-low[i])*(1-.94*c);z=low[i];fb=.88*d;break;
 case 17:ph[i]=frac(ph[i]+(3*exp2(9*a)+i*47*b)/sr);z=(input+.7*d*tanh(mem[i]))*((1-c)+c*osc(ph[i]));break;
 case 18:ph[i]+=std::min(1.,(500*exp2(6*a)/sr)*(1+noise*.95*c));if(ph[i]>=1){ph[i]-=1;double levels=exp2(3+12*b);hold[i]=round(input*levels)/levels;}low[i]+=(hold[i]-low[i])*(.04+.96*d);z=low[i];break;
 case 19:z=pitch(i,.35*a*side,6+b*(44+i*21)+.65*w);fb=.92*c*(1-d+d*e);cr=.8;break;
 }
 if(m==0||m==1||m==2||m==4||m==5||m==9||m==10||m==11||m==14||m==15||m==19){
 write(i,input+fb*tanh((1-cr)*mem[i]+cr*mem[1-i]));}
 y[i]=z;
 }
 for(int i=0;i<2;i++){mem[i]=y[i];}
 if(m==0){double mid=(y[0]+y[1])*.5;for(auto&v:y)v=mid+d*(v-mid);}
 if(path==2){double mid=y[0];y[0]+=y[1];y[1]=mid-y[1];}
 if(path==3)std::swap(y[0],y[1]);
 gain=std::min(1.,gain+220/sr);
 for(int i=0;i<2;i++){
 tone[i]+=(y[i]-tone[i])*(1-exp(-tau*1650/sr));
 double z=y[i]+(2*u[Tone]-1)*(y[i]-tone[i]);
 double mix=u[Mix]*(1-u[Bypass])*gain;
 (i?outR:outL)=float((i?R:L)*(1-mix)+mix*(z+.5*(1-u[Spread])*(y[1-i]-y[i])));
 }
 pos=(pos+1)&mask[0];age=std::min(age+1,mask[0]);
 }
};

