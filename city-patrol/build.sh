#!/bin/sh
# Recompila o CITY PATROL MC-1000 nas tres variantes (colorida
# CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica de
# blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o city-patrol src/city-patrol.c
cp city-patrol city-patrol.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o city-patrol-basic src/city-patrol.c
cp city-patrol-basic city-patrol-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o city-patrol-mono src/city-patrol.c
cp city-patrol-mono city-patrol-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o city-patrol-mono-basic src/city-patrol.c
cp city-patrol-mono-basic city-patrol-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o city-patrol-sg6 src/city-patrol.c
cp city-patrol-sg6 city-patrol-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o city-patrol-sg6-basic src/city-patrol.c
cp city-patrol-sg6-basic city-patrol-sg6-basic.bin
ls -lh city-patrol.bin city-patrol.cas city-patrol.wav \
       city-patrol-basic.bin city-patrol-basic.cas city-patrol-basic.wav \
       city-patrol-mono.bin city-patrol-mono.cas city-patrol-mono.wav \
       city-patrol-mono-basic.bin city-patrol-mono-basic.cas \
       city-patrol-mono-basic.wav \
       city-patrol-sg6.bin city-patrol-sg6.cas city-patrol-sg6.wav \
       city-patrol-sg6-basic.bin city-patrol-sg6-basic.cas \
       city-patrol-sg6-basic.wav
