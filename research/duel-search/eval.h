// Measures how many plans survive under one rule set.
#pragma once
#include "engine.c"
#include "botA.c"
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#define NC 5
static uint64_t S_=88172645463325252ull;static inline uint32_t xr(){S_^=S_<<13;S_^=S_>>7;S_^=S_<<17;return S_>>16;}
static inline double u01(){return xr()/4294967296.0;}static inline int ri(int a,int b){return a+xr()%(b-a+1);}
static long GAMES=0;
static Gen ARC[NC][64];static int NARC[NC];
static Gen rndgen(int c){Gen x;for(int j=0;j<NG;j++)x.g[j]=GLO[j]+(GHI[j]-GLO[j])*u01();clampcls(&x,c);return x;}
static Gen mutgen(const Gen*a,const Gen*b,int c,double s){Gen x=*a;for(int j=0;j<NG;j++){if(b&&u01()<.35)x.g[j]=b->g[j];if(u01()<.35)x.g[j]+=(GHI[j]-GLO[j])*s*(u01()+u01()-1);}clampcls(&x,c);return x;}
static double soft(int d){return .5*(d>0?1:d<0?0:.5)+.5*(.5+.5*tanh(d/50.));}
static double match(const Map*m,const Gen*a,const Gen*b,int n,uint32_t s0,int hard){double w=0;Game g;for(int i=0;i<n;i++){int d=i&1?-playA(m,b,a,s0+i*7919,8,8,&g):playA(m,a,b,s0+i*7919,8,8,&g);w+=hard?(d>0?1:d<0?0:.5):soft(d);}GAMES+=n;return w/n;}
// smoothed equilibrium of a symmetric win-rate matrix
static void equil(int n,const double*W,double*q,double temp){double avg[64]={0},p[64];for(int i=0;i<n;i++)p[i]=1./n;int T=600;for(int t=0;t<T;t++){double u[64],mx=-9;for(int i=0;i<n;i++){u[i]=0;for(int j=0;j<n;j++)u[i]+=W[i*n+j]*p[j];if(u[i]>mx)mx=u[i];}double z=0,e[64];for(int i=0;i<n;i++)z+=e[i]=exp((u[i]-mx)/temp);for(int i=0;i<n;i++)p[i]+=(e[i]/z-p[i])*(4./(t+8));}
  for(int i=0;i<n;i++)q[i]=p[i];}
static double effn(int n,const double*q){double h=0;for(int i=0;i<n;i++)if(q[i]>1e-9)h-=q[i]*log(q[i]);return exp(h);}

#define TOP 3
#define NM (NC*TOP)
static int RE=10;
typedef struct{double W[16],mass[4],q[NM],M[NM*NM],eff,intens,comeback,skill,cuts,hits,guards,avg,edge,free;Gen ch[NM];int type[NM];double fc[NM],nc[NM],ng[NM];double score;} Res;
static const char*PLAN[4]={"grow","raid","strike","guard"};
// what a player really does: 0 grow 1 raid 2 strike 3 guard
static int typeofplay(double cuts,double first,double posts){if(cuts>=.7)return first<450?1:2;return posts>=1.?3:0;}
static double pairplay(const Map*m,const Gen*a,const Gen*b,int n,uint32_t s0,double*ac,int*cb,int*cn){double w=0;Game g;for(int i=0;i<n;i++){int f=i&1;int d=f?playA(m,b,a,s0+i*77,RE,RE,&g):playA(m,a,b,s0+i*77,RE,RE,&g);GAMES++;if(f)d=-d;w+=d>0?1:d<0?0:.5;if(d&&g.half){(*cn)++;*cb+=((f?-d:d)>0)!=(g.half>0);}
  for(int s=0;s<2;s++){int p=s^f;double*q=ac+s*8;q[0]+=g.n[p][CUT];q[1]+=g.firstcut[p];q[2]+=g.n[p][WCH];q[3]+=g.hit[p];q[4]+=g.blocked[p];q[5]+=g.score[p];q[6]++;q[7]+=g.n[p][EXT];}}return w/n;}
