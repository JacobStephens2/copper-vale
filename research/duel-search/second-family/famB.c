#include "famB.h"
#define FOR(b,M) for(uint32_t _m##b=(M),b;_m##b&&(b=__builtin_ctz(_m##b),1);_m##b&=_m##b-1)
#define B(i) (1u<<(i))
#define PAUSE 15 // mean human pause between jobs, ticks
LogB*logB;int logside;int postB[2],idleB[2];
static const int HOMEB[2]={11,17};
static inline float fr01(Game*g){return (float)rnd(g);}
// Worst reachable bridge among p's lit lines: income lost if it breaks. extra = sites pretended to be lit too.
typedef struct{const Game*g;uint32_t on,reach;int8_t num[NS],low[NS];int cnt,best,edge;int8_t atbest[NS];}Br;
static int walk(Br*b,int v,int par){const Map*m=b->g->m;b->num[v]=b->low[v]=++b->cnt;int inc=m->r.pay[v]+b->g->up[v];
  uint32_t nx=((b->on>>v&1)&&(b->g->own[0]|b->g->own[1])>>v&1?b->g->live[v]:m->adj[v])&b->on;
  FOR(u,nx){if((int)u==par)continue;if(b->num[u]){if(b->num[u]<b->low[v])b->low[v]=b->num[u];continue;}
    int s=walk(b,u,v);inc+=s;if(b->low[u]<b->low[v])b->low[v]=b->low[u];
    if(b->low[u]>b->num[v]&&((B(u)|B(v))&b->reach)){if(s>b->best){b->best=s;b->edge=m->eid[v][u];}if(s>b->atbest[u])b->atbest[u]=s;if(s>b->atbest[v])b->atbest[v]=s;}}
  return inc;}
static int bridges(Br*b,const Game*g,int p,uint32_t on,uint32_t reach){b->g=g;b->on=on;b->reach=reach;memset(b->num,0,NS);memset(b->atbest,0,NS);b->cnt=0;b->best=0;b->edge=-1;walk(b,HOMEB[p],-1);return b->best;}

// ---- forward simulation of both crews building and boosting from now to the end; returns the points added
typedef struct{int8_t at,pk,pi;int16_t fin,free;}Sc; // pk: 0 nothing pending, 1 build, 2 boost; free = finish + pause
typedef struct{const Map*m;uint32_t lit,opn,bst,pre;float val[NS],pot[NS],bg,span,pw;uint32_t rich;int16_t gone[NS];}Sw; // gone: when the rival is expected to have taken a free site
static float sim(const Sw*z,Sc a,Sc b){const Map*m=z->m;const int leg=m->r.leg,we=m->r.work[EXT],wb=m->r.work[BST];uint32_t lit=z->lit,opn=z->opn,bst=z->bst,av=0;Sc c[2]={a,b};float tot=0;int held[2]={-1,-1};uint32_t rich=z->pw>0?z->rich:0; // pw: guard pay a tick; rich: sites that pay
  FOR(i,lit)av|=m->adj[i];
  for(int k=0;k<2;k++)if(c[k].pk){if(c[k].pk==1)opn&=~B(c[k].pi);else bst&=~B(c[k].pi);}
  for(int step=0;step<30;step++){int k=c[1].free<c[0].free;int s=c[k].free;if(s>=LIMIT)break;
    for(int q=0;q<2;q++)if(c[q].pk&&c[q].fin<=s){if(c[q].pk==1){int i=c[q].pi;lit|=B(i);av|=m->adj[i];if(m->r.pay[i])bst|=B(i);}c[q].pk=0;}
    int paid=(rich&lit)>>c[k].at&1&&held[1-k]!=c[k].at;if(paid)tot+=z->pw*(s<LIMIT-1?PAUSE:0);
    const int8_t*D=m->dist[c[k].at];float bs=0,gain=0;int bi=-1,bk=0,bf=0;
    FOR(j,av&opn){int dt=D[j]*leg+we,f=s+dt;if(f>LIMIT||f>z->gone[j])continue;float sc=(z->val[j]+z->pot[j])*(LIMIT-f)/(dt+z->span);if(sc>bs){bs=sc;bi=j;bk=1;bf=f;gain=z->val[j];}}
    FOR(j,bst){int dt=D[j]*leg+wb,f=s+dt;if(f>LIMIT)continue;float sc=z->bg*(LIMIT-f)/(dt+z->span);if(sc>bs){bs=sc;bi=j;bk=2;bf=f;gain=z->bg;}}
    if(rich){float hold=paid?z->pw*(LIMIT-s):0,job=bi<0?0:gain*(LIMIT-bf)*.1f+(rich>>bi&1?z->pw*(LIMIT-bf):0); // stand guard for pay to the end, or go on working
      if(!paid){int hs=-1,hd=99;FOR(j,rich&lit)if(D[j]<hd&&held[1-k]!=(int)j){hd=D[j];hs=j;}float w=hs<0?0:z->pw*(LIMIT-s-hd*leg);if(w>job){tot+=w;held[k]=hs;c[k].at=hs;c[k].free=LIMIT;continue;}}
      else if(hold>=job){tot+=hold;held[k]=c[k].at;c[k].free=LIMIT;continue;}}
    if(bi<0){c[k].free=c[1-k].pk&&c[1-k].fin>s?c[1-k].fin:LIMIT;continue;}
    tot+=gain*(LIMIT-bf)*.1f;if(bk==1)opn&=~B(bi);else bst&=~B(bi);c[k]=(Sc){bi,bk,bi,bf,bf+PAUSE};}
  return tot;}

