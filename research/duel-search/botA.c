#include "botA.h"
float NOISE=.95f;
#define FOR(b,M) for(uint32_t _m##b=(M),b;_m##b&&(b=__builtin_ctz(_m##b),1);_m##b&=_m##b-1)
static inline int busyon(const Game*g,int p,int k,int i){const Crew*a=&g->c[p][0],*b=&g->c[p][1];return (a->busy&&a->k==k&&a->i==i)||(b->busy&&b->k==k&&b->i==i);}
void decideA(Game*g,int p,int k,const Gen*x){const float*w=x->g;const Map*m=g->m;const Rules*r=&m->r;const uint32_t sn=seen(g,p),me=g->own[p],foe=g->own[1-p]&sn,lit=g->lit[p];const Crew*c=&g->c[p][k];const Crew*o=&g->c[p][1-k];const int8_t*D=m->dist[c->at];
  Order best={-1,-1};float high=0;struct{Order o;int rem;}R[2];int nr=0;for(int q=0;q<2;q++){int f,rem;Order kn;if(visible(g,p,sn,q,&f,&kn,&rem)&&kn.k>=0){R[nr].o=kn;R[nr++].rem=rem;}}
  const float sec=g->t*.1f,rest=(LIMIT-g->t)*.1f;const int left=LIMIT-g->t;uint32_t av=0;FOR(i,lit)av|=m->adj[i];
#define TRY(K,I,V) do{float v_=(V)+(float)rnd(g)*NOISE-tr*w[travelW];if(v_>high){high=v_;best.k=K;best.i=I;}}while(0)
  FOR(i,lit)if(r->pay[i]&&!g->up[i]&&!busyon(g,p,BST,i)){int tr=D[i]*r->leg,tot=tr+r->work[BST];if(tot>left)continue;float v=w[boostW]*r->up*.5f+(g->cuts[p]<1?w[rechargeW]:0);float lf=(rest-tot*.1f)/40;if(lf<1)v*=1-w[lateGrow]*(1-lf);TRY(BST,i,v);}
  FOR(i,av&~(g->own[0]|g->own[1])){if(g->owner[i]!=-1||busyon(g,p,EXT,i))continue;int tr=D[i]*r->leg,tot=tr+r->work[EXT];if(tot>left)continue;int no=0;for(int z=0;z<nr;z++)if(R[z].o.k==EXT&&R[z].o.i==i&&R[z].rem<tot)no=1;if(no)continue;
    uint32_t al=m->adj[i]&me;float rc=0;FOR(j,m->adj[i]&~(me|foe))if(r->pay[j]>rc)rc=r->pay[j];float v=r->pay[i]*w[siteW]+w[extBias]+rc*w[reachW]+((al&(al-1))?w[loopW]:0)+((al&~lit)?8:0)+((m->adj[i]&foe)?w[denyW]:0);float lf=(rest-tot*.1f)/40;if(lf<1)v*=1-w[lateGrow]*(1-lf);TRY(EXT,i,v);}
  if(g->cuts[p]>0&&sec>=w[cutStart]&&sec<=w[cutEnd]&&!(o->busy&&o->k==CUT&&r->cap<2)){uint32_t tg=av&g->own[1-p],rl=g->lit[1-p]&sn;if(tg)FOR(a,rl)FOR(b,g->live[a]&rl)if(a<b&&(tg&(1u<<a|1u<<b))){int e=m->eid[a][b];if(busyon(g,p,CUT,e)||guard(g,1-p,e))continue;int tr=(D[a]<D[b]?D[a]:D[b])*r->leg,tot=tr+r->work[CUT];if(tot>left)continue;int ld=branchload(g,sn,e,1-p);float v;if(!ld){if(w[cutLoop]<.5f)continue;v=w[cutLoop]*2;}else{float f=(left-tot)/(float)r->off;v=w[cutBias]+(ld>16?16:ld)*w[cutLoad]*(f<1?f:1)*(r->off/140.f);}TRY(CUT,e,v);}}
  if(w[scoutW]>-5&&!(o->busy&&o->k==SCT)&&g->n[p][SCT]*13<=sec){uint32_t un=0;FOR(j,foe)un|=m->adj[j];un&=~sn;FOR(i,un){int tr=D[i]*r->leg;if(tr+r->work[SCT]>left)continue;TRY(SCT,i,w[scoutW]+__builtin_popcount(m->adj[i]&foe));}}
  if(w[guardRisk]>0||w[guardThreat]>0||(r->post&&w[postW]>0)){float risk[NS]={0};uint32_t gd=0;if(w[guardRisk]>0&&sec>=w[guardStart]){uint32_t fr=0;FOR(j,foe)fr|=m->adj[j];fr&=lit;FOR(a,fr)FOR(b,g->live[a]&lit){float v=atrisk(g,p,m->eid[a][b]);if(v>risk[a])risk[a]=v;if(v>risk[b])risk[b]=v;gd|=1u<<a|1u<<b;}}
    uint32_t th=0;int remn=0;for(int z=0;z<nr;z++)if(R[z].o.k==CUT){th|=1u<<m->la[(int)R[z].o.i]|1u<<m->lb[(int)R[z].o.i];if(R[z].rem>remn)remn=R[z].rem;}
    uint32_t ps=0;if(r->post&&w[postW]>.05f&&sec>=w[guardStart]*.5f)FOR(i,lit)if(r->pay[i])ps|=1u<<i;
    FOR(i,(gd|th|ps)&me){int tr=D[i]*r->leg;if(tr>left||(o->at==i&&!o->busy)||(o->busy&&o->k==WCH&&o->i==i))continue;float v=w[guardRisk]*risk[i]+((th>>i&1)&&tr<=remn?w[guardThreat]:0)+((ps>>i&1)?w[postW]*r->post:0);if(v<=0)continue;if(i==c->at){v+=.4f;if(v>high){high=v;best.k=-1;}}else TRY(WCH,i,v);}}
  if(best.k>=0)dispatch(g,p,k,best);
}
int playA(const Map*m,const Gen*a,const Gen*b,uint32_t seed,int ra,int rb,Game*g){begin(g,m,seed);const Gen*G[2]={a,b};int re[2]={ra,rb};
  while(g->t<LIMIT){for(int z=0;z<2;z++){int p=(z+g->t)&1;for(int k=0;k<2;k++){Crew*c=&g->c[p][k];if(!c->busy&&g->t>=c->ready){decideA(g,p,k,G[p]);if(!c->busy)c->ready=g->t+10;}}}
    int u=LIMIT;for(int p=0;p<2;p++)for(int k=0;k<2;k++)if(!g->c[p][k].busy&&g->c[p][k].ready<u)u=g->c[p][k].ready;
    if(u<=g->t)u=g->t+1;skip(g,quiet(g,u));
    int t0[2][2];for(int p=0;p<2;p++)for(int k=0;k<2;k++)t0[p][k]=g->c[p][k].busy;tick(g);for(int p=0;p<2;p++)for(int k=0;k<2;k++)if(t0[p][k]&&!g->c[p][k].busy)g->c[p][k].ready=g->t+re[p]+(int)(rnd(g)*re[p]);
    if(g->t==500)g->half=g->score[0]-g->score[1];}
  return g->score[0]-g->score[1];}
#ifdef SLOWPLAY
int playslow(const Map*m,const Gen*a,const Gen*b,uint32_t seed,int ra,int rb,Game*g){begin(g,m,seed);const Gen*G[2]={a,b};int re[2]={ra,rb};
  while(g->t<LIMIT){for(int z=0;z<2;z++){int p=(z+g->t)&1;for(int k=0;k<2;k++){Crew*c=&g->c[p][k];if(!c->busy&&g->t>=c->ready){decideA(g,p,k,G[p]);if(!c->busy)c->ready=g->t+10;}}}
    int t0[2][2];for(int p=0;p<2;p++)for(int k=0;k<2;k++)t0[p][k]=g->c[p][k].busy;tick(g);for(int p=0;p<2;p++)for(int k=0;k<2;k++)if(t0[p][k]&&!g->c[p][k].busy)g->c[p][k].ready=g->t+re[p]+(int)(rnd(g)*re[p]);
    if(g->t==500)g->half=g->score[0]-g->score[1];}
  return g->score[0]-g->score[1];}
#endif
