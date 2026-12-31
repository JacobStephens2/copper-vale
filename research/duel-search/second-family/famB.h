// Family B: planned openings (lists of jobs per crew, switched by what is seen of the rival) and, under them,
// forward simulation of both crews' remaining work to price every candidate job, cut and guard.
#pragma once
#include "../engine.h"
#define BOOK 12
enum{W_SPAN,W_POT,W_DENY,W_LOOP,W_BOOST,W_CHARGE,W_CUT,W_LMIN,W_AVOID,W_HIDDEN,W_GUARD,W_THREAT,W_REACT,W_NOISE,W_EPS,W_RACE,W_POST,NW};
enum{FREE,NEVERCUT,EARLYCUT,LATECUT,GUARDER};
typedef struct{
  int8_t book[3][2][BOOK];           // opening, then two alternatives; per crew, in West's coordinates: 0 none, 1+site build, 33+site boost
  struct{int8_t site;int16_t from;} tell[2]; // use alternative z once the rival is seen owning this site after this time, site<0 = unused
  struct{int8_t site,crew;int16_t from,to;} post[2]; // planned guard postings, site<0 = unused
  struct{int8_t site;int16_t at;} scout[2];          // planned scouting trips, site<0 = unused
  int16_t cut0,cut1; int8_t style;   // cut window; style = entrant constraint
  float w[NW], sv[NS];               // planner weights; learned extra value of holding each site (points a second)
} PlanB;
typedef struct{int n[2];struct{int8_t k,i;int16_t t;}o[2][40];} LogB; // jobs per crew of side p
void decideB(Game*g,int p,int crew,const PlanB*x); // crew must be idle; dispatches an order or leaves it standing guard
int playB(const Map*,const PlanB*a,const PlanB*b,uint32_t seed,Game*out);
extern int postB[2]; // guard postings in the last match: walks to a site to guard, or decisions to stand still, before 90 s
extern int idleB[2]; // crew-ticks spent standing still in the last match
extern LogB*logB; extern int logside; // optional record of what a side did
typedef void(*Decide)(Game*,int,int,const void*);
int playmix(const Map*,Decide,const void*,Decide,const void*,uint32_t seed,Game*out); // any two deciders, same timing
