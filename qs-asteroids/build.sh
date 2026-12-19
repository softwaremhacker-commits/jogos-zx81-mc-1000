#!/bin/sh
# Recompila o QS ASTEROIDS MC-1000 nas duas versoes (fiel
# monocromatica RG6 e colorida CG6), cada uma TLOAD e BASIC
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
for modo in rg6 cg6; do
    if [ "$modo" = rg6 ]; then DEF=-DVIDEO_RG6=1; else DEF=-DVIDEO_RG6=0; fi
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o qs-asteroids-$modo src/qs-asteroids.c
    cp qs-asteroids-$modo qs-asteroids-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o qs-asteroids-$modo-basic src/qs-asteroids.c
    cp qs-asteroids-$modo-basic qs-asteroids-$modo-basic.bin
done
ls -lh qs-asteroids-rg6.bin qs-asteroids-rg6.cas qs-asteroids-rg6.wav \
       qs-asteroids-rg6-basic.bin qs-asteroids-rg6-basic.cas qs-asteroids-rg6-basic.wav \
       qs-asteroids-cg6.bin qs-asteroids-cg6.cas qs-asteroids-cg6.wav \
       qs-asteroids-cg6-basic.bin qs-asteroids-cg6-basic.cas qs-asteroids-cg6-basic.wav
