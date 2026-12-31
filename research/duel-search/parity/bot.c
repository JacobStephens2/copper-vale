#include "../engine.c"
#include "../botA.c"
#include <stdio.h>
static int same2(const Game*g,int a,int b,int c,int d){return g->score[0]==a&&g->score[1]==b&&g->cuts[0]==c&&g->cuts[1]==d;}
int main(){int badend=0,games=0;NOISE=3;Rules r=classic();Map m;Gen x;int n,bad=0,dec=0,kinds[7]={0};char w[4];while(scanf("%3s",w)==1){int c;for(int i=0;i<6;i++)scanf("%d",&r.work[i]);scanf("%d%d%d%d%d%d%d%d",&r.leg,&r.off,&r.up,&r.scan,&r.cap,&r.stall,&r.post,&r.steal);for(int i=0;i<NS;i++)scanf("%d",&r.pay[i]);scanf("%d",&c);r.closed=0;while(c--){int e;scanf("%d",&e);r.closed|=1ull<<e;}for(int i=0;i<NG;i++)scanf("%f",&x.g[i]);mapinit(&m,&r);scanf("%d",&n);Game g;begin(&g,&m,1);int ok=1;
 for(int q=0;q<n;q++){int t,p,k,ok2,oi;long long s;scanf("%d%d%d%lld%d%d",&t,&p,&k,&s,&ok2,&oi);while(g.t<t)tick(&g);if(!ok)continue;Order o={ok2,oi};if(p==0){dispatch(&g,0,k,o);continue;}g.rng=(uint32_t)s;Crew*C=&g.c[1][k];decideA(&g,1,k,&x);int gk=C->busy?C->k:-1,gi=C->busy?C->i:-1;dec++;kinds[gk+1]++;if(gk!=ok2||gi!=oi){bad++;ok=0;if(bad<6)printf("t%d crew%d JS %d %d C %d %d\n",t,k,ok2,oi,gk,gi);}}
 int e[4];for(int i=0;i<4;i++)scanf("%d",e+i);while(g.t<LIMIT)tick(&g);games++;if(ok&&!same2(&g,e[0],e[1],e[2],e[3])){badend++;if(badend<6)printf("end JS %d %d %d %d C %d %d %d %d\n",e[0],e[1],e[2],e[3],g.score[0],g.score[1],g.cuts[0],g.cuts[1]);}}
 printf("games %d wrong endings %d; ",games,badend);
 printf("decisions %d bad games %d; wait %d build %d boost %d scout %d cut %d guard %d\n",dec,bad,kinds[0],kinds[1],kinds[2],kinds[3],kinds[4],kinds[5]);}
