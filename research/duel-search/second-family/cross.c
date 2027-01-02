#include "league.h"
// ./cross rules a.bin b.bin : each member of a against b's mixture, best few with what they do
int main(int c,char**v){Map m;readrules(v[1],&m);static League A,Z;load(v[2],&A);load(v[3],&Z);seedrs(6);double w[MAXL];
 for(int i=0;i<A.n;i++){w[i]=0;for(int j=0;j<400;j++)w[i]+=winof(&m,&A.x[i],&Z.x[pick(Z.mix,Z.n)],j&1)/4;}
 for(int z=0;z<4;z++){int b=0;for(int i=0;i<A.n;i++)if(w[i]>w[b])b=i;PlanB*x=&A.x[b];printf("%s %.0f%% | cut0 %d scouts %d@%d %d@%d posts %d %d |",A.name[b],w[b],x->cut0,x->scout[0].site,x->scout[0].at,x->scout[1].site,x->scout[1].at,x->post[0].site,x->post[1].site);for(int i=0;i<NW;i++)printf(" %.2f",x->w[i]);puts("");w[b]=-1;
  LogB l;logB=&l;logside=0;Game g;playB(&m,x,&Z.x[pick(Z.mix,Z.n)],7,&g);logB=0;printf("   %d-%d landed %d %d blocked %d %d: ",g.score[0],g.score[1],g.hit[0],g.hit[1],g.blocked[0],g.blocked[1]);for(int k=0;k<2;k++){for(int i=0;i<l.n[k];i++)printf("%d:%c%d ",l.o[k][i].t/10,"ebscwr"[l.o[k][i].k],l.o[k][i].i);puts(k?"":"/");}}}
