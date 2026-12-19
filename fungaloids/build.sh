#!/bin/sh
# Recompila o FUNGALOIDS MC-1000 nas duas versoes (colorida
# CG6 e fiel monocromatica RG6), cada uma TLOAD e BASIC
# LOAD+RUN. Usa o z88dk local do projeto do Freeway se
# existir, senao o do PATH.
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
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o fungaloids-$modo src/fungaloids.c
    cp fungaloids-$modo fungaloids-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o fungaloids-$modo-basic src/fungaloids.c
    cp fungaloids-$modo-basic fungaloids-$modo-basic.bin
done
ls -lh fungaloids-cg6.bin fungaloids-cg6.cas fungaloids-cg6.wav \
       fungaloids-cg6-basic.bin fungaloids-cg6-basic.cas fungaloids-cg6-basic.wav \
       fungaloids-rg6.bin fungaloids-rg6.cas fungaloids-rg6.wav \
       fungaloids-rg6-basic.bin fungaloids-rg6-basic.cas fungaloids-rg6-basic.wav
