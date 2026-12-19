#!/bin/sh
# Recompila o ROCKET MAN MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o rocket-man src/rocket-man.c
cp rocket-man rocket-man.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o rocket-man-basic src/rocket-man.c
cp rocket-man-basic rocket-man-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o rocket-man-mono src/rocket-man.c
cp rocket-man-mono rocket-man-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o rocket-man-mono-basic src/rocket-man.c
cp rocket-man-mono-basic rocket-man-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o rocket-man-sg6 src/rocket-man.c
cp rocket-man-sg6 rocket-man-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o rocket-man-sg6-basic src/rocket-man.c
cp rocket-man-sg6-basic rocket-man-sg6-basic.bin
ls -lh rocket-man.bin rocket-man.cas rocket-man.wav \
       rocket-man-basic.bin rocket-man-basic.cas rocket-man-basic.wav \
       rocket-man-mono.bin rocket-man-mono.cas rocket-man-mono.wav \
       rocket-man-mono-basic.bin rocket-man-mono-basic.cas \
       rocket-man-mono-basic.wav \
       rocket-man-sg6.bin rocket-man-sg6.cas rocket-man-sg6.wav \
       rocket-man-sg6-basic.bin rocket-man-sg6-basic.cas \
       rocket-man-sg6-basic.wav