void decideB(Game*g,int p,int k,const PlanB*x){
  Crew*c=&g->c[p][k];if(c->busy)return;const Map*m=g->m;const Rules*r=&m->r;const float*w=x->w;int at=c->at,t=g->t,leg=r->leg,q=1-p;
  const int8_t*D=m->dist[at];Crew*o=&g->c[p][1-k];uint32_t lit=g->lit[p],sn=seen(g,p),rl=g->lit[q]&sn,ro=g->own[q]&sn;
#define W(i) (p?28-(i):(i))
  // ---- what can be built or boosted
  uint32_t av=0,bm=0,fr=0;FOR(i,lit){av|=m->adj[i];if(r->pay[i]&&!g->up[i])bm|=B(i);}
  uint32_t opn=~(g->own[p]|ro|B(14))&(B(NS)-1); // believed free
  FOR(j,av&opn){if(g->owner[j]==-1)fr|=B(j);else opn&=~B(j);}
  if(o->busy){if(o->k==EXT)fr&=~B(o->i);if(o->k==BST)bm&=~B(o->i);}
  // ---- rival crews in sight
  int cutline=-1,cutleft=0,rat[2],rin[2],nr=0;uint32_t near=0,idle=0;
  for(int z=0;z<2;z++){int f,rem=0;Order kn;if(!visible(g,p,sn,z,&f,&kn,&rem))continue;
    if(kn.k==EXT&&(fr>>kn.i&1)&&D[(int)kn.i]*leg+r->work[EXT]>=rem)fr&=~B(kn.i),opn&=~B(kn.i);
    if(kn.k==CUT&&rem>0){cutline=kn.i;cutleft=rem;}
    if(kn.k<0||kn.k==CUT)near|=B(f)|m->adj[f];
    if(!g->c[q][z].busy)idle|=B(f);else if(kn.k==WCH)idle|=B(kn.i);
    rat[nr]=f;rin[nr++]=!g->c[q][z].busy?PAUSE/2:kn.k>=0?rem+PAUSE:PAUSE+r->work[EXT]/2;}
  // ---- planned postings and scouting
  for(int z=0;z<2;z++)if(x->post[z].site>=0&&x->post[z].crew==k&&t>=x->post[z].from&&t<x->post[z].to){int s=W(x->post[z].site);
    if(at==s&&g->owner[s]==p)return;
    if((lit>>s&1)&&t+D[s]*leg<x->post[z].to&&!(o->busy&&o->k==WCH&&o->i==s)){dispatch(g,p,k,(Order){WCH,s});return;}}
  for(int z=0;z<2;z++)if(x->scout[z].site>=0&&g->n[p][SCT]==z&&t>=x->scout[z].at){int s=W(x->scout[z].site);
    if((!(sn>>s&1)||g->owner[s]==q)&&!(o->busy&&o->k==SCT&&o->i==s)&&dispatch(g,p,k,(Order){SCT,s}))return;}
  // ---- candidate jobs: first the opening book's next possible job, else the most promising few
  struct{Order o;float v;int fin;int8_t at;}C[24];int n=0;
  Sw z;z.m=m;z.lit=lit;z.opn=opn;z.bst=bm;z.bg=r->up*w[W_BOOST];z.span=w[W_SPAN];z.pw=r->post*w[W_POST]*.1f;z.rich=0;if(r->post)for(int i=0;i<NS;i++)if(r->pay[i])z.rich|=B(i);
  float charge=w[W_CHARGE]*10*(LIMIT-t)/LIMIT,won=r->steal&&g->cuts[p]<r->cap?charge:0; // what a charge won by a block is worth
  uint32_t r1=0,r2=0;FOR(i,rl)r1|=m->adj[i];FOR(i,r1&opn)r2|=m->adj[i];
  FOR(j,opn){float b=0,pay=r->pay[j]+x->sv[W(j)];FOR(u,m->adj[j]&opn)if(r->pay[u]>b)b=r->pay[u];if(r->pay[j]&&r->up>b)b=r->up;z.pot[j]=b*w[W_POT];
    if(r1>>j&1)pay+=w[W_DENY]*r->pay[j];z.val[j]=pay;int gone=r1>>j&1?w[W_RACE]:r2>>j&1?2*w[W_RACE]:LIMIT;
    if(r1>>j&1)for(int a=0;a<nr;a++){int e=rin[a]+m->dist[rat[a]][j]*leg+r->work[EXT];if(e+w[W_RACE]*.5f<gone)gone=e+w[W_RACE]*.5f;} // a rival crew in sight could be there by then
    z.gone[j]=t+gone<LIMIT?t+gone:LIMIT;}
  if(fr01(g)>=w[W_EPS]){const int8_t*bk=x->book[0][k];for(int a=0;a<2;a++)if(x->tell[a].site>=0&&t>=x->tell[a].from&&(ro>>W(x->tell[a].site)&1)){bk=x->book[a+1][k];break;}
    for(int b=0;b<BOOK;b++){int code=bk[b];if(!code)break;int ext=code<33,s=W(ext?code-1:code-33);if(!((ext?fr:bm)>>s&1))continue;
      int f=t+D[s]*leg+r->work[ext?EXT:BST];if(f>LIMIT)continue;C[0].o=(Order){ext?EXT:BST,s};C[0].fin=f;n=1;break;}}
  int booked=n;
  if(!n){float sc[24];
#define TOP 5
#define PUT(K,S,F,V) do{float _v=V;int _i=n<TOP?n++:TOP;if(_i==TOP){if(_v<=sc[TOP-1])break;_i=TOP-1;}while(_i&&sc[_i-1]<_v){sc[_i]=sc[_i-1];C[_i]=C[_i-1];_i--;}sc[_i]=_v;C[_i].o=(Order){K,S};C[_i].fin=F;}while(0)
    FOR(j,fr){int dt=D[j]*leg+r->work[EXT],f=t+dt;if(f<=LIMIT)PUT(EXT,j,f,(z.val[j]+z.pot[j])*(LIMIT-f)/(dt+z.span));}
    FOR(j,bm){int dt=D[j]*leg+r->work[BST],f=t+dt;if(f<=LIMIT)PUT(BST,j,f,z.bg*(LIMIT-f)/(dt+z.span));}}
  Br br;int w0=-1;uint32_t reach=r1&lit?r1:0;for(int i=0;i<n;i++){int s=C[i].o.i;C[i].at=s;
    if(C[i].o.k==BST){C[i].v=z.bg*(LIMIT-C[i].fin)*.1f;if(g->cuts[p]<r->cap)C[i].v+=w[W_CHARGE]*10*(LIMIT-C[i].fin)/LIMIT;}
    else{C[i].v=z.val[s]*(LIMIT-C[i].fin)*.1f;
      if(!booked&&reach&&w[W_LOOP]>.02f&&__builtin_popcount(m->adj[s]&lit)>1){if(w0<0)w0=bridges(&br,g,p,lit,reach);if(w0>0){Br b2;C[i].v+=w[W_LOOP]*(w0-bridges(&b2,g,p,lit|B(s),reach))*r->off*.1f;}}}}
  int jobs=n;
  // ---- cuts
  if(g->cuts[p]>0&&x->style!=NEVERCUT&&t>=x->cut0&&t<x->cut1&&(av&g->own[q])){
    int force=x->style==EARLYCUT&&!g->n[p][CUT];uint32_t tg=av&g->own[q];float hid=0,b1=0,b2=0;int i1=-1,i2=-1;
    if(w[W_HIDDEN]>.02f){int h=t/50,a=h?g->hist[q][h-1]:0,s=t/10-h*5;float rate=s?(float)(g->score[q]-a)/s:h>1?(a-g->hist[q][h-2])*.2f:0;FOR(i,rl)rate-=r->pay[i]+g->up[i];hid=rate>0?rate*w[W_HIDDEN]:0;}
    FOR(a,rl)FOR(b,g->live[a]&rl){if(a>b||!(tg&(B(a)|B(b))))continue;int e=m->eid[a][b];if(o->busy&&o->k==CUT&&o->i==e)continue;
      float load=branchload(g,sn,e,q);if(hid>0&&(m->dist[HOMEB[q]][a]<2||m->dist[HOMEB[q]][b]<2))load+=hid;
      if(load<=0||(!force&&load<w[W_LMIN]))continue;
      int d=D[b]<D[a]?b:a,f=t+D[d]*leg+r->work[CUT];if(f>=LIMIT-9)continue;
      float len=LIMIT-f;if(len>r->off)len=r->off;float v=load*len*.1f*w[W_CUT];if(idle&(B(a)|B(b)))v=v*(1-w[W_AVOID])-(r->steal?w[W_AVOID]*charge:0);if(force)v+=1e4f;
      int i;if(v>b1){if(i1>=0&&i2<0)i2=n++;if(i1>=0)C[i2]=C[i1],b2=b1;else i1=n++;i=i1;b1=v;}else if(v>b2){if(i2<0)i2=n++;i=i2;b2=v;}else continue;
      C[i].o=(Order){CUT,e};C[i].v=v;C[i].fin=f;C[i].at=d;}}
  // ---- guards: stay here, or walk to the line that would hurt most
  int stay=0;if(reach&&(w[W_GUARD]>.02f||cutline>=0)){if(w0<0)w0=bridges(&br,g,p,lit,reach);float len=LIMIT-t;if(len>r->off)len=r->off;
    if(cutline>=0){int a=m->la[cutline],b=m->lb[cutline],e=D[a]<D[b]?a:b;float loss=br.atbest[a]<br.atbest[b]?br.atbest[a]:br.atbest[b],v=(loss*len*.1f+won)*w[W_REACT];
      if(v>0&&(lit>>e&1)&&D[e]*leg<cutleft&&(e==at||(!guard(g,p,cutline)&&!(o->busy&&o->k==WCH)))){C[n].o=(Order){WCH,e};C[n].v=v;C[n].fin=t+cutleft+r->work[RST];C[n++].at=e;}}
    if(w[W_GUARD]>.02f&&br.edge>=0){float pr=w[W_GUARD]*len*.1f,ex=w[W_GUARD]*won;stay=1;
      if(br.atbest[at]){C[n].o=(Order){WCH,at};C[n].v=(br.atbest[at]*pr+ex)*(near>>at&1?1+w[W_THREAT]:1);C[n].fin=t;C[n++].at=at;}
      int a=m->la[br.edge],b=m->lb[br.edge],e=D[a]<D[b]?a:b;
      if(e!=at&&!(o->busy&&o->k==WCH)&&!(!o->busy&&(o->at==a||o->at==b))){C[n].o=(Order){WCH,e};C[n].v=(br.best*pr+ex)*(near>>e&1?1+w[W_THREAT]:1);C[n].fin=t+D[e]*leg;C[n++].at=e;}}}
  if(z.pw>0){uint32_t ok=z.rich&lit;int os=!o->busy?o->at:o->k==WCH?o->i:-1; // guard pay: hold here, or walk to the nearest paying site not already held
    if((ok>>at&1)&&os!=at){if(!stay||w0<=0||!br.atbest[at]){C[n].o=(Order){WCH,at};C[n].v=0;C[n].fin=t;C[n++].at=at;}}
    else{int hs=-1,hd=99;FOR(j,ok)if((int)j!=at&&(int)j!=os&&(D[j]<hd||(D[j]==hd&&w0>0&&br.atbest[j]>br.atbest[hs]))){hd=D[j];hs=j;}if(hs>=0&&t+hd*leg<LIMIT-10){C[n].o=(Order){WCH,hs};C[n].v=0;C[n].fin=t+hd*leg;C[n++].at=hs;}}}
  if(!n)return;
  // ---- price every candidate by simulating what both crews could still build after it
  int b=0;if(n>1){Sc oc={o->at,0,0,t,t+5};if(o->busy){int f=t+o->total-o->spent;oc=(Sc){o->dest,o->k==EXT?1:o->k==BST?2:0,o->i,f,f+PAUSE};}
    float bv=-1e9f;for(int i=0;i<n;i++){Sc me={C[i].at,C[i].o.k==EXT?1:C[i].o.k==BST?2:0,C[i].o.i,C[i].fin,C[i].fin+PAUSE};
      float v=C[i].v+sim(&z,me,oc)+w[W_NOISE]*(LIMIT-t)*.1f*(fr01(g)-.5f);if(v>bv){bv=v;b=i;}}}
  (void)jobs;if(C[b].o.k==WCH&&C[b].o.i==at)return;
  dispatch(g,p,k,C[b].o);
}

