#!/bin/bash
# builds drv (needs gcc, libgmp-dev, an x86 processor with AVX-512); about 10 minutes, most of it FLINT
set -e
D=$(cd "$(dirname "$0")" && pwd); mkdir -p "${1:-build}"; cd "${1:-build}"; B=$PWD
[ -f flint-3.3.1.tar.gz ] || curl -sSLO https://github.com/flintlib/flint/releases/download/v3.3.1/flint-3.3.1.tar.gz
tar xzf flint-3.3.1.tar.gz; cd flint-3.3.1; ./configure --enable-avx2 --disable-static --prefix=$B/fl CFLAGS="-O3 -march=native" >/dev/null; make -j$(nproc) >mk.log 2>&1; make install >/dev/null
patch -p1 < $D/flint-3.3.1.patch; mkdir -p $B/obj
for f in sd_fft sd_ifft sd_fft_ctx mpn_mul mulmod_satisfies_bounds mpn_helpers default_ctx; do gcc -O3 -march=native -Isrc -I. -c src/fft_small/$f.c -o $B/obj/$f.o; done
cd $B; cp $D/*.py $D/*.c $D/*.h .
gcc -O3 -march=native -w drv.c obj/*.o -o drv -Ifl/include -Lfl/lib -lflint -lgmp -lpthread -lm -Wl,-rpath,$B/fl/lib
gcc -O3 -march=native -w raw.c -o raw
