#include "shift.h"
#include <cassert>
#include <cstdio>
int main(){
 Engine e;e.init(48000);
 double p[N];float l,r;
 for(int k=0;k<60;k++)for(int j=0;j<16;j++){
 std::copy(defaults,defaults+N,p);p[0]=k/59.;p[5]=1;p[6]=(j%4)/3.;
 for(int i=1;i<=4;i++)p[i]=(j>>(i-1))&1;
 for(int n=0;n<8192;n++){
 e.tick(p,.55*sin(.072*n),.43*cos(.23*n),l,r);assert(std::isfinite(l)&&std::isfinite(r));}}
 for(int key:{48,60}){
 e.init(48000);std::copy(defaults,defaults+N,p);p[0]=36/59.;p[5]=1;e.note=key;
 int pos=0;double peak=0;
 for(int n=0;n<1000;n++){e.tick(p,n==0?.5:0,0,l,r);if(n>110&&fabs(l)>peak){pos=n;peak=fabs(l);}}
 printf("note %d peak at %d samples\n",key,pos);assert(abs(pos-(key==48?367:183))<=2);
 }
}