int playmix(const Map*m,Decide da,const void*a,Decide db,const void*b,uint32_t seed,Game*out){
  Game local,*g=out?out:&local;begin(g,m,seed);Decide d[2]={da,db};const void*x[2]={a,b};
  int stood=0;postB[0]=postB[1]=idleB[0]=idleB[1]=0;if(logB)logB->n[0]=logB->n[1]=0;
  for(int p=0;p<2;p++)for(int k=0;k<2;k++)g->c[p][k].ready=10+(int)(rnd(g)*10);
  while(g->t<LIMIT){int until=LIMIT,busy=0;
    for(int z=0;z<4;z++){int p=(z>>1)^(g->t&1),k=z&1;Crew*c=&g->c[p][k];if(!c->busy&&c->ready<=g->t){d[p](g,p,k,x[p]);
        int st=!c->busy||c->k==WCH;if(st&&!(stood>>(p*2+k)&1)&&g->t<900)postB[p]++;stood=st?stood|1<<(p*2+k):stood&~(1<<(p*2+k));
        if(!c->busy)c->ready=g->t+10+(int)(rnd(g)*10);
        else if(logB&&p==logside&&logB->n[k]<40){int n=logB->n[k]++;logB->o[k][n].k=c->k;logB->o[k][n].i=c->i;logB->o[k][n].t=g->t;}}}
    for(int p=0;p<2;p++)for(int k=0;k<2;k++){Crew*c=&g->c[p][k];if(c->busy)busy|=1<<(p*2+k);else if(c->ready<until)until=c->ready;}
    int was=g->t;skip(g,quiet(g,until));tick(g);for(int z=0;z<4;z++)if(!(busy>>z&1))idleB[z>>1]+=g->t-was;
    for(int p=0;p<2;p++)for(int k=0;k<2;k++)if((busy>>(p*2+k)&1)&&!g->c[p][k].busy)g->c[p][k].ready+=2; // engine pauses 8-17 ticks; ours 10-19
  }
  return g->score[0]-g->score[1];}
int playB(const Map*m,const PlanB*a,const PlanB*b,uint32_t seed,Game*out){return playmix(m,(Decide)decideB,a,(Decide)decideB,b,seed,out);}
