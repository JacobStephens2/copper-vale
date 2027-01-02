// climb2 in out secs seed part parts : improve rule sets, retesting the leaders so that luck averages out
#include "deep2.h"
typedef struct{Rules r;double s;int n;}T;static T t[600];static int n;
static double rank(const T*x){return (x->s+(-1.))/(x->n+1.);}
static void test(T*x,FILE*o){static M2 d;many(&x->r,2,15,&d);double z=obj2(&d);x->s+=z;x->n++;fprintf(o,"n %d mean %.3f ",x->n,x->s/x->n);p2(o,&x->r,&d);}
int main(int c,char**v){NOISE=3;RE=10;initmirror();loadlib("lib.txt");FILE*h=fopen(v[1],"r"),*o=fopen(v[2],"a");double end=time(0)+atof(v[3]);int sd=atoi(v[4]),pt=atoi(v[5]),ps=atoi(v[6]);static char S[4000];int j=0;S_=(sd*7919ull+pt)*1099511628211ull+3;for(int i=0;i<20;i++)xr();
 while(fgets(S,4000,h)&&time(0)<end){char*q=strstr(S," R ");if(!q||j++%ps!=pt)continue;FILE*m=fmemopen(q+3,strlen(q+3),"r");memset(&t[n],0,sizeof(T));rrules(m,&t[n].r);fclose(m);test(&t[n++],o);}
 while(time(0)<end&&n<600){int b[6],k=0;for(int i=0;i<n;i++){int a=k<6?k++:rank(&t[i])>rank(&t[b[5]])?5:-1;if(a<0)continue;b[a]=i;while(a&&rank(&t[b[a]])>rank(&t[b[a-1]])){int y=b[a];b[a]=b[a-1];b[a-1]=y;a--;}}
  int a=b[xr()%k];if(u01()<.4&&t[a].n<8)test(&t[a],o);else{memset(&t[n],0,sizeof(T));t[n].r=mutrules(t[a].r);test(&t[n++],o);}}}
