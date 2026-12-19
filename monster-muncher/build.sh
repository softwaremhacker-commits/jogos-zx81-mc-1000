#!/bin/sh
# Recompila o MONSTER MUNCHER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o monster-muncher src/monster-muncher.c
cp monster-muncher monster-muncher.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o monster-muncher-basic src/monster-muncher.c
cp monster-muncher-basic monster-muncher-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o monster-muncher-mono src/monster-muncher.c
cp monster-muncher-mono monster-muncher-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o monster-muncher-mono-basic src/monster-muncher.c
cp monster-muncher-mono-basic monster-muncher-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o monster-muncher-sg6 src/monster-muncher.c
cp monster-muncher-sg6 monster-muncher-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o monster-muncher-sg6-basic src/monster-muncher.c
cp monster-muncher-sg6-basic monster-muncher-sg6-basic.bin
ls -lh monster-muncher.bin monster-muncher.cas monster-muncher.wav \
       monster-muncher-basic.bin monster-muncher-basic.cas monster-muncher-basic.wav \
       monster-muncher-mono.bin monster-muncher-mono.cas monster-muncher-mono.wav \
       monster-muncher-mono-basic.bin monster-muncher-mono-basic.cas \
       monster-muncher-mono-basic.wav \
       monster-muncher-sg6.bin monster-muncher-sg6.cas monster-muncher-sg6.wav \
       monster-muncher-sg6-basic.bin monster-muncher-sg6-basic.cas \
       monster-muncher-sg6-basic.wav
