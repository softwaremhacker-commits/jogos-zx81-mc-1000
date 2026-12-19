#!/bin/sh
# Recompila o STARFIGHTER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o starfighter src/starfighter.c
cp starfighter starfighter.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o starfighter-basic src/starfighter.c
cp starfighter-basic starfighter-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o starfighter-mono src/starfighter.c
cp starfighter-mono starfighter-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o starfighter-mono-basic src/starfighter.c
cp starfighter-mono-basic starfighter-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o starfighter-sg6 src/starfighter.c
cp starfighter-sg6 starfighter-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o starfighter-sg6-basic src/starfighter.c
cp starfighter-sg6-basic starfighter-sg6-basic.bin
ls -lh starfighter.bin starfighter.cas starfighter.wav \
       starfighter-basic.bin starfighter-basic.cas starfighter-basic.wav \
       starfighter-mono.bin starfighter-mono.cas starfighter-mono.wav \
       starfighter-mono-basic.bin starfighter-mono-basic.cas \
       starfighter-mono-basic.wav \
       starfighter-sg6.bin starfighter-sg6.cas starfighter-sg6.wav \
       starfighter-sg6-basic.bin starfighter-sg6-basic.cas \
       starfighter-sg6-basic.wav
