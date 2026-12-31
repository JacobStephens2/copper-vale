// reads a trace of dispatches from the real game and prints the state every second
#include "engine.h"
#include <stdio.h>
int main(){Map m;Rules r=classic();int n,seed,st;char w[8];
 while(scanf("%7s",w)==1){if(w[0]=='R'){r=classic();int c;for(int i=0;i<6;i++)scanf("%d",&r.work[i]);scanf("%d%d%d%d%d%d%d%d",&r.leg,&r.off,&r.up,&r.scan,&r.cap,&r.stall,&r.post,&r.steal);for(int i=0;i<NS;i++)scanf("%d",&r.pay[i]);scanf("%d",&c);r.closed=0;while(c--){int e;scanf("%d",&e);r.closed|=1ull<<e;}continue;}
 scanf("%d %d",&seed,&n);mapinit(&m,&r);int(*T)[5]=malloc(sizeof(int[5])*(n+1));for(int i=0;i<n;i++)for(int k=0;k<5;k++)scanf("%d",&T[i][k]);Game g;begin(&g,&m,seed);int q=0;
  while(1){while(q<n&&T[q][0]==g.t){Order o={T[q][3],T[q][4]};Order L[160];int p=T[q][1],nl=legal(&g,p,L),ok=0;for(int i=0;i<nl;i++)ok|=L[i].k==o.k&&L[i].i==o.i;if(!ok||!dispatch(&g,p,T[q][2],o)){printf("ILLEGAL t%d\n",g.t);}q++;}
   if(g.t%7==0&&g.t<LIMIT){Order L[160];printf("%d %d %d %d %u %u %u %u %d %d\n",g.t,g.score[0],g.score[1],g.cuts[0]*10+g.cuts[1],g.lit[0]|0u,g.lit[1]|0u,seen(&g,0),seen(&g,1),legal(&g,0,L),legal(&g,1,L));int f,rm=0;Order k;for(int p=0;p<2;p++)for(int c=0;c<2;c++){f=-1;int v=visible(&g,p,seen(&g,p),c,&f,&k,&rm);printf("%d%d ",v,v&&k.k>=0?1:0);}for(int e=0;e<NL;e+=5)if(!(r.closed>>e&1)){int gg=guard(&g,1,e);printf("%d.%d ",gg?1:0,g.owner[m.la[e]]==1&&g.owner[m.lb[e]]==1?branchload(&g,seen(&g,0),e,1):-1);}printf("\n");}
   if(g.t>=LIMIT)break;tick(&g);}
  printf("END\n");free(T);}}
