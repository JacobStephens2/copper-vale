#include "engine.h"
const int XY[NS][2]={{140,65},{270,60},{410,70},{550,60},{680,65},{78,162},{207,161},{337,176},{483,161},{613,176},{742,162},{54,270},{160,270},{275,270},{410,270},{545,270},{660,270},{766,270},{78,378},{207,364},{337,379},{483,364},{613,379},{742,378},{140,475},{270,480},{410,470},{550,480},{680,475}};
const int BASEPAY[NS]={1,2,4,2,1,1,0,2,0,0,1,0,0,0,0,0,0,0,1,0,0,2,0,1,1,2,4,2,1};
static const int HOME[2]={11,17};
#define FOR(b,M) for(uint32_t _m##b=(M),b;_m##b&&(b=__builtin_ctz(_m##b),1);_m##b&=_m##b-1)
#define B(i) (1u<<(i))
Rules classic(void){Rules r={{52,44,20,44,0,50},18,140,2,220,1,0,0,0,{0},0};memcpy(r.pay,BASEPAY,sizeof BASEPAY);return r;}
void mapinit(Map*m,const Rules*r){memset(m,0,sizeof*m);m->r=*r;memset(m->eid,-1,sizeof m->eid);int n=0;
  for(int a=0;a<NS;a++)for(int b=a+1;b<NS;b++){if(a==14||b==14)continue;double x=XY[a][0]-XY[b][0],y=XY[a][1]-XY[b][1];if(sqrt(x*x+y*y)<158){int e=n++;m->la[e]=a;m->lb[e]=b;if(r->closed>>e&1)continue;m->eid[a][b]=m->eid[b][a]=e;m->adj[a]|=B(b);m->adj[b]|=B(a);m->nb[a][m->deg[a]]=b;m->ne[a][m->deg[a]++]=e;m->nb[b][m->deg[b]]=a;m->ne[b][m->deg[b]++]=e;}}
  memset(m->dist,-1,sizeof m->dist);
  for(int s=0;s<NS;s++){int q[NS],h=0,t=0,par[NS];q[t++]=s;m->dist[s][s]=0;par[s]=-1;while(h<t){int i=q[h++];for(int k=0;k<m->deg[i];k++){int j=m->nb[i][k];if(m->dist[s][j]<0){m->dist[s][j]=m->dist[s][i]+1;par[j]=i;q[t++]=j;}}}
    for(int j=0;j<NS;j++)m->next[s][j]=par[j]*(m->dist[s][j]>0)+(m->dist[s][j]>0?0:-1);} // next = predecessor of j on the route from s
}
int mapok(const Map*m){for(int i=0;i<NS;i++)if(i!=14&&m->dist[11][i]<0)return 0;return 1;}
double rnd(Game*g){uint32_t a=g->rng+=0x6d2b79f5u;uint32_t t=(a^a>>15)*(1|a);t^=t+(t^t>>7)*(61|t);return (t^t>>14)/4294967296.0;}
static uint32_t flood(const Game*g,int p,int xa,int xb){uint32_t own=g->own[p],l=B(HOME[p]),f=l;while(f){int i=__builtin_ctz(f);f&=f-1;uint32_t n=g->live[i]&own&~l;if(i==xa)n&=~B(xb);else if(i==xb)n&=~B(xa);l|=n;f|=n;}return l;}
static int income(const Game*g,uint32_t l){int r=0;FOR(i,l)r+=g->m->r.pay[i]+g->up[i];return r;}
// a crew on guard at a lit, paying site adds to its pay
static int staffed(const Game*g,int p){if(!g->m->r.post)return 0;uint32_t s=0;for(int k=0;k<2;k++){const Crew*c=&g->c[p][k];if(!c->busy&&(g->lit[p]>>c->at&1)&&g->m->r.pay[c->at])s|=B(c->at);}return __builtin_popcount(s)*g->m->r.post;}
void power(Game*g){for(int p=0;p<2;p++){g->lit[p]=flood(g,p,-1,-1);g->rate[p]=income(g,g->lit[p]);}}
void begin(Game*g,const Map*m,uint32_t seed){memset(g,0,sizeof*g);g->m=m;g->rng=seed;memset(g->owner,-1,NS);static const int S[2][5]={{11,12,13,7,20},{17,16,15,21,8}};
  for(int p=0;p<2;p++)for(int k=0;k<5;k++){g->owner[S[p][k]]=p;g->own[p]|=B(S[p][k]);}
  memcpy(g->live,m->adj,sizeof m->adj);g->cuts[0]=g->cuts[1]=1;g->c[0][0].at=7;g->c[0][1].at=12;g->c[1][0].at=21;g->c[1][1].at=16;g->firstcut[0]=g->firstcut[1]=LIMIT;power(g);}
