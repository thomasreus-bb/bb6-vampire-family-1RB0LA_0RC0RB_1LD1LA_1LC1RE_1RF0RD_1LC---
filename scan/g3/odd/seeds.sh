for s in $(seq $1 $2); do SEED=$s timeout $3 ./odd X 100000000000 1 > y.$s 2>/dev/null; done
