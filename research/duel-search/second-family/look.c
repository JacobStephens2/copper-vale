#include "league.h"
// ./look rules league.bin a b : prints what member a and member b do in one match
int main(int c,char**v){Map m;readrules(v[1],&m);static League L;load(v[2],&L);int a=atoi(v[3]),b=atoi(v[4]);
 for(int side=0;side<2;side++){LogB l;logB=&l;logside=side;Game g;int s=playB(&m,&L.x[a],&L.x[b],99,&g);printf("side %d score %d-%d (%+d) landed %d %d blocked %d %d\n",side,g.score[0],g.score[1],s,g.hit[0],g.hit[1],g.blocked[0],g.blocked[1]);
  for(int k=0;k<2;k++){for(int i=0;i<l.n[k];i++){int x=l.o[k][i].i,t=l.o[k][i].k;if(side&&t!=CUT)x=28-x;printf("%d:%c%d ",l.o[k][i].t/10,"ebscwr"[t],x);}puts("");}}}
