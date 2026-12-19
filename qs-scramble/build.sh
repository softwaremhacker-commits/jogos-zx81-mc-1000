#!/bin/sh
# Recompila o QS SCRAMBLE MC-1000 nas duas versoes (colorida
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
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o qs-scramble-$modo src/qs-scramble.c
    cp qs-scramble-$modo qs-scramble-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o qs-scramble-$modo-basic src/qs-scramble.c
    cp qs-scramble-$modo-basic qs-scramble-$modo-basic.bin
done
ls -lh qs-scramble-cg6.bin qs-scramble-cg6.cas qs-scramble-cg6.wav \
       qs-scramble-cg6-basic.bin qs-scramble-cg6-basic.cas qs-scramble-cg6-basic.wav \
       qs-scramble-rg6.bin qs-scramble-rg6.cas qs-scramble-rg6.wav \
       qs-scramble-rg6-basic.bin qs-scramble-rg6-basic.cas qs-scramble-rg6-basic.wav