uint32_t seen(const Game*g,int p){uint32_t s=g->lit[p]|g->own[p];FOR(i,g->lit[p])s|=g->m->adj[i];for(int k=0;k<g->ns[p];k++){int i=g->scan[p][k].i;s|=B(i)|g->m->adj[i];}return s;}
static int same(const Crew*c,Order o){return c->busy&&c->k==o.k&&c->i==o.i;}
static int dupe(const Game*g,int p,Order o){return same(&g->c[p][0],o)||same(&g->c[p][1],o);}
int legal(const Game*g,int p,Order*out){const Map*m=g->m;int n=0;uint32_t sn=seen(g,p),av=0,tg=0;
#define ADD(K,I) do{Order o={K,I};if(!dupe(g,p,o))out[n++]=o;}while(0)
  FOR(i,g->lit[p]){if(m->r.pay[i]&&!g->up[i])ADD(BST,i);av|=m->adj[i];}
  tg=av&g->own[1-p];uint32_t fr=0;FOR(j,av)if(g->owner[j]==-1)fr|=B(j);FOR(j,fr)ADD(EXT,j);
  if(g->cuts[p]&&tg){uint32_t rl=g->lit[1-p]&sn;FOR(a,rl)FOR(b,g->live[a]&rl)if(a<b&&(tg&(B(a)|B(b))))ADD(CUT,m->eid[a][b]);}
  for(int i=0;i<NS;i++){if(i!=14&&(!(sn>>i&1)||g->owner[i]==1-p))ADD(SCT,i);if(g->owner[i]==p)ADD(WCH,i);}
  return n;}
int plan(const Map*m,int at,Order o,Crew*c){int d=o.i;if(o.k==CUT){int a=m->la[o.i],b=m->lb[o.i];d=m->dist[at][b]<m->dist[at][a]?b:a;}int n=m->dist[at][d];c->len=n+1;c->dest=d;for(int j=d,k=n;k>=0;k--){c->path[k]=j;j=k?m->next[at][j]:j;}c->k=o.k;c->i=o.i;c->travel=n*m->r.leg;c->total=c->travel+m->r.work[(int)o.k];c->spent=0;return c->total;}
int dispatch(Game*g,int p,int k,Order o){Crew*c=&g->c[p][k];if(c->busy)return 0;Crew t=*c;if(!plan(g->m,c->at,o,&t)||g->t+t.total>LIMIT)return 0;t.busy=1;*c=t;if(o.k==CUT){g->cuts[p]--;if(g->firstcut[p]==LIMIT)g->firstcut[p]=g->t;}g->n[p][(int)o.k]++;return 1;}
int guard(const Game*g,int p,int e){int a=g->m->la[e],b=g->m->lb[e];for(int s=0;s<2;s++){int i=s?b:a;if(g->owner[i]!=p)continue;for(int k=0;k<2;k++)if(!g->c[p][k].busy&&g->c[p][k].at==i)return k+1;}return 0;}
int visible(const Game*g,int p,uint32_t sn,int k,int*from,Order*known,int*remain){const Crew*c=&g->c[1-p][k];known->k=-1;int f=c->at,t=c->at;if(c->busy){int n=c->spent/g->m->r.leg;if(n>c->len-1)n=c->len-1;f=c->path[n];t=n+1<c->len?c->path[n+1]:f;}
  *from=f;if(!(sn>>f&1)||!(sn>>t&1))return 0;if(!c->busy)return 1;int kn=c->spent>=c->travel;for(int q=0;q<g->ns[p]&&!kn;q++){int i=g->scan[p][q].i;kn=i==f||(g->m->adj[i]>>f&1);}
  if(kn){known->k=c->k;known->i=c->i;*remain=c->total-c->spent;}return 1;}
int branchload(const Game*g,uint32_t sn,int e,int o){const Map*m=g->m;int a=m->la[e],b=m->lb[e],h=HOME[o];int r=m->dist[h][a]>m->dist[h][b]?a:b,x=r==a?b:a;uint32_t br=B(r),f=br;int load=0;uint32_t own=g->own[o]&sn;
  while(f){int i=__builtin_ctz(f);f&=f-1;if(i==h||i==x)return 0;load+=m->r.pay[i]+g->up[i];uint32_t n=g->live[i]&own&~br;if(i==r)n&=~B(x);br|=n;f|=n;}return load;}
