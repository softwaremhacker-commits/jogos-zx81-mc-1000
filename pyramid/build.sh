#!/bin/sh
# Recompila o PYRAMID MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o pyramid src/pyramid.c
cp pyramid pyramid.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o pyramid-basic src/pyramid.c
cp pyramid-basic pyramid-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pyramid-mono src/pyramid.c
cp pyramid-mono pyramid-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pyramid-mono-basic src/pyramid.c
cp pyramid-mono-basic pyramid-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pyramid-sg6 src/pyramid.c
cp pyramid-sg6 pyramid-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pyramid-sg6-basic src/pyramid.c
cp pyramid-sg6-basic pyramid-sg6-basic.bin
ls -lh pyramid.bin pyramid.cas pyramid.wav \
       pyramid-basic.bin pyramid-basic.cas pyramid-basic.wav \
       pyramid-mono.bin pyramid-mono.cas pyramid-mono.wav \
       pyramid-mono-basic.bin pyramid-mono-basic.cas \
       pyramid-mono-basic.wav \
       pyramid-sg6.bin pyramid-sg6.cas pyramid-sg6.wav \
       pyramid-sg6-basic.bin pyramid-sg6-basic.cas \
       pyramid-sg6-basic.wav
