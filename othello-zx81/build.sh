#!/bin/sh
# Recompila o OTHELLO MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o othello src/othello.c
cp othello othello.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o othello-basic src/othello.c
cp othello-basic othello-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o othello-mono src/othello.c
cp othello-mono othello-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o othello-mono-basic src/othello.c
cp othello-mono-basic othello-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o othello-sg6 src/othello.c
cp othello-sg6 othello-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o othello-sg6-basic src/othello.c
cp othello-sg6-basic othello-sg6-basic.bin
ls -lh othello.bin othello.cas othello.wav \
       othello-basic.bin othello-basic.cas othello-basic.wav \
       othello-mono.bin othello-mono.cas othello-mono.wav \
       othello-mono-basic.bin othello-mono-basic.cas \
       othello-mono-basic.wav \
       othello-sg6.bin othello-sg6.cas othello-sg6.wav \
       othello-sg6-basic.bin othello-sg6-basic.cas \
       othello-sg6-basic.wav
