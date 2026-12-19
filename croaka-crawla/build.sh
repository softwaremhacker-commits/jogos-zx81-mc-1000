#!/bin/sh
# Recompila o CROAKA-CRAWLA MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o croaka-crawla src/croaka-crawla.c
cp croaka-crawla croaka-crawla.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o croaka-crawla-basic src/croaka-crawla.c
cp croaka-crawla-basic croaka-crawla-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o croaka-crawla-mono src/croaka-crawla.c
cp croaka-crawla-mono croaka-crawla-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o croaka-crawla-mono-basic src/croaka-crawla.c
cp croaka-crawla-mono-basic croaka-crawla-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o croaka-crawla-sg6 src/croaka-crawla.c
cp croaka-crawla-sg6 croaka-crawla-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o croaka-crawla-sg6-basic src/croaka-crawla.c
cp croaka-crawla-sg6-basic croaka-crawla-sg6-basic.bin
ls -lh croaka-crawla.bin croaka-crawla.cas croaka-crawla.wav \
       croaka-crawla-basic.bin croaka-crawla-basic.cas croaka-crawla-basic.wav \
       croaka-crawla-mono.bin croaka-crawla-mono.cas croaka-crawla-mono.wav \
       croaka-crawla-mono-basic.bin croaka-crawla-mono-basic.cas \
       croaka-crawla-mono-basic.wav \
       croaka-crawla-sg6.bin croaka-crawla-sg6.cas croaka-crawla-sg6.wav \
       croaka-crawla-sg6-basic.bin croaka-crawla-sg6-basic.cas \
       croaka-crawla-sg6-basic.wav
