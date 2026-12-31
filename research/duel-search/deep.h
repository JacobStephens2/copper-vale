// A growing league: each newcomer is trained to beat the current best mix. Slow, and hard to fool.
#include "stage.h"
#define LM 96
typedef struct{Gen g;int c;double cuts,first,posts,blk,hits,n,ext,dark;}Mem;
typedef struct{Mem m[LM];int n;double w[LM][LM];int k[LM][LM];double q[LM];double cb,cn;double u[4],mass[4],W[16],beat[4],eff,edge,best1;int type[LM],lead[4];double hits,cuts,blk,avg,distinct,ctr;}Deep;
static double MT(Deep*d,int i,int j){return i==j?.5:(d->w[i][j]+2)/(d->k[i][j]+4);}
static void playpair(const Map*m,Deep*d,int i,int j,int n){Game g;uint32_t s0=xr();for(int z=0;z<n;z++){int f=z&1;Mem*a=&d->m[f?j:i],*b=&d->m[f?i:j];int r=playA(m,&a->g,&b->g,s0+z*31,RE,RE,&g);GAMES++;Mem*S[2]={a,b};for(int p=0;p<2;p++){Mem*x=S[p];x->cuts+=g.n[p][CUT];x->first+=g.firstcut[p];x->posts+=g.n[p][WCH];x->blk+=g.blocked[1-p];x->hits+=g.hit[p];x->ext+=g.n[p][EXT];x->n++;}double w=r>0?1:r<0?0:.5;if(f)w=1-w;d->w[i][j]+=w;d->w[j][i]+=1-w;d->k[i][j]++;d->k[j][i]++;}}
static void solve(Deep*d,double temp){static double W[LM*LM];int n=d->n;for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*n+j]=MT(d,i,j);
  double p[LM],mx;for(int i=0;i<n;i++)p[i]=1./n;for(int t=0;t<1500;t++){double u[LM];mx=-9;for(int i=0;i<n;i++){u[i]=0;for(int j=0;j<n;j++)u[i]+=W[i*n+j]*p[j];if(u[i]>mx)mx=u[i];}double z=0,e[LM];for(int i=0;i<n;i++)z+=e[i]=exp((u[i]-mx)/temp);for(int i=0;i<n;i++)p[i]+=(e[i]/z-p[i])*(3./(t+6));}memcpy(d->q,p,sizeof(double)*n);}
