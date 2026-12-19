#!/bin/sh
# Recompila o QS INVADERS MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o qs-invaders src/qs-invaders.c
cp qs-invaders qs-invaders.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o qs-invaders-basic src/qs-invaders.c
cp qs-invaders-basic qs-invaders-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o qs-invaders-mono src/qs-invaders.c
cp qs-invaders-mono qs-invaders-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o qs-invaders-mono-basic src/qs-invaders.c
cp qs-invaders-mono-basic qs-invaders-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o qs-invaders-sg6 src/qs-invaders.c
cp qs-invaders-sg6 qs-invaders-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o qs-invaders-sg6-basic src/qs-invaders.c
cp qs-invaders-sg6-basic qs-invaders-sg6-basic.bin
ls -lh qs-invaders.bin qs-invaders.cas qs-invaders.wav \
       qs-invaders-basic.bin qs-invaders-basic.cas qs-invaders-basic.wav \
       qs-invaders-mono.bin qs-invaders-mono.cas qs-invaders-mono.wav \
       qs-invaders-mono-basic.bin qs-invaders-mono-basic.cas \
       qs-invaders-mono-basic.wav \
       qs-invaders-sg6.bin qs-invaders-sg6.cas qs-invaders-sg6.wav \
       qs-invaders-sg6-basic.bin qs-invaders-sg6-basic.cas \
       qs-invaders-sg6-basic.wav
