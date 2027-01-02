// Copper Vale line-crew rules, as data. Times are tenths of a second. Mirrors LineGame in copper-vale.prototype.html.
#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#define NS 29
#define NL 62
#define LIMIT 1000
enum{EXT,BST,SCT,CUT,WCH,RST};
typedef struct{int work[6];int leg,off,up,scan,cap,stall,post,steal;int pay[NS];uint64_t closed;} Rules;
typedef struct{ // derived per rule set
  Rules r; uint32_t adj[NS]; int8_t la[NL],lb[NL]; int8_t eid[NS][NS]; int8_t dist[NS][NS],next[NS][NS]; int8_t deg[NS],nb[NS][8],ne[NS][8]; } Map;
typedef struct{int8_t k,i;} Order;
typedef struct{int8_t at,busy,k,i,dest; int8_t path[12],len; int16_t travel,total,spent,ready;} Crew;
typedef struct{int8_t i;int16_t left;} Scan;
typedef struct{
  const Map*m; int8_t owner[NS]; uint8_t up[NS]; int16_t off[NL]; uint32_t own[2],lit[2],live[NS],upm; // live: working neighbours
  int cuts[2],score[2],rate[2],t,half; Crew c[2][2]; Scan scan[2][16]; int ns[2]; uint32_t rng; int dirty;
  int n[2][6],hit[2],blocked[2],firstcut[2]; int hist[2][20]; } Game;
extern const int BASEPAY[NS]; extern const int XY[NS][2];
Rules classic(void); void mapinit(Map*,const Rules*); int mapok(const Map*); // mapok: every site still reachable
void begin(Game*,const Map*,uint32_t seed); void power(Game*); void tick(Game*);
double rnd(Game*); uint32_t seen(const Game*,int p);
int legal(const Game*,int p,Order*out); // LineGame.read(s,p).legal
int plan(const Map*,int at,Order o,Crew*c); // fills path/travel/total, returns total
int dispatch(Game*,int p,int crew,Order o); // 1 if started; caller must pass a legal order
int guard(const Game*,int p,int e); // crew index +1 of side p guarding line e, or 0
int visible(const Game*,int p,uint32_t seen,int crew,int*from,Order*known,int*remain); // can p see rival crew; known->k=-1 if order hidden
int branchload(const Game*,uint32_t seen,int e,int owner); // LineGame.exposure
uint64_t atrisk(const Game*,int p,int e); // income p loses if line e breaks, using p's own lines
int quiet(const Game*g,int until); void skip(Game*,int n);