static int mtype(const Mem*m){return typeofplay(m->cuts/m->n,m->first/m->n,m->posts/m->n);}
static double val(Deep*d,int i){double u=0;for(int j=0;j<d->n;j++)u+=d->q[j]*MT(d,i,j);return u;}
static void drop(Deep*d,int i){int l=--d->n;if(i==l)return;d->m[i]=d->m[l];for(int j=0;j<l;j++)if(j!=i){d->w[i][j]=d->w[l][j];d->k[i][j]=d->k[l][j];d->w[j][i]=d->w[j][l];d->k[j][i]=d->k[j][l];}}
static void join(const Map*m,Deep*d,Gen g,int c,int n){int i=d->n++;memset(&d->m[i],0,sizeof(Mem));d->m[i].g=g;d->m[i].c=c;for(int j=0;j<LM;j++)d->w[i][j]=d->w[j][i]=d->k[i][j]=d->k[j][i]=0;for(int j=0;j<i;j++)playpair(m,d,i,j,n);}
static double vs(const Map*m,Deep*d,const Gen*x,int n,const int*o,const uint32_t*s){double r=0;Game g;for(int z=0;z<n;z++)r+=soft(z&1?-playA(m,&d->m[o[z]].g,x,s[z],RE,RE,&g):playA(m,x,&d->m[o[z]].g,s[z],RE,RE,&g));GAMES+=n;return r/n;}
static void deeprun(const Rules*r,double secs,int maxep,Deep*d){Map m;mapinit(&m,r);memset(d,0,sizeof*d);for(int c=0;c<4;c++)for(int t=0;t<3;t++)join(&m,d,LIB[c][xr()%NLIB[c]],c,16);solve(d,.03);double end=time(0)+secs;
  for(int ep=0;ep<maxep&&time(0)<end;ep++){int c=ep%5;static Gen P[48];double f[48];int n=0;
    // parents: this plan's best, plus library blood
    int ord[LM],no=0;for(int i=0;i<d->n;i++)if(d->m[i].c==c||c==4)ord[no++]=i;double uu[LM];for(int i=0;i<no;i++)uu[i]=val(d,ord[i]);for(int a=1;a<no;a++){int x=ord[a];double v=uu[a];int b=a-1;while(b>=0&&uu[b]<v){ord[b+1]=ord[b];uu[b+1]=uu[b];b--;}ord[b+1]=x;uu[b+1]=v;}
    int np=no<5?no:5;for(int i=0;i<np;i++)P[n++]=d->m[ord[i]].g;for(int i=0;i<np;i++)clampcls(&P[i],c);
    while(n<30){int l=u01()<.35||!np;Gen A=l?LIB[c==4?xr()&3:c][xr()%NLIB[c==4?0:c]]:P[xr()%np],B=np?P[xr()%np]:A;P[n++]=mutgen(&A,&B,c,.22);}
    for(int gen=0;gen<5;gen++){int S=gen==4?120:36;int o[120];uint32_t s[120];for(int z=0;z<S;z++){if(z%4){double u=u01();int i=0;for(;i<d->n-1;i++)if((u-=d->q[i])<0)break;o[z]=i;}else o[z]=xr()%d->n;s[z]=xr();}
      if(gen==4)n=6;for(int i=0;i<n;i++)f[i]=vs(&m,d,&P[i],S,o,s);
      for(int a=1;a<n;a++){Gen x=P[a];double v=f[a];int b=a-1;while(b>=0&&f[b]<v){P[b+1]=P[b];f[b+1]=f[b];b--;}P[b+1]=x;f[b+1]=v;}
      if(gen<3)for(int i=8;i<n;i++)P[i]=mutgen(&P[xr()%8],&P[xr()%8],c,gen?.12:.2);}
    if(d->n>=60){int w=-1;double wv=9;int cnt[5]={0};for(int i=0;i<d->n;i++)cnt[d->m[i].c]++;for(int i=0;i<d->n;i++)if(cnt[d->m[i].c]>8){double v=val(d,i);if(v<wv){wv=v;w=i;}}if(w>=0)drop(d,w);}
    join(&m,d,P[0],c,24);if(ep%5==4)solve(d,.03);}
  // settle: more matches among everyone who matters
  for(int round=0;round<3;round++){solve(d,.03);for(int i=0;i<d->n;i++)for(int j=i+1;j<d->n;j++){double w=d->q[i]*d->q[j];int want=w>1e-4?160:w>1e-6?60:24;if(d->k[i][j]<want)playpair(&m,d,i,j,(want-d->k[i][j]+1)&~1);}}
  solve(d,.02);for(int i=0;i<d->n;i++)d->type[i]=mtype(&d->m[i]);memset(d->mass,0,sizeof d->mass);for(int i=0;i<4;i++){d->u[i]=0;d->lead[i]=-1;}
  for(int i=0;i<d->n;i++){int t=d->type[i];double v=val(d,i);d->mass[t]+=d->q[i];if(v>d->u[t]){d->u[t]=v;d->lead[t]=i;}Mem*x=&d->m[i];d->hits+=d->q[i]*x->hits/x->n;d->cuts+=d->q[i]*x->cuts/x->n;d->blk+=d->q[i]*x->blk/x->n;if(v>d->edge)d->edge=v;}
  for(int x=0;x<4;x++)for(int y=0;y<4;y++){double s=0,z=0;for(int i=0;i<d->n;i++)if(d->type[i]==x)for(int j=0;j<d->n;j++)if(d->type[j]==y){double w=(d->q[i]+1e-5)*(d->q[j]+1e-5);s+=w*MT(d,i,j);z+=w;}d->W[x*4+y]=z?s/z:-1;}
  d->eff=effn(4,d->mass);for(int i=0;i<d->n;i++){double w=1;for(int j=0;j<d->n;j++)if(j!=i&&d->k[i][j]>=60){double v=MT(d,i,j);if(v<w)w=v;}if(w<1&&w>d->best1)d->best1=w;}
  // plans count as different only when their results against the field differ: 10 points apart is fully different
  {double D=0,Zp[4]={0};for(int x=0;x<4;x++)for(int y=0;y<4;y++){double q2=0,mz=0;for(int z=0;z<4;z++)if(d->W[x*4+z]>=0&&d->W[y*4+z]>=0){double e=d->W[x*4+z]-d->W[y*4+z];double w=d->mass[z]*.7+.075;q2+=w*e*e;mz+=w;}double dd=x==y?0:sqrt(q2/(mz>0?mz:1));double Z=1-dd/.10;if(Z<0)Z=0;Zp[x]+=Z*d->mass[y];}for(int x=0;x<4;x++)if(d->mass[x]>1e-6)D-=d->mass[x]*log(Zp[x]);d->distinct=exp(D);
   d->ctr=1;for(int x=0;x<4;x++){d->beat[x]=0;for(int y=0;y<4;y++)if(y!=x&&d->lead[y]>=0&&d->lead[x]>=0&&d->W[y*4+x]>d->beat[x])d->beat[x]=d->W[y*4+x];if(d->beat[x]<d->ctr)d->ctr=d->beat[x];}}
  // comebacks between leaders
  Game g;for(int z=0;z<1200;z++){double u=u01(),v=u01();int i=0,j=0;for(;i<d->n-1;i++)if((u-=d->q[i])<0)break;for(;j<d->n-1;j++)if((v-=d->q[j])<0)break;int s=playA(&m,&d->m[i].g,&d->m[j].g,xr(),RE,RE,&g);GAMES++;d->avg+=(g.score[0]+g.score[1])/2400.;if(s&&g.half){d->cn++;d->cb+=(s>0)!=(g.half>0);}}d->cb/=d->cn;}
static void pdeep(FILE*o,const Rules*r,const Deep*d){fprintf(o,"DIST %.2f ctr %.2f %.2f %.2f %.2f eff %.2f mass %.2f %.2f %.2f %.2f u %.3f %.3f %.3f %.3f one %.2f cb %.2f cuts %.2f hits %.2f blk %.2f avg %.0f n %d W",d->distinct,d->beat[0],d->beat[1],d->beat[2],d->beat[3],d->eff,d->mass[0],d->mass[1],d->mass[2],d->mass[3],d->u[0],d->u[1],d->u[2],d->u[3],d->best1,d->cb,d->cuts,d->hits,d->blk,d->avg,d->n);for(int a=0;a<4;a++)for(int b=a+1;b<4;b++)fprintf(o," %.2f",d->W[a*4+b]);fprintf(o," R ");prules(o,r);fprintf(o,"\n");fflush(o);}
