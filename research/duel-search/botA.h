// Family A: one-step order scoring with 18 weights.
#pragma once
#include "engine.h"
#define NG 19
enum{siteW,extBias,reachW,loopW,boostW,rechargeW,cutBias,cutLoad,cutStart,cutEnd,scoutW,guardThreat,guardRisk,guardStart,travelW,denyW,lateGrow,cutLoop,postW};
typedef struct{float g[NG];} Gen;
static const float GLO[NG]={0,-2,0,-3,0,0,-4,0,0,30,-6,0,0,0,.01f,-1,0,0,0},GHI[NG]={5,6,3,10,14,8,10,3,75,100,8,25,3,70,.14f,6,1,1,3};
// plan classes: 0 grow (never cuts, never posts guards) 1 raid (cuts from the start) 2 strike (holds cuts until late) 3 watch (guards, never cuts) 4 free
static inline void clampcls(Gen*x,int c){float*g=x->g;for(int i=0;i<NG;i++)g[i]=g[i]<GLO[i]?GLO[i]:g[i]>GHI[i]?GHI[i]:g[i];
  if(c==0){g[cutStart]=101;g[guardRisk]=0;g[guardThreat]=0;g[scoutW]=-9;g[postW]=0;}
  if(c==1){if(g[cutStart]>22)g[cutStart]*=.3f;if(g[cutLoad]<.6f)g[cutLoad]=.6f;if(g[cutBias]<0)g[cutBias]=0;g[guardRisk]=0;g[cutEnd]=100;}
  if(c==2){if(g[cutStart]<45)g[cutStart]=45+g[cutStart]/3;g[cutEnd]=100;if(g[cutLoad]<.6f)g[cutLoad]=.6f;if(g[cutBias]<0)g[cutBias]=0;}
  if(c==3){g[cutStart]=101;if(g[guardRisk]<.4f)g[guardRisk]=.4f;}
}
int playA(const Map*m,const Gen*a,const Gen*b,uint32_t seed,int reactA,int reactB,Game*out); // returns score difference for a (a plays West)
void decideA(Game*g,int p,int k,const Gen*x);
