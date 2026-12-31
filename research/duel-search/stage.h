// Scores a rule set with a fixed library of trained players, then sharpens the best of them.
#include "eval.h"
#define LMAX 32
static Gen LIB[4][LMAX];static int NLIB[4];
static void loadlib(const char*f){FILE*h=fopen(f,"r");int c;while(fscanf(h,"%d",&c)==1&&c>=0){Gen x;for(int g=0;g<NG;g++)fscanf(h,"%f",&x.g[g]);if(NLIB[c]<LMAX)LIB[c][NLIB[c]++]=x;}fclose(h);}
#define K4 4
#define MM (K4*4)
typedef struct{double counter,beat[4],score,eff,intens,cb,skill,cuts,hits,blk,avg,u[4],gap,W[16],mass[4],edge,lead;Gen ch[MM];double q[MM],M[MM*MM],fc[MM],nc[MM],ng[MM];} St;
// budget: A games per library player in the sieve, E rounds of sharpening with P children, F games per pair in the final table
static void stage(const Rules*r,int A,int E,int P,int En,int F,St*S){Map m;mapinit(&m,r);memset(S,0,sizeof*S);Gen top[4][K4+32];double ft[4][K4+32];Game g;
  // sieve: everyone plays everyone's sample
  int L=0;for(int c=0;c<4;c++)L=NLIB[c]>L?NLIB[c]:L;static double f[4][LMAX];memset(f,0,sizeof f);uint32_t sd=xr();double wt[4]={1,1,1,1};int alive[4][LMAX];int na[4];for(int c=0;c<4;c++){na[c]=NLIB[c];for(int i=0;i<na[c];i++)alive[c][i]=i;}
  for(int round=0;round<3;round++){static double s2[4][LMAX];memset(s2,0,sizeof s2);int n=A<<round;
    for(int z=0;z<n;z++){int oc=z&3;int oi=alive[oc][xr()%na[oc]];uint32_t s0=xr();for(int c=0;c<4;c++)for(int i=0;i<na[c];i++){Gen*a=&LIB[c][alive[c][i]],*b=&LIB[oc][oi];int d=z>>2&1?-playA(&m,b,a,s0,RE,RE,&g):playA(&m,a,b,s0,RE,RE,&g);GAMES++;s2[c][i]+=soft(d);}}
    for(int c=0;c<4;c++){for(int a=1;a<na[c];a++){int id=alive[c][a];double v=s2[c][a];int b=a-1;while(b>=0&&s2[c][b]<v){s2[c][b+1]=s2[c][b];alive[c][b+1]=alive[c][b];b--;}s2[c][b+1]=v;alive[c][b+1]=id;}int k=na[c]/2;na[c]=round==2||k<K4?K4:k;}}
  for(int c=0;c<4;c++)for(int t=0;t<K4;t++){top[c][t]=LIB[c][alive[c][t]];ft[c][t]=.5;}
  double q[MM];for(int i=0;i<MM;i++)q[i]=1./MM;
  for(int e=0;e<E;e++){Gen op[MM];for(int c=0;c<4;c++)for(int t=0;t<K4;t++)op[c*K4+t]=top[c][t];int oi[256];uint32_t os[256];for(int z=0;z<En;z++){if(z%2){double u=u01();int i=0;for(;i<MM-1;i++)if((u-=q[i])<0)break;oi[z]=i;}else oi[z]=xr()%MM;os[z]=xr();}
    for(int c=0;c<4;c++){int N=K4+P;for(int i=K4;i<N;i++)top[c][i]=i==N-1?LIB[c][xr()%NLIB[c]]:mutgen(&top[c][xr()%K4],&top[c][xr()%K4],c,e*2>E?.1:.25);
      for(int i=0;i<N;i++){double s=0;for(int z=0;z<En;z++){int d=z>>1&1?-playA(&m,&op[oi[z]],&top[c][i],os[z],RE,RE,&g):playA(&m,&top[c][i],&op[oi[z]],os[z],RE,RE,&g);s+=soft(d);}GAMES+=En;s/=En;ft[c][i]=i<K4&&e?.6*ft[c][i]+.4*s:s;}
      for(int a=1;a<N;a++){Gen x=top[c][a];double v=ft[c][a];int b=a-1;while(b>=0&&ft[c][b]<v){top[c][b+1]=top[c][b];ft[c][b+1]=ft[c][b];b--;}top[c][b+1]=x;ft[c][b+1]=v;}}
    if(e%4==3){double W[MM*MM];int cb,cn;double ac[16];for(int a=0;a<MM;a++)for(int b=a;b<MM;b++){double w=a==b?.5:pairplay(&m,&top[a/K4][a%K4],&top[b/K4][b%K4],4,xr(),ac,&cb,&cn);W[a*MM+b]=w;W[b*MM+a]=1-w;}equil(MM,W,q,.06);}}
  int cb=0,cn=0;double ac[MM][8]={0};double*W=S->M;for(int i=0;i<MM;i++)S->ch[i]=top[i/K4][i%K4];
  for(int a=0;a<MM;a++)for(int b=a;b<MM;b++){double t[16]={0};double w=pairplay(&m,&S->ch[a],&S->ch[b],F,xr(),t,&cb,&cn);if(a==b)w=.5;for(int z=0;z<8;z++){ac[a][z]+=t[z];ac[b][z]+=t[8+z];}W[a*MM+b]=w;W[b*MM+a]=1-w;}
  equil(MM,W,S->q,.05);double cu=0;for(int c=0;c<4;c++)S->u[c]=0;
  for(int a=0;a<MM;a++){double z=ac[a][6],u=0;S->nc[a]=ac[a][0]/z;S->fc[a]=ac[a][1]/z;S->ng[a]=ac[a][2]/z;S->mass[a/K4]+=S->q[a];S->cuts+=S->q[a]*S->nc[a];S->hits+=S->q[a]*ac[a][3]/z;S->blk+=S->q[a]*ac[a][4]/z;S->avg+=S->q[a]*ac[a][5]/z;for(int b=0;b<MM;b++)u+=S->q[b]*W[a*MM+b];
    /* smooth best-of-plan value */ S->u[a/K4]+=exp(u/.03);}
  double mx=0,mn=9;for(int c=0;c<4;c++){S->u[c]=.03*log(S->u[c]/K4);if(S->u[c]>mx)mx=S->u[c];if(S->u[c]<mn)mn=S->u[c];}S->gap=mx-mn;S->edge=mx;double sum=0;for(int c=0;c<4;c++)sum+=mx-S->u[c];
  for(int x=0;x<4;x++)for(int y=0;y<4;y++){double s=0,z=0;for(int a=0;a<K4;a++)for(int b=0;b<K4;b++){double w=(S->q[x*K4+a]+.002)*(S->q[y*K4+b]+.002);s+=w*W[(x*K4+a)*MM+y*K4+b];z+=w;}S->W[x*4+y]=s/z;S->intens+=S->mass[x]*S->mass[y]*fabs(S->W[x*4+y]-.5);}
  S->eff=effn(4,S->mass);S->cb=cn?cb/(double)cn:0;int bi=0;for(int a=0;a<MM;a++)if(S->q[a]>S->q[bi])bi=a;for(int i=0;i<8;i++){Gen x=rndgen(4);S->skill+=match(&m,&S->ch[bi],&x,4,xr(),1)/8;}
  double ct=0;for(int x=0;x<4;x++){double b=0;for(int y=0;y<4;y++)if(y!=x&&S->W[y*4+x]-.5>b)b=S->W[y*4+x]-.5;ct+=fmin(b,.10)/4;S->beat[x]=b+.5;}S->counter=ct;
  S->score=1-3*sum-1.5*S->gap+5*ct-4*fmax(0,.45-S->cb)-4*fmax(0,S->cb-.52)+.5*fmin(1.5,S->hits)+.4*fmin(1,S->blk)-2*fmax(0,.80-S->skill);}
static void pst(FILE*f,const Rules*r,const St*R){fprintf(f,"%.3f eff %.2f int %.3f cb %.2f skill %.2f cuts %.2f hits %.2f blk %.2f avg %.0f gap %.3f ctr %.3f u",R->score,R->eff,R->intens,R->cb,R->skill,R->cuts,R->hits,R->blk,R->avg,R->gap,R->counter);for(int c=0;c<4;c++)fprintf(f," %.3f",R->u[c]);fprintf(f," mass");for(int c=0;c<4;c++)fprintf(f," %.2f",R->mass[c]);fprintf(f," W");for(int a=0;a<4;a++)for(int b=a+1;b<4;b++)fprintf(f," %.2f",R->W[a*4+b]);fprintf(f," R ");prules(f,r);fprintf(f,"\n");}
