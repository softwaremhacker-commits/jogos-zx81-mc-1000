#!/bin/sh
# Recompila o DRAUGHTS MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o draughts src/draughts.c
cp draughts draughts.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o draughts-basic src/draughts.c
cp draughts-basic draughts-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o draughts-mono src/draughts.c
cp draughts-mono draughts-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o draughts-mono-basic src/draughts.c
cp draughts-mono-basic draughts-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o draughts-sg6 src/draughts.c
cp draughts-sg6 draughts-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o draughts-sg6-basic src/draughts.c
cp draughts-sg6-basic draughts-sg6-basic.bin
ls -lh draughts.bin draughts.cas draughts.wav \
       draughts-basic.bin draughts-basic.cas draughts-basic.wav \
       draughts-mono.bin draughts-mono.cas draughts-mono.wav \
       draughts-mono-basic.bin draughts-mono-basic.cas \
       draughts-mono-basic.wav \
       draughts-sg6.bin draughts-sg6.cas draughts-sg6.wav \
       draughts-sg6-basic.bin draughts-sg6-basic.cas \
       draughts-sg6-basic.wav
