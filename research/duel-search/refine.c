// refine in out A E P En F reps part parts : independent repeats, averaged
#include "stage.h"
int main(int c,char**v){NOISE=3;RE=10;initmirror();loadlib("lib.txt");FILE*h=fopen(v[1],"r"),*o=fopen(v[2],"w");int B[5];for(int i=0;i<5;i++)B[i]=atoi(v[3+i]);int reps=atoi(v[8]),pt=atoi(v[9]),ps=atoi(v[10]);static char L[4000];int j=0;while(fgets(L,4000,h)){char*q=strstr(L," R ");if(!q||j++%ps!=pt)continue;FILE*m=fmemopen(q+3,strlen(q+3),"r");Rules r;rrules(m,&r);fclose(m);St T;memset(&T,0,sizeof T);double mn=9;S_=j*1099511628211ull+pt*17+atoi(v[3])*991+7;for(int i=0;i<20;i++)xr();for(int k=0;k<reps;k++){St S;stage(&r,B[0],B[1],B[2],B[3],B[4],&S);double*a=(double*)&T,*b=(double*)&S;
#define AV(x) T.x+=S.x/reps
 AV(score);AV(eff);AV(intens);AV(cb);AV(skill);AV(cuts);AV(hits);AV(blk);AV(avg);AV(gap);AV(counter);for(int i=0;i<4;i++){AV(u[i]);AV(mass[i]);}for(int i=0;i<16;i++)AV(W[i]);if(S.score<mn)mn=S.score;}
 /* averaged table decides: consistent winners only */ double ct=0;for(int x=0;x<4;x++){double b=0;for(int y=0;y<4;y++)if(y!=x&&T.W[y*4+x]-.5>b)b=T.W[y*4+x]-.5;ct+=fmin(b,.10)/4;}T.counter=ct;double mx=0,lo=9,sum=0;for(int i=0;i<4;i++){if(T.u[i]>mx)mx=T.u[i];if(T.u[i]<lo)lo=T.u[i];}for(int i=0;i<4;i++)sum+=mx-T.u[i];
 T.score=1-3*sum-1.5*(mx-lo)+5*ct-4*fmax(0,.45-T.cb)-4*fmax(0,T.cb-.52)+.5*fmin(1.5,T.hits)+.4*fmin(1,T.blk)-2*fmax(0,.80-T.skill);pst(o,&r,&T);fflush(o);}
 printf("%d sets %ld games\n",j/ps,GAMES);}
