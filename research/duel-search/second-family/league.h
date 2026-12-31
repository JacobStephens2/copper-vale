// Shared by trainb.c and testb.c: rule reading, league files, random plans.
#pragma once
#include "famB.h"
#include <stdio.h>
#define MAXL 44
typedef struct{int n;PlanB x[MAXL];char name[MAXL][20];double mix[MAXL];}League;
static uint64_t RS=1;
static inline void seedrs(uint64_t s){RS=s*0x9E3779B97F4A7C15ull+1;}
static inline uint32_t rs(void){RS^=RS<<13;RS^=RS>>7;RS^=RS<<17;return (RS*0x2545F4914F6CDD1Dull)>>32;}
static inline double ru(void){return rs()/4294967296.0;}
static inline int ri(int n){return (int)(ru()*n);}
static inline double rg(void){return sqrt(-2*log(ru()+1e-12))*cos(6.2831853*ru());}
static inline int pick(const double*w,int n){double u=ru();for(int i=0;i<n;i++)if((u-=w[i])<0)return i;int b=0;for(int i=0;i<n;i++)if(w[i]>w[b])b=i;return b;}
static inline double winof(const Map*m,const PlanB*a,const PlanB*b,int east){int s=east?-playB(m,b,a,rs(),0):playB(m,a,b,rs(),0);return s>0?1:s==0?.5:0;}
static int readrules(const char*f,Map*m){FILE*h=fopen(f,"r");if(!h){perror(f);return 0;}Rules r;memset(&r,0,sizeof r);int*z[13]={&r.work[EXT],&r.work[BST],&r.work[SCT],&r.work[CUT],&r.work[RST],&r.leg,&r.off,&r.up,&r.scan,&r.cap,&r.stall,&r.post,&r.steal};
  int ok=1;for(int i=0;i<13;i++)ok&=fscanf(h,"%d",z[i])==1;for(int i=0;i<15;i++){ok&=fscanf(h,"%d",&r.pay[i])==1;r.pay[28-i]=r.pay[i];}
  unsigned long long c=0;ok&=fscanf(h,"%llu",&c)==1;r.closed=c;fclose(h);if(!ok){fprintf(stderr,"bad rule line\n");return 0;}mapinit(m,&r);if(!mapok(m)){fprintf(stderr,"unreachable site\n");return 0;}return 1;}
static inline void load(const char*f,League*L){FILE*h=fopen(f,"rb");if(!h||fread(L,sizeof*L,1,h)!=1){fprintf(stderr,"cannot read %s\n",f);exit(1);}fclose(h);}
//                       span pot deny loop boost charge cut lmin avoid hidden guard threat react noise eps race post
static const float LO[NW]={ 2, 0, -.5,  0, .4,  0,  0,  1,  0,   0,  0,  0,  0,  .05, .03,  60, 0},HI[NW]={80,1.5,2,2,2.5,15,4,14,1,1.5,1.5,4,3,.6,.3,1000,2.5},DEF[NW]={15,.5,.3,.2,1,2,1,3,.7,.5,.05,1,.7,.08,.04,250,1};
static void obey(PlanB*x){ // keep a plan inside its entrant's constraint
  for(int i=0;i<NW;i++){if(x->w[i]<LO[i])x->w[i]=LO[i];if(x->w[i]>HI[i])x->w[i]=HI[i];}
  if(x->cut0<0)x->cut0=0;if(x->cut0>900)x->cut0=900;if(x->cut1<x->cut0+60)x->cut1=x->cut0+60;if(x->cut1>1000)x->cut1=1000;
  if(x->style==EARLYCUT){x->cut0=0;if(x->cut1<300)x->cut1=300;} if(x->style==LATECUT){if(x->cut0<450)x->cut0=450;if(x->cut1<x->cut0+200)x->cut1=x->cut0+200;if(x->cut1>1000)x->cut1=1000;}
  if(x->style==GUARDER){if(x->post[0].site<0)x->post[0].site=11;if(x->post[0].from>650)x->post[0].from=650;if(x->post[0].to<x->post[0].from+150)x->post[0].to=x->post[0].from+150;if(x->w[W_GUARD]<.15f)x->w[W_GUARD]=.15f;if(x->w[W_REACT]<.5f)x->w[W_REACT]=.5f;}}
static int rsite(void){int s;do s=ri(NS);while(s==14);return s;}
static void rpost(PlanB*x,int z){x->post[z].site=rsite();x->post[z].crew=ri(2);x->post[z].from=ri(900);x->post[z].to=x->post[z].from+60+ri(300);}
static void raid(PlanB*x){ // scout the rival's half early and cut soon after
  do x->scout[0].site=rsite();while(XY[x->scout[0].site][0]+XY[x->scout[0].site][1]<680);x->scout[0].at=ri(3)?ri(120):ri(600);x->cut0=ri(2)?0:x->scout[0].at;x->w[W_LMIN]=1+3*ru();x->w[W_CUT]=.7+1.5*ru();}
static inline void randplan(PlanB*x,const Map*m,int style){memset(x,0,sizeof*x);x->style=style;for(int i=0;i<NW;i++)x->w[i]=DEF[i]*exp(.5*rg());for(int i=0;i<NS;i++)x->sv[i]=.4*rg();
  x->cut0=ri(700);x->cut1=1000;for(int z=0;z<2;z++)x->post[z].site=x->scout[z].site=x->tell[z].site=-1;if(ri(3)==0)raid(x);obey(x);}
