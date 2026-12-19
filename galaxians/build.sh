#!/bin/sh
# Recompila o GALAXIANS MC-1000 nas duas versoes (colorida CG6
# e fiel monocromatica RG6), cada uma TLOAD e BASIC LOAD+RUN.
# Usa o z88dk local do projeto do Freeway se existir, senao o
# do PATH.
set -e
cd "$(dirname "$0")"
if [ -x ../../../../projects/freeway-mc1000/tools/z88dk/bin/zcc ]; then
    Z88DK_HOME="$PWD/../../../../projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
for modo in cg6 rg6; do
    if [ "$modo" = rg6 ]; then DEF=-DVIDEO_RG6=1; else DEF=-DVIDEO_RG6=0; fi
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o galaxians-$modo src/galaxians.c
    cp galaxians-$modo galaxians-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o galaxians-$modo-basic src/galaxians.c
    cp galaxians-$modo-basic galaxians-$modo-basic.bin
done
ls -lh galaxians-cg6.bin galaxians-cg6.cas galaxians-cg6.wav \
       galaxians-cg6-basic.bin galaxians-cg6-basic.cas galaxians-cg6-basic.wav \
       galaxians-rg6.bin galaxians-rg6.cas galaxians-rg6.wav \
       galaxians-rg6-basic.bin galaxians-rg6-basic.cas galaxians-rg6-basic.wav
