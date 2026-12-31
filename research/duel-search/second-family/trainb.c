// ./trainb rules.txt seconds seed out.txt earlier.txt.bin counter : long counters aimed at the best single plan; each joins the league, then the full report
// ./trainb rules.txt seconds seed - earlier.txt.bin probe : one long reply to an earlier mixture, to see how exploitable it still is
// ./trainb rules.txt seconds seed out.txt a.txt.bin merge b.txt.bin : join two independent runs and go on training
// ./trainb rules.txt seconds seed out.txt [earlier.txt.bin] : (the last argument continues an earlier run on the same rules)
// trains a league of family B plans from scratch and reports it. One core.
#include "league.h"
#include <time.h>
static Map M;static League L;static double P[MAXL][MAXL];static int N[MAXL][MAXL];static double gain[MAXL],budget,T0;static long played;
static double cpu(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
#define NOW (cpu()-T0)
// ---- variation
static void learnbook(PlanB*x,int v,const PlanB*opp){ // play a few matches and adopt what was actually done in the best one as opening v
  LogB l,b;int bm=-1e9,bp=0;for(int i=0;i<8;i++){logB=&l;logside=i&1;int s=i&1?-playB(&M,opp,x,rs(),0):playB(&M,x,opp,rs(),0);if(s>bm){bm=s;b=l;bp=i&1;}}logB=0;played+=8;
  int len=2+ri(BOOK-1);for(int k=0;k<2;k++){int n=0;memset(x->book[v][k],0,BOOK);for(int i=0;i<b.n[k]&&n<len&&n<BOOK;i++){int s=bp?28-b.o[k][i].i:b.o[k][i].i;if(b.o[k][i].k==EXT)x->book[v][k][n++]=1+s;else if(b.o[k][i].k==BST)x->book[v][k][n++]=33+s;}}}
static int blen(const int8_t*b){int n=0;while(n<BOOK&&b[n])n++;return n;}
static int rcode(void){if(ri(2))return 1+rsite();int s;do s=rsite();while(!M.r.pay[s]);return 33+s;}
static void ins(int8_t*b,int at,int c){int n=blen(b);if(at>n)at=n;if(at>=BOOK)return;for(int i=BOOK-1;i>at;i--)b[i]=b[i-1];b[at]=c;}
static int del(int8_t*b,int at){int c=b[at];for(int i=at;i<BOOK-1;i++)b[i]=b[i+1];b[BOOK-1]=0;return c;}
static void rtell(PlanB*x,int z,const PlanB*opp){ // branch on a site this rival really claims early
  LogB l;logB=&l;logside=1;playB(&M,x,opp,rs(),0);logB=0;played++;int k=ri(2),s=rsite(),at=ri(300);if(l.n[k]){int i=ri(l.n[k]<7?l.n[k]:7);for(;i>=0;i--)if(l.o[k][i].k==EXT){s=l.o[k][i].i;break;}}
  x->tell[z].site=s;x->tell[z].from=ri(2)?0:at;if(!x->book[z+1][0][0]||ri(2))memcpy(x->book[z+1],x->book[0],2*BOOK);if(ri(2))learnbook(x,z+1,opp);}
static void mutate(PlanB*x,const PlanB*mate,const PlanB*opp){int st=x->style,times=1+(ri(3)==0)+(ri(6)==0);
  while(times--){int u=ri(100),k=ri(2),v=0;for(int z=0;z<2;z++)if(x->tell[z].site>=0&&ri(3)==0)v=z+1;int8_t*b=x->book[v][k];int n=blen(b);
    if(u<28){int z=1+ri(3);while(z--){int i=ri(NW);x->w[i]=x->w[i]*exp(.35*rg())+(ri(4)?0:.15*rg()*DEF[i]);}}
    else if(u<38){int z=1+ri(4);while(z--)x->sv[rsite()]+=.5*rg();}
    else if(u<45&&n>1){int i=ri(n),j=ri(3)?(i+1)%n:ri(n);int8_t t=b[i];b[i]=b[j];b[j]=t;}
    else if(u<50&&n){int c=del(b,ri(n));int8_t*d=x->book[v][ri(3)?k:1-k];ins(d,ri(blen(d)+1),c);}
    else if(u<56)ins(b,ri(n+1),rcode());
    else if(u<60&&n)del(b,ri(n));
    else if(u<64&&n)b[ri(n)]=rcode();
    else if(u<67&&n)memset(b+(n>1?ri(n):0),0,1),b[BOOK-1]=0;
    else if(u<73)learnbook(x,v,opp);
    else if(u<75)raid(x);
    else if(u<78)x->cut0+=60*rg();
    else if(u<80)x->cut1+=100*rg();
    else if(u<84){int z=ri(2);if(x->post[z].site>=0&&ri(3)){if(ri(3)==0)x->post[z].site=-1;else{x->post[z].from+=50*rg();x->post[z].to+=50*rg();if(ri(4)==0)x->post[z].site=rsite();}}else rpost(x,z);}
    else if(u<87){int z=ri(2);if(x->scout[z].site>=0&&ri(2))x->scout[z].site=-1;else{x->scout[z].site=rsite();x->scout[z].at=ri(850);}}
    else if(u<92){int z=ri(2);if(x->tell[z].site>=0&&ri(4)==0)x->tell[z].site=-1;else if(x->tell[z].site>=0&&ri(2))x->tell[z].from+=60*rg();else rtell(x,z,opp);}
    else if(mate){if(ri(2)){memcpy(x->book,mate->book,sizeof x->book);memcpy(x->tell,mate->tell,sizeof x->tell);}else if(ri(3)==0){int z=ri(2);memcpy(x->book[z+1],mate->book[0],2*BOOK);if(x->tell[z].site<0)x->tell[z].site=rsite();}else if(ri(2))memcpy(x->sv,mate->sv,sizeof x->sv);else for(int i=0;i<NW;i++)if(ri(2))x->w[i]=mate->w[i];}
  }
  x->style=st;obey(x);}
// ---- search for a best reply to a weighting of the league
typedef struct{PlanB x;double f,w;int n;}Ind;
typedef struct{int o,east;uint32_t s;}Job;
static double fit(const Ind*a){return a->n?a->f/a->n-.3/sqrt(a->n):-1;}
static void run(Ind*a,const Job*j,int n){for(int i=0;i<n;i++){int s=j[i].east?-playB(&M,&L.x[j[i].o],&a->x,j[i].s,0):playB(&M,&a->x,&L.x[j[i].o],j[i].s,0);double w=s>0?1:s==0?.5:0;a->w+=w;a->f+=.75*w+.25*(.5+.5*tanh(s/50.));}a->n+=n;played+=n;}
static void deal(Job*j,int n,const double*q){double u=ru(),acc=q[0];int o=0;for(int i=0;i<n;i++){while(acc<(i+u)/n&&o<L.n-1)acc+=q[++o];j[i].o=o;}for(int i=n-1;i>0;i--){int k=ri(i+1),x=j[i].o;j[i].o=j[k].o;j[k].o=x;} // evenly spread over the mixture
  for(int i=0;i<n;i++){j[i].east=i&1;j[i].s=rs();}}
static void sortd(Ind*a,int n){for(int i=1;i<n;i++){Ind t=a[i];int k=i;double f=fit(&t);while(k&&fit(&a[k-1])<f){a[k]=a[k-1];k--;}a[k]=t;}}
#define EL 5
#define KIDS 36
static Ind found[2*EL];
static PlanB search(const double*mix,int style,double secs,int fresh,int all,Ind*keep,const Ind*init){ // fresh: start from random plans; init: start from 2*EL given plans
  static Ind e[EL+KIDS];double q[MAXL],end=NOW+secs;for(int i=0;i<L.n;i++)q[i]=.8*mix[i]+.2/L.n; // a fifth of practice against everyone
  Job j[200];int gen=0;
  static Ind c[24];memset(c,0,sizeof c);deal(j,40,q);
  if(init){deal(j,150,q);for(int i=0;i<2*EL;i++){c[i].x=init[i].x;run(c+i,j,150);}sortd(c,2*EL);}else{
  for(int i=0;i<24;i++){if(!fresh&&L.n&&i<16){c[i].x=L.x[i<L.n?i:ri(L.n)];c[i].x.style=style;if(i>=L.n)mutate(&c[i].x,0,&L.x[pick(q,L.n)]);obey(&c[i].x);}else{randplan(&c[i].x,&M,style);if(i%3==2&&L.n)memcpy(c[i].x.book,L.x[ri(L.n)].book,sizeof c[i].x.book);if(i%3==1)learnbook(&c[i].x,0,&L.x[pick(q,L.n)]);}run(&c[i],j,40);}
  sortd(c,24);}memcpy(e,c,EL*sizeof(Ind));
  while(NOW<end){gen++;Ind*k=e+EL;
    if(all&&gen%8==1){ // lean on the opponents the current best plan does worst against
      double worst[MAXL],z=0;for(int o=0;o<L.n;o++){double w=0;for(int i=0;i<30;i++)w+=winof(&M,&e[0].x,&L.x[o],i&1);played+=30;worst[o]=exp(-10*w/30);z+=worst[o];}
      for(int o=0;o<L.n;o++)q[o]=.3*mix[o]+.7*(.5*q[o]+.5*worst[o]/z);z=0;for(int o=0;o<L.n;o++)z+=q[o];for(int o=0;o<L.n;o++)q[o]/=z;
      for(int i=0;i<EL;i++){e[i].f*=.4;e[i].w*=.4;e[i].n*=.4;}}
    for(int i=0;i<KIDS;i++){memset(k+i,0,sizeof(Ind));int a=ri(EL),b=ri(EL);k[i].x=e[a<b?a:b].x;mutate(&k[i].x,ri(2)?&e[ri(EL)].x:&L.x[ri(L.n)],&L.x[pick(q,L.n)]);}
    deal(j,10,q);deal(j+10,32,q);deal(j+42,100,q);for(int i=0;i<KIDS;i++)run(k+i,j,10);sortd(k,KIDS);for(int i=0;i<7;i++)run(k+i,j+10,32);sortd(k,7);for(int i=0;i<3;i++)run(k+i,j+42,100);
    for(int i=0;i<EL;i++)if(e[i].n<3000)run(e+i,j+10,e[i].n<600?132:32);
    for(int i=3;i<KIDS;i++)k[i].n=0;
    sortd(e,EL+3);}
  deal(j,200,q);for(int i=0;i<3;i++)run(e+i,j,200);sortd(e,3);if(keep)memcpy(keep,e,EL*sizeof(Ind));return e[0].x;}
static void raids(const double*q,const PlanB*base,Ind*out,int keep){ // try every scouting site and time on top of a plan, cutting from then on; keep the best few
  if(base->style==NEVERCUT)return;static Ind c[180];int n=0;static const int at[]={0,50,90,130,180,240,320,450};
  for(int s=0;s<NS;s++){if(s==14||XY[s][0]+XY[s][1]<640)continue;for(int a=0;a<8;a++){Ind*k=c+n++;memset(k,0,sizeof*k);k->x=*base;k->x.scout[0].site=s;k->x.scout[0].at=at[a]+ri(20);k->x.scout[1].site=-1;if(k->x.cut0>at[a])k->x.cut0=at[a];if(k->x.w[W_LMIN]>5)k->x.w[W_LMIN]=5;if(k->x.w[W_CUT]<1.2f)k->x.w[W_CUT]=1.2f;obey(&k->x);}}
  Job j[72];deal(j,12,q);deal(j+12,60,q);for(int i=0;i<n;i++)run(c+i,j,12);sortd(c,n);for(int i=0;i<12;i++)run(c+i,j+12,60);sortd(c,12);memcpy(out,c,keep*sizeof(Ind));}
static PlanB reply(const double*mix,int style,double secs,int all){ // two separate searches, one from the league and one from nothing, then both together
  search(mix,style,secs*.25,0,all,found,0);search(mix,style,secs*.4,1,all,found+EL,0);
  PlanB a=found[0].x,b=found[EL].x;raids(mix,&a,found+3,2);raids(mix,&b,found+EL+3,2);return search(mix,style,secs*.35,0,all,0,found);}
// ---- league bookkeeping
static void meet(int a,int b,int n){if(a==b)return;double w=0;for(int i=0;i<n;i++)w+=winof(&M,&L.x[a],&L.x[b],i&1);played+=n;P[a][b]+=w;P[b][a]+=n-w;N[a][b]+=n;N[b][a]+=n;}
static double W(int a,int b){return a==b||!N[a][b]?.5:P[a][b]/N[a][b];}
static void solve(double*x,int n){double r[MAXL]={0},s[MAXL]={0},v[MAXL];for(int i=0;i<n;i++)v[i]=1./n;
  for(int t=1;t<=20000;t++){double u[MAXL],av=0,z=0;for(int i=0;i<n;i++){u[i]=0;for(int j=0;j<n;j++)u[i]+=v[j]*(W(i,j)-.5);av+=u[i]*v[i];}
    for(int i=0;i<n;i++){r[i]+=u[i]-av;if(r[i]<0)r[i]=0;z+=r[i];}for(int i=0;i<n;i++){v[i]=z>0?r[i]/z:1./n;s[i]+=v[i]*t;}}
  double z=0;for(int i=0;i<n;i++)z+=s[i];for(int i=0;i<n;i++){x[i]=s[i]/z;if(x[i]<.004)x[i]=0;}z=0;for(int i=0;i<n;i++)z+=x[i];for(int i=0;i<n;i++)x[i]/=z;}
static void enter(PlanB x,const char*nm,int quick){int i=L.n;double w=0;int n=quick?300:800;for(int k=0;k<n;k++)w+=winof(&M,&x,&L.x[pick(L.mix,L.n)],k&1);played+=n;gain[i]=w/n-.5;L.x[i]=x;memcpy(L.name[i],nm,20);L.n++;
  for(int j=0;j<i;j++)meet(i,j,quick?100:160);memset(L.mix,0,sizeof L.mix);solve(L.mix,L.n);fprintf(stderr,"%5.0fs %-10s gain over mixture %+.1f points\n",NOW,nm,100*gain[i]);}
static void drop(int d){
  for(int i=d;i<L.n-1;i++){L.x[i]=L.x[i+1];strcpy(L.name[i],L.name[i+1]);L.mix[i]=L.mix[i+1];gain[i]=gain[i+1];}
  for(int i=d;i<L.n-1;i++)for(int j=0;j<L.n;j++){P[i][j]=P[i+1][j];N[i][j]=N[i+1][j];}for(int j=d;j<L.n-1;j++)for(int i=0;i<L.n;i++){P[i][j]=P[i][j+1];N[i][j]=N[i][j+1];}
  L.n--;for(int i=0;i<=L.n;i++)P[i][L.n]=P[L.n][i]=N[i][L.n]=N[L.n][i]=0;}
static void evict(void){ // league full: drop the unforced member doing worst against the mixture
  int d=-1;double dw=9;for(int i=0;i<L.n;i++){if(L.mix[i]>0||L.x[i].style)continue;double w=0;for(int j=0;j<L.n;j++)w+=L.mix[j]*W(i,j);if(w<dw){dw=w;d=i;}}if(d<0){d=0;for(int i=0;i<L.n;i++)if(L.mix[i]<L.mix[d])d=i;}
  drop(d);}
static int bestsingle(double*lo,int*foe){int b=0;double bw=-1;for(int i=0;i<L.n;i++){double w=2;int f=0;for(int j=0;j<L.n;j++)if(j!=i&&N[i][j]&&W(i,j)<w)w=W(i,j),f=j;if(w>bw){bw=w;b=i;*foe=f;}}*lo=bw;return b;}
int main(int c,char**v){if(c<5){fprintf(stderr,"usage: trainb rules.txt seconds seed out.txt\n");return 1;}
  if(!readrules(v[1],&M))return 1;budget=atof(v[2]);seedrs(atoi(v[3])+77);T0=cpu();
  static League K;K.n=0;double train=.84*budget;char nm[20]="";
  static int fr,al,made,ct;if(c>5){FILE*h=fopen(v[5],"rb");if(!h||fread(&L,sizeof L,1,h)!=1||fread(P,sizeof P,1,h)!=1||fread(N,sizeof N,1,h)!=1||fread(gain,sizeof gain,1,h)!=1||fread(&fr,4,1,h)!=1||fread(&al,4,1,h)!=1||fread(&made,4,1,h)!=1||fread(&ct,4,1,h)!=1){fprintf(stderr,"cannot resume\n");return 1;}fclose(h);}
  else{
  // three independent starts, each a small league of its own
  for(int s=0;s<3;s++){memset(&L,0,sizeof L);memset(P,0,sizeof P);memset(N,0,sizeof N);L.n=1;randplan(&L.x[0],&M,FREE);L.mix[0]=1;
    for(int i=0;i<3;i++){PlanB x=search(L.mix,FREE,train*.022*(i==0?1.4:.8),i==0,0,0,0);snprintf(nm,20,"start%c%d",'A'+s,i+1);enter(x,nm,1);}
    for(int i=1;i<4;i++){K.x[K.n]=L.x[i];strcpy(K.name[K.n++],L.name[i]);}}
  L=K;memset(P,0,sizeof P);memset(N,0,sizeof N);for(int i=0;i<L.n;i++)for(int j=0;j<i;j++)meet(i,j,160);solve(L.mix,L.n);for(int i=0;i<L.n;i++)gain[i]=9;}
  static const char*sn[]={"","nevercut","earlycut","latecut","guarder"};
  if(c>7&&!strcmp(v[6],"merge")){ // bring in the members of an independent run on the same rules
    static League O;load(v[7],&O);double w=0;for(int k=0;k<4000;k++)w+=winof(&M,&L.x[pick(L.mix,L.n)],&O.x[pick(O.mix,O.n)],k&1);fprintf(stderr,"first mixture against second %.1f%%\n",w/40);
    // keep from both the members in use and those that do best against the other run's mixture
    double wo[MAXL],wl[MAXL];for(int i=0;i<O.n;i++){wo[i]=0;for(int k=0;k<400;k++)wo[i]+=winof(&M,&O.x[i],&L.x[pick(L.mix,L.n)],k&1)/400;wo[i]+=2*O.mix[i];}
    for(int i=0;i<L.n;i++){wl[i]=0;for(int k=0;k<400;k++)wl[i]+=winof(&M,&L.x[i],&O.x[pick(O.mix,O.n)],k&1)/400;wl[i]+=2*L.mix[i]+(L.x[i].style?.2:0);}
    fprintf(stderr,"keeping the best of %d and %d\n",L.n,O.n);
    while(L.n>20){int d=0;for(int i=0;i<L.n;i++)if(wl[i]<wl[d])d=i;drop(d);for(int i=d;i<L.n;i++)wl[i]=wl[i+1];}
    for(int z=0;z<18&&z<O.n;z++){int b=0;for(int i=0;i<O.n;i++)if(wo[i]>wo[b])b=i;int i=L.n;L.x[i]=O.x[b];snprintf(L.name[i],20,"m.%.17s",O.name[b]);wo[b]=-1;gain[i]=9;L.mix[i]=0;L.n++;for(int j=0;j<i;j++)meet(i,j,160);}
    solve(L.mix,L.n);}
  int siege=c>6&&!strcmp(v[6],"counter");
  if(c==7&&!siege){ // probe: spend the whole budget on one reply to an earlier league's mixture, then measure it with fresh matches
    for(int f=0;f<2;f++){PlanB x=f?search(L.mix,FREE,budget*.35,1,0,0,0):reply(L.mix,FREE,budget*.6,0);double w=0,lo=1;int lj=0;for(int k=0;k<4000;k++)w+=winof(&M,&x,&L.x[pick(L.mix,L.n)],k&1);
      for(int j=0;j<L.n;j++){double u=0;for(int k=0;k<400;k++)u+=winof(&M,&x,&L.x[j],k&1);if(u/400<lo)lo=u/400,lj=j;}
      printf("probe (%s): %.1f%% against the mixture (se 0.8); worst member matchup %.0f%% against %s\n",f?"from scratch only":"standard search",w/40,100*lo,L.name[lj]);}return 0;}
  static const int KIND[]={FREE,NEVERCUT,-2,FREE,EARLYCUT,-1,FREE,LATECUT,-2,FREE,GUARDER,-2}; // -1 beat everybody at once, -2 counter to the best single plan
  double per=budget/16;if(per<3)per=3;if(per>12)per=12;int last=0;
  if(siege)while(NOW<train-5){ // the direct test: long counters against whichever single plan is best so far; each joins the league
    double lo,q[MAXL]={0};int foe,b=bestsingle(&lo,&foe);q[b]=1;char who[20];memcpy(who,L.name[b],20);PlanB x=reply(q,FREE,budget*.105,0);if(L.n==MAXL)evict();snprintf(nm,20,"siege%d",++ct);
    double keep=0;int id=L.n;enter(x,nm,0);gain[id]=9;for(int i=0;i<id;i++)if(!strcmp(L.name[i],who))keep=W(i,id);fprintf(stderr,"      best single plan was %s (worst matchup %.0f%%); it wins %.0f%% against this counter\n",who,100*lo,100*keep);last=9;}
  while(last<2){int s=made<12?KIND[made]:made%6==5?-1:made%2?FREE:-2;if(NOW>train-3.2*per){s=FREE;last++;} // the last two are plain replies to the mixture
    made++;if(L.n==MAXL)evict();double sec=last?(train-NOW)/(3-last)*.93:per,q[MAXL]={0},lo;int foe;if(s==-2)q[bestsingle(&lo,&foe)]=1;
    PlanB x=reply(s==-2?q:L.mix,s<0?FREE:s,sec,s==-1);
    if(s==-1)snprintf(nm,20,"beatall%d",++al);else if(s==-2)snprintf(nm,20,"counter%d",++ct);else if(s)snprintf(nm,20,"%s",sn[s]);else snprintf(nm,20,"%s%d","reply",++fr);enter(x,nm,0);}
  // final table
  int n=L.n;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(N[i][j]<320)meet(i,j,320-N[i][j]);
  int best,wj;double lo;for(int z=0;z<3;z++){best=bestsingle(&lo,&wj);for(int j=0;j<n;j++)if(j!=best&&N[best][j]<1000)meet(best,j,1000-N[best][j]);}
  best=bestsingle(&lo,&wj);solve(L.mix,n);double val=0;for(int j=0;j<n;j++)val+=L.mix[j]*W(best,j);
  FILE*o=fopen(v[4],"w");if(!o){perror(v[4]);return 1;}
  fprintf(o,"family B league, %d members, %ld matches, %.0f s\n\nmembers (behaviour against the final mixture, 400 matches each)\n id name        mix%%  vsmix%%  cuts  first-cut-s  posts  stand-s  blocks  margin  opening\n",n,played,NOW);
  double tc=0;for(int i=0;i<n;i++){double cu=0,id=0,fc=0,gp=0,bl=0,mg=0,w=0;int nc=0;for(int k=0;k<400;k++){Game g;int e=k&1;const PlanB*z=&L.x[pick(L.mix,n)];int s=e?-playB(&M,z,&L.x[i],rs(),&g):playB(&M,&L.x[i],z,rs(),&g);cu+=g.n[e][CUT];if(g.firstcut[e]<LIMIT){fc+=g.firstcut[e];nc++;}gp+=postB[e];id+=idleB[e]/10.;bl+=g.blocked[1-e];mg+=s;w+=s>0?1:s==0?.5:0;}
    tc+=L.mix[i]*cu/400;fprintf(o,"%3d %-10s %5.1f  %5.1f  %4.2f  %6.1f      %5.2f    %5.1f   %5.2f   %+5.0f   ",i,L.name[i],100*L.mix[i],w/4,cu/400,nc?fc/nc/10:-1.,gp/400,id/400,bl/400,mg/400);
    for(int v=0;v<3;v++){if(v){if(L.x[i].tell[v-1].site<0)continue;fprintf(o,"\n%78s if rival holds %d after %.0f s: ","",L.x[i].tell[v-1].site,L.x[i].tell[v-1].from/10.);}
      for(int k=0;k<2;k++){for(int b=0;b<BOOK&&L.x[i].book[v][k][b];b++){int q=L.x[i].book[v][k][b];fprintf(o,"%c%d ",q<33?'e':'b',q<33?q-1:q-33);}if(!k)fprintf(o,"/ ");}}fprintf(o,"\n");}
  fprintf(o,"\nwin rate %% of row against column (at least 320 matches each, standard error at most 2.8)\n    ");for(int j=0;j<n;j++)fprintf(o,"%4d",j);for(int i=0;i<n;i++){fprintf(o,"\n%3d ",i);for(int j=0;j<n;j++)fprintf(o,"%4.0f",100*W(i,j));}
  int sup=0;double mx=0;fprintf(o,"\n\nequilibrium mixture:");for(int i=0;i<n;i++)if(L.mix[i]>0){fprintf(o," %s %.0f%%",L.name[i],100*L.mix[i]);sup+=L.mix[i]>=.05;if(L.mix[i]>mx)mx=L.mix[i];}
  fprintf(o,"\nmembers with at least 5%%: %d; largest share %.0f%%; cuts per match in the mixture %.2f\n",sup,100*mx,tc);
  fprintf(o,"best single member: %s, worst matchup %.1f%% against %s (standard error 1.5), %.1f%% against the mixture\n",L.name[best],100*W(best,wj),L.name[wj],100*val);
  { // groups of plans with alike results: join while the average gap between two groups' result rows is under 12 points
    int gr[MAXL],ng=n;for(int i=0;i<n;i++)gr[i]=i;for(;;){double bd=.12;int ba=-1,bb=0;for(int a=0;a<n;a++)for(int b=0;b<a;b++){double d=0;int k=0;for(int i=0;i<n;i++)if(gr[i]==a)for(int j=0;j<n;j++)if(gr[j]==b){double u=0;for(int z=0;z<n;z++)u+=fabs(W(i,z)-W(j,z));d+=u/n;k++;}if(k&&d/k<bd){bd=d/k;ba=a;bb=b;}}
      if(ba<0)break;for(int i=0;i<n;i++)if(gr[i]==ba)gr[i]=bb;ng--;}
    int id[MAXL],m=0;double sh[MAXL];for(int a=0;a<n;a++){double z=0;int k=0;for(int i=0;i<n;i++)if(gr[i]==a){z+=L.mix[i];k++;}if(k){id[m]=a;sh[m++]=z;}}
    for(int i=1;i<m;i++)for(int j=i;j&&sh[j]>sh[j-1];j--){double z=sh[j];sh[j]=sh[j-1];sh[j-1]=z;int y=id[j];id[j]=id[j-1];id[j-1]=y;}
    int m8=m<8?m:8;fprintf(o,"\nplan groups (%d; members whose results are alike), by share of the mixture, and win rate %% of group against group\n",m);
    for(int a=0;a<m8;a++){fprintf(o,"  G%d %3.0f%% |",a+1,100*sh[a]);for(int b=0;b<m8;b++){double u=0,z=0;for(int i=0;i<n;i++)if(gr[i]==id[a])for(int j=0;j<n;j++)if(gr[j]==id[b]){double q=(L.mix[i]+.002)*(L.mix[j]+.002);u+=q*W(i,j);z+=q;}fprintf(o,"%4.0f",100*u/z);}
      int lead=-1;for(int i=0;i<n;i++)if(gr[i]==id[a]&&(lead<0||L.mix[i]>L.mix[lead]))lead=i;fprintf(o," | led by %s:",L.name[lead]);
      LogB l;Game g;double cu=0,st=0;int f0=LIMIT;for(int k=0;k<60;k++){playB(&M,&L.x[lead],&L.x[pick(L.mix,n)],rs(),&g);cu+=g.n[0][CUT]/60.;st+=idleB[0]/600.;if(g.firstcut[0]<f0)f0=g.firstcut[0];}
      logB=&l;logside=0;playB(&M,&L.x[lead],&L.x[pick(L.mix,n)],rs(),&g);logB=0;for(int k=0;k<2;k++){for(int i=0;i<4&&i<l.n[k];i++)fprintf(o," %c%d","ebscwr"[(int)l.o[k][i].k],l.o[k][i].i);if(!k)fprintf(o," /");}fprintf(o,"; cuts %.1f, stands %.0f s; with",cu,st);
      int q=0;for(int i=0;i<n;i++)if(gr[i]==id[a]&&i!=lead&&q++<6)fprintf(o," %s",L.name[i]);fprintf(o,"\n");}
    double back=0,dec=0,land=0,tried=0,blk=0,tie=0;int T=4000;for(int k=0;k<T;k++){Game g;int s=playB(&M,&L.x[pick(L.mix,n)],&L.x[pick(L.mix,n)],rs(),&g),h=g.hist[0][9]-g.hist[1][9];if(h&&s){dec++;back+=(h>0)!=(s>0);}tie+=!s;for(int p=0;p<2;p++){land+=g.hit[p];tried+=g.n[p][CUT];blk+=g.blocked[p];}}
    fprintf(o,"\nmixture against itself, %d matches: comebacks (behind at half time, won) %.1f%% (se 0.7); landed cuts per match, both sides %.2f (tried %.2f, blocked %.2f); draws %.1f%%\n",T,100*back/dec,land/T,tried/T,blk/T,100*tie/T);}
  fprintf(o,"what each entrant gained over the mixture it was trained against, points of win rate (standard error 1.8; last ones show how finished the league is):");for(int i=0;i<n;i++)if(gain[i]<5)fprintf(o," %s %+.1f",L.name[i],100*gain[i]);fprintf(o,"\n");fclose(o);
  snprintf(nm,20,"x");char f[512];snprintf(f,512,"%s.bin",v[4]);o=fopen(f,"wb");fwrite(&L,sizeof L,1,o);fwrite(P,sizeof P,1,o);fwrite(N,sizeof N,1,o);fwrite(gain,sizeof gain,1,o);fwrite(&fr,4,1,o);fwrite(&al,4,1,o);fwrite(&made,4,1,o);fwrite(&ct,4,1,o);fclose(o);return 0;}
