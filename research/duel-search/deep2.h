// Several leagues trained apart, then merged. Everything is judged on whole plans, not on lucky single players.
#include "deep.h"
typedef struct{double W[16],k[16],mass[4],u[4],beat[4],dist,ctr,eff,cb,hits,cuts,blk,avg,turn;Gen best[4];int have[4];}M2;
static void small(const double*W,double temp,double*p,double*u){for(int i=0;i<4;i++)p[i]=.25;for(int t=0;t<3000;t++){double mx=-9;for(int i=0;i<4;i++){u[i]=0;for(int j=0;j<4;j++)u[i]+=W[i*4+j]*p[j];if(u[i]>mx)mx=u[i];}double z=0,e[4];for(int i=0;i<4;i++)z+=e[i]=exp((u[i]-mx)/temp);for(int i=0;i<4;i++)p[i]+=(e[i]/z-p[i])*(3./(t+6));}}
static void many(const Rules*r,int L,int ep,M2*o){static Deep d,big;Map m;mapinit(&m,r);memset(&big,0,sizeof big);memset(o,0,sizeof*o);
  for(int l=0;l<L;l++){deeprun(r,1e6,ep,&d);
    for(int t=0;t<4;t++)for(int k=0;k<3;k++){int b=-1;double bv=-1;for(int i=0;i<d.n;i++)if(d.type[i]==t){double v=val(&d,i);if(v>bv){bv=v;b=i;}}if(b<0)break;d.type[b]=-1;join(&m,&big,d.m[b].g,t,40);}}
  Deep*B=&big;solve(B,.03);for(int i=0;i<B->n;i++)B->type[i]=mtype(&B->m[i]);
  double w[LM];for(int pass=0;pass<4;pass++){ // weight players inside a plan by how well they do against the current mix of plans
    double mix[LM];for(int i=0;i<B->n;i++)mix[i]=pass?w[i]*o->mass[B->type[i]]:B->q[i];double zz=0;for(int i=0;i<B->n;i++)zz+=mix[i];double v[LM],mx[4]={-9,-9,-9,-9},z[4]={0};for(int i=0;i<B->n;i++){v[i]=0;for(int j=0;j<B->n;j++)v[i]+=mix[j]/zz*MT(B,i,j);int t=B->type[i];if(v[i]>mx[t]){mx[t]=v[i];o->best[t]=B->m[i].g;o->have[t]=1;}}
    for(int i=0;i<B->n;i++)z[B->type[i]]+=w[i]=exp((v[i]-mx[B->type[i]])/.02);for(int i=0;i<B->n;i++)w[i]/=z[B->type[i]];
    if(pass==2)for(int i=0;i<B->n;i++)for(int j=i+1;j<B->n;j++){int want=w[i]*w[j]>.01?240:40;if(B->k[i][j]<want)playpair(&m,B,i,j,(want-B->k[i][j]+1)&~1);}
    for(int x=0;x<4;x++)for(int y=0;y<4;y++){double s=0,q=0;for(int i=0;i<B->n;i++)if(B->type[i]==x)for(int j=0;j<B->n;j++)if(B->type[j]==y){s+=w[i]*w[j]*MT(B,i,j);q+=w[i]*w[j];}o->W[x*4+y]=q>0?s/q:(o->have[x]?.7:.3);}
    small(o->W,.03,o->mass,o->u);}
  double D=0;for(int x=0;x<4;x++){double Z=0;for(int y=0;y<4;y++){double q=0;for(int k=0;k<4;k++){double e=o->W[x*4+k]-o->W[y*4+k];q+=(o->mass[k]*.6+.1)*e*e;}double s=1-sqrt(q)/.10;if(s>0)Z+=s*o->mass[y];}D-=o->mass[x]*log(Z);}o->dist=exp(D);o->eff=effn(4,o->mass);
  o->ctr=1;for(int x=0;x<4;x++){for(int y=0;y<4;y++)if(y!=x&&o->have[y]&&o->mass[y]>.05)o->beat[x]=fmax(o->beat[x],o->W[y*4+x]);if(!o->have[x])o->beat[x]=0;o->ctr=fmin(o->ctr,o->beat[x]);}
  Game g;int n=3000,cn=0,tn=0;for(int z=0;z<n;z++){int a[2];for(int s=0;s<2;s++){double u=u01();int i=0;for(;i<B->n-1;i++)if((u-=w[i]*o->mass[B->type[i]])<0)break;a[s]=i;}int s=playA(&m,&B->m[a[0]].g,&B->m[a[1]].g,xr(),RE,RE,&g);o->avg+=(g.score[0]+g.score[1])/2./n;o->hits+=(g.hit[0]+g.hit[1])/2./n;o->cuts+=(g.n[0][CUT]+g.n[1][CUT])/2./n;o->blk+=(g.blocked[0]+g.blocked[1])/2./n;if(s&&g.half){cn++;o->cb+=(s>0)!=(g.half>0);}}o->cb/=cn;GAMES+=n;}
static double obj2(const M2*d){double c=d->cb,g=0;for(int i=0;i<4;i++)g+=fmax(0,.485-d->u[i]);return d->dist+8*(fmin(d->ctr,.6)-.5)-12*g-7*fmax(0,.43-c)-7*fmax(0,c-.52)+.6*fmin(1,d->hits);}
static void p2(FILE*o,const Rules*r,const M2*d){fprintf(o,"OBJ %.3f DIST %.2f eff %.2f cb %.3f hits %.2f cuts %.2f blk %.2f avg %.0f mass %.2f %.2f %.2f %.2f u %.3f %.3f %.3f %.3f beat %.2f %.2f %.2f %.2f W",obj2(d),d->dist,d->eff,d->cb,d->hits,d->cuts,d->blk,d->avg,d->mass[0],d->mass[1],d->mass[2],d->mass[3],d->u[0],d->u[1],d->u[2],d->u[3],d->beat[0],d->beat[1],d->beat[2],d->beat[3]);for(int a=0;a<4;a++)for(int b=a+1;b<4;b++)fprintf(o," %.3f",d->W[a*4+b]);fprintf(o," R ");prules(o,r);fprintf(o,"\n");fflush(o);}
