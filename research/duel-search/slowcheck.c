#include "botA.h"
#include <stdio.h>
int playslow(const Map*,const Gen*,const Gen*,uint32_t,int,int,Game*);
int main(){Map m;srand(9);int bad=0;for(int n=0;n<6000;n++){Rules r=classic();r.leg=5+rand()%20;r.off=50+rand()%300;r.scan=60+rand()%300;r.cap=1+rand()%2;r.stall=rand()%3?0:40;r.post=rand()%4;r.steal=rand()%2;r.work[CUT]=10+rand()%50;mapinit(&m,&r);Gen x[2];for(int i=0;i<2;i++){for(int j=0;j<NG;j++)x[i].g[j]=GLO[j]+(GHI[j]-GLO[j])*rand()/RAND_MAX;clampcls(&x[i],1+rand()%4);}
 Game a,b;int q=playA(&m,x,x+1,n,8,12,&a),w=playslow(&m,x,x+1,n,8,12,&b);if(q!=w||a.half!=b.half||a.rng!=b.rng||memcmp(a.hist,b.hist,sizeof a.hist))bad++;}printf("fast vs tick-by-tick mismatches: %d of 6000\n",bad);}
