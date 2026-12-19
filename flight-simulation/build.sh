#!/bin/sh
# Recompila o FLIGHT SIMULATION MC-1000 nas duas versoes (fiel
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
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o flight-simulation-$modo src/flight-simulation.c
    cp flight-simulation-$modo flight-simulation-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o flight-simulation-$modo-basic src/flight-simulation.c
    cp flight-simulation-$modo-basic flight-simulation-$modo-basic.bin
done
ls -lh flight-simulation-rg6.bin flight-simulation-rg6.cas flight-simulation-rg6.wav \
       flight-simulation-rg6-basic.bin flight-simulation-rg6-basic.cas flight-simulation-rg6-basic.wav \
       flight-simulation-cg6.bin flight-simulation-cg6.cas flight-simulation-cg6.wav \
       flight-simulation-cg6-basic.bin flight-simulation-cg6-basic.cas flight-simulation-cg6-basic.wav
