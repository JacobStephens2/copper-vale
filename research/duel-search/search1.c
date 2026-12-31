#include "stage.h"
#define TOPN 150
int main(int c,char**v){int id=atoi(v[1]);double secs=atof(v[2]);NOISE=3;RE=10;initmirror();loadlib("lib.txt");S_=id*1099511628211ull*77+123;for(int i=0;i<20;i++)xr();static Rules T[TOPN];static double ts[TOPN];int nt=0;FILE*o=fopen(v[3],"a");double end=time(0)+secs;St S;long n=0;
 while(time(0)<end){Rules r=nt>40&&u01()<.5?mutrules(T[xr()%nt]):randrules();stage(&r,2,0,0,0,4,&S);pst(o,&r,&S);n++;if(n%50==0)fflush(o);
  if(nt<TOPN){T[nt]=r;ts[nt++]=S.score;}else{int w=0;for(int i=1;i<nt;i++)if(ts[i]<ts[w])w=i;if(S.score>ts[w]){T[w]=r;ts[w]=S.score;}}
  if(n%2000==0)for(int i=0;i<nt;i++)ts[i]-=.15; /* lucky scores fade */ }
 printf("%ld sets %ld games\n",n,GAMES);}