static void evalset(const Rules*r,int P,int rounds,int n,int nf,Res*R){Map m;mapinit(&m,r);static Gen pop[NC][32];double fit[NC][32];double W[NM*NM],q[NM];memset(R,0,sizeof*R);Gen op[NM];
  for(int c=0;c<NC;c++){for(int i=0;i<P;i++){pop[c][i]=NARC[c]&&i<P*2/3?ARC[c][xr()%NARC[c]]:rndgen(c);if(i&1&&NARC[c])pop[c][i]=mutgen(&pop[c][i],0,c,.25);}for(int t=0;t<TOP;t++){op[c*TOP+t]=pop[c][t];q[c*TOP+t]=1./NM;}}
  for(int k=0;k<rounds;k++){
    // opponents this round: a sample of the current leaders, weighted by how strong they are together
    int no=n;int oi[64];uint32_t os[64];for(int z=0;z<no;z++){if(z%5<2){double u=u01();int i=0;for(;i<NM-1;i++)if((u-=q[i])<0)break;oi[z]=i;}else oi[z]=xr()%NM;os[z]=xr();}
    for(int c=0;c<NC;c++){for(int i=0;i<P;i++){double f=0;for(int z=0;z<no;z++)f+=match(&m,&pop[c][i],&op[oi[z]],2,os[z],0);f/=no;fit[c][i]=k&&i<P/3?(fit[c][i]+f)/2:f;}
      for(int a=1;a<P;a++){Gen g=pop[c][a];double f=fit[c][a];int b=a-1;while(b>=0&&fit[c][b]<f){pop[c][b+1]=pop[c][b];fit[c][b+1]=fit[c][b];b--;}pop[c][b+1]=g;fit[c][b+1]=f;}
      int keep=P/3<TOP?TOP:P/3;if(k<rounds-1)for(int i=keep;i<P;i++)pop[c][i]=i==P-1?rndgen(c):mutgen(&pop[c][xr()%keep],&pop[c][xr()%keep],c,k*2>rounds?.12:.3);}
    for(int c=0;c<NC;c++)for(int t=0;t<TOP;t++)op[c*TOP+t]=pop[c][t];
    if(rounds>5&&k%4==3){int cb,cn;double ac[16];for(int a=0;a<NM;a++)for(int b=a;b<NM;b++){double w=a==b?.5:pairplay(&m,&op[a],&op[b],4,xr(),ac,&cb,&cn);W[a*NM+b]=w;W[b*NM+a]=1-w;}equil(NM,W,q,.08);}}
  int cb=0,cn=0;double ac[NM][8]={0};
  for(int a=0;a<NM;a++)for(int b=a;b<NM;b++){double t[16]={0};double w=pairplay(&m,&op[a],&op[b],a==b?nf/2+1:nf,xr(),t,&cb,&cn);if(a==b)w=.5;for(int z=0;z<8;z++){ac[a][z]+=t[z];ac[b][z]+=t[8+z];}W[a*NM+b]=w;W[b*NM+a]=1-w;}
  equil(NM,W,q,.04);memcpy(R->M,W,sizeof W);memcpy(R->q,q,sizeof q);memcpy(R->ch,op,sizeof op);double tot=0,cu=0,hi=0,gu=0,sc=0;
  for(int a=0;a<NM;a++){double z=ac[a][6];R->nc[a]=ac[a][0]/z;R->fc[a]=ac[a][1]/z;R->ng[a]=ac[a][2]/z;R->type[a]=typeofplay(R->nc[a],R->fc[a],R->ng[a]);R->mass[R->type[a]]+=q[a];cu+=q[a]*R->nc[a];hi+=q[a]*ac[a][3]/z;gu+=q[a]*ac[a][4]/z;sc+=q[a]*ac[a][5]/z;if(a>=4*TOP)R->free+=q[a];}
  R->eff=effn(4,R->mass);R->cuts=cu;R->hits=hi;R->guards=gu;R->avg=sc;R->comeback=cn?cb/(double)cn:0;
  // plan against plan, using each plan's equilibrium members
  double it=0;for(int x=0;x<4;x++)for(int y=0;y<4;y++){double s=0,z=0;for(int a=0;a<NM;a++)if(R->type[a]==x)for(int b=0;b<NM;b++)if(R->type[b]==y){double w=(q[a]+.002)*(q[b]+.002);s+=w*W[a*NM+b];z+=w;}R->W[x*4+y]=z?s/z:.5;it+=R->mass[x]*R->mass[y]*fabs(R->W[x*4+y]-.5);}R->intens=it;
  double ed=0;for(int a=0;a<NM;a++){double u=0;for(int b=0;b<NM;b++)u+=q[b]*W[a*NM+b];if(u>ed)ed=u;}R->edge=ed;
  int bi=0;for(int a=0;a<NM;a++)if(q[a]>q[bi])bi=a;double sk=0;for(int i=0;i<8;i++){Gen x=rndgen(4);sk+=match(&m,&op[bi],&x,4,xr(),1);}R->skill=sk/8;
  double c=R->comeback;R->score=R->eff+fmin(it,.10)*8-5*fmax(0,.42-c)-5*fmax(0,c-.52)-3*fmax(0,.75-R->skill);
  for(int c=0;c<NC;c++){int i=NARC[c]<64?NARC[c]++:xr()%64;ARC[c][i]=op[c*TOP];}}
