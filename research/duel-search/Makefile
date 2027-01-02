F=-O3 -march=native -ffast-math -w
all: search1 refine climb2 batch2 replay slowcheck parity/bot
search1 refine climb2 batch2: %: %.c engine.c engine.h botA.c botA.h eval.h stage.h deep.h deep2.h
	gcc $(F) $< -o $@ -lm
replay: replay.c engine.c engine.h
	gcc -O2 -w engine.c replay.c -o $@ -lm
slowcheck: slowcheck.c engine.c botA.c
	gcc -O3 -march=native -w -DSLOWPLAY engine.c botA.c slowcheck.c -o $@ -lm
parity/bot: parity/bot.c engine.c botA.c
	gcc -O2 -w parity/bot.c -o $@ -lm
