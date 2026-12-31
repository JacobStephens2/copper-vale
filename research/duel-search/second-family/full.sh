#!/bin/sh
# ./full.sh rules.txt seed out.txt [step] : the whole hidden test for one rule set, one core, 10 steps of 75 s (12.5 minutes).
# Steps 1-3 and 4-6 are two independent leagues, 7 joins them, 8 goes on training,
# 9-10 aim long counters at the best single plan. Give a step number to run only that step.
R=$1;S=$2;O=$3
step(){ case $1 in
 1) ./trainb $R 75 $((S*100+1)) $O.A;; 4) ./trainb $R 75 $((S*100+4)) $O.B;;
 2|3) ./trainb $R 75 $((S*100+$1)) $O.A $O.A.bin;; 5|6) ./trainb $R 75 $((S*100+$1)) $O.B $O.B.bin;;
 7) ./trainb $R 75 $((S*100+7)) $O $O.A.bin merge $O.B.bin;; 8) ./trainb $R 75 $((S*100+8)) $O $O.bin;;
 9|10) ./trainb $R 75 $((S*100+$1)) $O $O.bin counter;; esac; }
if [ -n "$4" ];then step $4;else for i in 1 2 3 4 5 6 7 8 9 10;do step $i || exit 1;done;fi
