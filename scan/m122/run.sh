#!/bin/sh
# no. 122 past the break; about 40 minutes on 2 cores, 8 GB
g++ -O2 -o own_list own_list.cpp && ./own_list 3178918 > blocks.txt      # the 430,745 blocks at visit 3,178,918
python3 chain.py                      # chain of first blocks to the even width 26
python3 beyond.py                     # the same with another method, and on until the 17,194 old blocks are used up
python3 beyond2.py 80000              # the first 80,000 blocks
gcc -O2 -shared -fPIC -o trip.so trip.c
python3 sim.py 1 300; python3 sim.py 2 300        # simulator against the plain machine
python3 closure.py 1 12 36 4; python3 closure.py 1 28 52 4   # all newest windows
python3 moment.py clos_1_12.pkl 30
python3 moment2.py clos_1_12.pkl 24 14 264 outer
python3 moment2.py clos_1_28.pkl 24 14 9999 plain
python3 irr.py
for a in "1 3000" "2 4000" "3 3000" "4 2000"; do python3 inner.py $a; done
python3 after.py 3000 70
for P in 3 4 5; do python3 inner2.py $P 3000; done
