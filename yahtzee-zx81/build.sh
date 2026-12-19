#!/bin/sh
# Recompila o YAHTZEE MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o yahtzee src/yahtzee.c
cp yahtzee yahtzee.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o yahtzee-basic src/yahtzee.c
cp yahtzee-basic yahtzee-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o yahtzee-mono src/yahtzee.c
cp yahtzee-mono yahtzee-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o yahtzee-mono-basic src/yahtzee.c
cp yahtzee-mono-basic yahtzee-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o yahtzee-sg6 src/yahtzee.c
cp yahtzee-sg6 yahtzee-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o yahtzee-sg6-basic src/yahtzee.c
cp yahtzee-sg6-basic yahtzee-sg6-basic.bin
ls -lh yahtzee.bin yahtzee.cas yahtzee.wav \
       yahtzee-basic.bin yahtzee-basic.cas yahtzee-basic.wav \
       yahtzee-mono.bin yahtzee-mono.cas yahtzee-mono.wav \
       yahtzee-mono-basic.bin yahtzee-mono-basic.cas \
       yahtzee-mono-basic.wav \
       yahtzee-sg6.bin yahtzee-sg6.cas yahtzee-sg6.wav \
       yahtzee-sg6-basic.bin yahtzee-sg6-basic.cas \
       yahtzee-sg6-basic.wav