uint64_t atrisk(const Game*g,int p,int e){return g->rate[p]-income(g,flood(g,p,g->m->la[e],g->m->lb[e]));}
static void setoff(Game*g,int e,int v){int a=g->m->la[e],b=g->m->lb[e];g->off[e]=v;if(v){g->live[a]&=~B(b);g->live[b]&=~B(a);}else{g->live[a]|=B(b);g->live[b]|=B(a);}}
void tick(Game*g){const Map*m=g->m;const Rules*r=&m->r;int ch=0;g->t++;
  if(g->dirty>0)for(int e=0;e<NL;e++)if(g->off[e]&&!--g->off[e]){setoff(g,e,0);g->dirty--;ch=1;}
  for(int p=0;p<2;p++){int n=0;for(int k=0;k<g->ns[p];k++){Scan s=g->scan[p][k];if(--s.left>0)g->scan[p][n++]=s;}g->ns[p]=n;}
  struct{int p,k;Crew j;}F[4];int nf=0;
  for(int p=0;p<2;p++)for(int k=0;k<2;k++){Crew*c=&g->c[p][k];if(!c->busy)continue;if(++c->spent==c->total){F[nf].p=p;F[nf].k=k;F[nf++].j=*c;c->at=c->dest;c->busy=0;c->ready=g->t+8+(int)(rnd(g)*10);}}
  for(int pass=0;pass<2;pass++)for(int f=0;f<nf;f++){Crew*j=&F[f].j;int p=F[f].p;if((j->k==CUT)!=pass)continue;ch=1;int i=j->i;
    if(j->k==EXT){int dead=0;for(int h=0;h<nf;h++)if(F[h].p!=p&&F[h].j.k==EXT&&F[h].j.i==i)dead=1;if(dead){g->owner[i]=-2;continue;}if(g->owner[i]!=-1)continue;g->owner[i]=p;g->own[p]|=B(i);}
    else if(j->k==BST){g->up[i]=r->up;if(g->cuts[p]<r->cap)g->cuts[p]++;}
    else if(j->k==SCT){if(g->ns[p]<16){g->scan[p][g->ns[p]].i=i;g->scan[p][g->ns[p]++].left=r->scan;}}
    else if(j->k==CUT){int w=guard(g,1-p,i);if(w){Crew*c=&g->c[1-p][w-1];Order o={RST,c->at};plan(m,c->at,o,c);c->busy=1;g->blocked[p]++;if(r->steal&&g->cuts[1-p]<r->cap)g->cuts[1-p]++;if(r->stall){Crew*a=&g->c[p][F[f].k];if(!a->busy){Order o2={RST,a->at};plan(m,a->at,o2,a);a->total=r->stall;a->busy=1;}}}
      else{if(!g->off[i])g->dirty++;int before=g->rate[1-p];setoff(g,i,r->off);uint32_t l=flood(g,1-p,-1,-1);if(income(g,l)<before)g->hit[p]++;}}
  }
  if(ch)power(g);
  if(g->t%10==0){g->score[0]+=g->rate[0]+staffed(g,0);g->score[1]+=g->rate[1]+staffed(g,1);}
  if(g->t%50==0){g->hist[0][g->t/50-1]=g->score[0];g->hist[1][g->t/50-1]=g->score[1];}
}

int quiet(const Game*g,int until){ // ticks that can pass before anything finishes, expires or needs a decision
  int n=until-g->t;for(int p=0;p<2;p++){for(int k=0;k<2;k++){const Crew*c=&g->c[p][k];if(c->busy){int d=c->total-c->spent;if(d<n)n=d;}}for(int k=0;k<g->ns[p];k++)if(g->scan[p][k].left<n)n=g->scan[p][k].left;}
  if(g->dirty>0)for(int e=0;e<NL;e++)if(g->off[e]&&g->off[e]<n)n=g->off[e];return n-1;}
void skip(Game*g,int n){if(n<=0)return;
  for(int p=0;p<2;p++){for(int k=0;k<2;k++)if(g->c[p][k].busy)g->c[p][k].spent+=n;for(int k=0;k<g->ns[p];k++)g->scan[p][k].left-=n;}
  if(g->dirty>0)for(int e=0;e<NL;e++)if(g->off[e])g->off[e]-=n;
  int t=g->t;g->t+=n;int pays=g->t/10-t/10;int rt[2]={g->rate[0]+staffed(g,0),g->rate[1]+staffed(g,1)};
  for(int j=(t/50+1)*50;j<=g->t;j+=50){int q=j/10-t/10;for(int p=0;p<2;p++)g->hist[p][j/50-1]=g->score[p]+q*rt[p];}
  if(t<500&&g->t>=500){int q=50-t/10;g->half=g->score[0]-g->score[1]+q*(rt[0]-rt[1]);}
  g->score[0]+=pays*rt[0];g->score[1]+=pays*rt[1];}
