#!/bin/sh
# Recompila o BOMBER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o bomber src/bomber.c
cp bomber bomber.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o bomber-basic src/bomber.c
cp bomber-basic bomber-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o bomber-mono src/bomber.c
cp bomber-mono bomber-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o bomber-mono-basic src/bomber.c
cp bomber-mono-basic bomber-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o bomber-sg6 src/bomber.c
cp bomber-sg6 bomber-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o bomber-sg6-basic src/bomber.c
cp bomber-sg6-basic bomber-sg6-basic.bin
ls -lh bomber.bin bomber.cas bomber.wav \
       bomber-basic.bin bomber-basic.cas bomber-basic.wav \
       bomber-mono.bin bomber-mono.cas bomber-mono.wav \
       bomber-mono-basic.bin bomber-mono-basic.cas \
       bomber-mono-basic.wav \
       bomber-sg6.bin bomber-sg6.cas bomber-sg6.wav \
       bomber-sg6-basic.bin bomber-sg6-basic.cas \
       bomber-sg6-basic.wav
