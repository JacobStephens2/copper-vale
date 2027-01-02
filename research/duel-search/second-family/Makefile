F=-O3 -march=native -ffast-math -Wall -Wno-misleading-indentation -Wno-unused-function
all: trainb testb
trainb: trainb.c famB.c famB.h league.h ../engine.c ../engine.h
	gcc $(F) trainb.c famB.c ../engine.c -o $@ -lm
testb: testb.c famB.c famB.h league.h ../engine.c ../engine.h
	gcc $(F) testb.c famB.c ../engine.c -o $@ -lm