static void prules(FILE*f,const Rules*r){fprintf(f,"%d %d %d %d %d %d %d %d %d %d %d %d %d",r->work[0],r->work[1],r->work[2],r->work[3],r->work[5],r->leg,r->off,r->up,r->scan,r->cap,r->stall,r->post,r->steal);for(int i=0;i<=14;i++)fprintf(f," %d",r->pay[i]);fprintf(f," %llu",(unsigned long long)r->closed);}
static int rrules(FILE*f,Rules*r){*r=classic();int*P[]={&r->work[0],&r->work[1],&r->work[2],&r->work[3],&r->work[5],&r->leg,&r->off,&r->up,&r->scan,&r->cap,&r->stall,&r->post,&r->steal};for(int i=0;i<13;i++)if(fscanf(f,"%d",P[i])!=1)return 0;for(int i=0;i<=14;i++){fscanf(f,"%d",&r->pay[i]);r->pay[28-i]=r->pay[i];}unsigned long long c;fscanf(f,"%llu",&c);r->closed=c;return 1;}
static int mirror[NL];static void initmirror(){Map m;Rules r=classic();mapinit(&m,&r);for(int e=0;e<NL;e++)mirror[e]=m.eid[28-m.la[e]][28-m.lb[e]];}
static int ev(int a,int b){return a+2*ri(0,(b-a)/2);}
static Rules randrules(){Map m;Rules r;do{r=classic();r.work[0]=ev(30,80);r.work[1]=ev(24,70);r.work[2]=ev(10,30);r.work[3]=ev(20,60);r.work[5]=10*ri(2,20);r.leg=ri(8,20);r.off=10*ri(6,40);r.up=ri(1,3);r.scan=20*ri(5,20);r.cap=ri(1,2);r.stall=u01()<.4?0:10*ri(1,12);r.post=u01()<.35?0:ri(1,4);r.steal=u01()<.5;
   if(u01()<.5)for(int i=0;i<14;i++)if(u01()<.3)r.pay[i]=r.pay[28-i]=ri(0,5);
   if(u01()<.5){int k=ri(1,4);while(k--){int e=ri(0,NL-1);r.closed|=1ull<<e|1ull<<mirror[e];}}mapinit(&m,&r);}while(!mapok(&m)||m.deg[11]<2);return r;}
static Rules mutrules(Rules r){Rules o=r;Map m;do{r=o;int k=ri(1,3);while(k--)switch(ri(0,14)){case 13:r.post=ri(0,4);break;case 14:r.steal^=1;break;case 0:r.work[0]=ev(30,80);break;case 1:r.work[1]=ev(24,70);break;case 2:r.work[2]=ev(10,30);break;case 3:r.work[3]=ev(20,60);break;case 4:r.work[5]=10*ri(2,20);break;case 5:r.leg=ri(8,20);break;case 6:r.off=10*ri(6,40);break;case 7:r.up=ri(1,3);break;case 8:r.scan=20*ri(5,20);break;case 9:r.cap=ri(1,2);break;case 10:r.stall=u01()<.4?0:10*ri(1,10);break;case 11:{int i=ri(0,13);r.pay[i]=r.pay[28-i]=ri(0,5);}break;case 12:{int e=ri(0,NL-1);r.closed^=1ull<<e;if(mirror[e]!=e)r.closed^=1ull<<mirror[e];}}mapinit(&m,&r);}while(!mapok(&m)||m.deg[11]<2);return r;}
static void pres(FILE*f,const Rules*r,const Res*R){fprintf(f,"%.3f eff %.2f int %.3f cb %.2f skill %.2f cuts %.1f hits %.1f blk %.1f avg %.0f free %.2f mass",R->score,R->eff,R->intens,R->comeback,R->skill,R->cuts,R->hits,R->guards,R->avg,R->free);for(int c=0;c<4;c++)fprintf(f," %.2f",R->mass[c]);fprintf(f," W");for(int a=0;a<4;a++)for(int b=a+1;b<4;b++)fprintf(f," %.2f",R->W[a*4+b]);fprintf(f," R ");prules(f,r);fprintf(f,"\n");}
