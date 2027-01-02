// ./testb rules.txt : speed, legality check, and strength of a default PlanB against two reference players.
// ./testb rules.txt a.bin [b.bin] : strength of a trained league's mixture, and of league a against league b.
#include "famB.h"
#include "league.h"
#include <stdio.h>
#include <time.h>
static void greedy(Game*g,int p,int k,const void*x){ // plain grow-and-boost: best income earned per tick of work, never cuts
  Order o[128];int n=legal(g,p,o),b=-1;double bs=0;Crew c=g->c[p][k];
  for(int i=0;i<n;i++){if(o[i].k!=EXT&&o[i].k!=BST)continue;Crew t=c;int d=plan(g->m,c.at,o[i],&t);if(g->t+d>LIMIT)continue;
    double v;if(o[i].k==BST)v=g->m->r.up;else{v=g->m->r.pay[(int)o[i].i]+.25;if(g->m->r.pay[(int)o[i].i])v+=.5*g->m->r.up;}
    v*=(LIMIT-g->t-d)/(double)(d+15)*(1+.1*(rnd(g)-.5));if(v>bs){bs=v;b=i;}}
  if(b>=0)dispatch(g,p,k,o[b]);}
static void randomp(Game*g,int p,int k,const void*x){Order o[128];int n=legal(g,p,o);for(int z=0;z<10;z++){Order q=o[(int)(rnd(g)*n)];if(q.k==WCH&&q.i==g->c[p][k].at)return;if(dispatch(g,p,k,q))return;}}
static void checked(Game*g,int p,int k,const void*x){Order o[128];int n=legal(g,p,o);Game h=*g;decideB(&h,p,k,x);*g=h;Crew*c=&h.c[p][k];if(!c->busy)return;for(int i=0;i<n;i++)if(o[i].k==c->k&&o[i].i==c->i)return;printf("ILLEGAL %d %d t=%d\n",c->k,c->i,g->t);exit(1);}
static double vs(const Map*m,const League*L,Decide d,int N,double*mar){double w=0;*mar=0;for(int i=0;i<N;i++){const PlanB*x=&L->x[pick(L->mix,L->n)];int s=i&1?-playmix(m,d,0,checked,x,rs(),0):playmix(m,checked,x,d,0,rs(),0);w+=s>0?1:s==0?.5:0;*mar+=s;}*mar/=N;return w/N;}
int main(int c,char**v){Map m;if(!readrules(v[1],&m))return 1;seedrs(5);static League A,Z;
  if(c>2)load(v[2],&A);else{A.n=8;for(int i=0;i<8;i++){randplan(&A.x[i],&m,FREE);A.mix[i]=1/8.;}}
  double mr,w=vs(&m,&A,greedy,2000,&mr);printf("vs greedy  %.1f%%  margin %+.0f\n",100*w,mr);
  if(c>2)for(int i=0;i<A.n;i++){League*S=calloc(1,sizeof*S);S->n=1;S->x[0]=A.x[i];S->mix[0]=1;double q=vs(&m,S,greedy,400,&mr);printf("%s%s %.0f",i?", ":"  by member: ",A.name[i],100*q);free(S);}if(c>2)puts("");
  w=vs(&m,&A,randomp,1000,&mr);printf("vs random  %.1f%%  margin %+.0f\n",100*w,mr);
  clock_t t=clock();Game g;double sc=0;for(int i=0;i<8000;i++){playB(&m,&A.x[pick(A.mix,A.n)],&A.x[pick(A.mix,A.n)],rs(),&g);sc+=g.score[0]+g.score[1];}
  printf("speed %.0f matches/s, mean score %.0f\n",8000./((double)(clock()-t)/CLOCKS_PER_SEC),sc/16000);
  if(c>3){load(v[3],&Z);double q=0,wa=0,wz=0;for(int i=0;i<6000;i++){int s=playB(&m,&A.x[pick(A.mix,A.n)],&Z.x[pick(Z.mix,Z.n)],rs(),0);if(i&1)s=-playB(&m,&Z.x[pick(Z.mix,Z.n)],&A.x[pick(A.mix,A.n)],rs(),0);q+=s>0?1:s==0?.5:0;}
    printf("mixture a vs mixture b %.1f%% (se 0.6)\n",q/60);
    for(int i=0;i<A.n;i++){double u=0;for(int j=0;j<600;j++)u+=winof(&m,&A.x[i],&Z.x[pick(Z.mix,Z.n)],j&1);if(u/600>wa)wa=u/600;}
    for(int i=0;i<Z.n;i++){double u=0;for(int j=0;j<600;j++)u+=winof(&m,&Z.x[i],&A.x[pick(A.mix,A.n)],j&1);if(u/600>wz)wz=u/600;}
    printf("best member of a against mixture b %.1f%%; best member of b against mixture a %.1f%% (se 2, best of %d)\n",100*wa,100*wz,A.n);}
}
