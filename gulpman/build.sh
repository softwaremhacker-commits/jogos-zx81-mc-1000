#!/bin/sh
# Recompila o GULPMAN MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o gulpman src/gulpman.c
cp gulpman gulpman.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o gulpman-basic src/gulpman.c
cp gulpman-basic gulpman-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o gulpman-mono src/gulpman.c
cp gulpman-mono gulpman-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o gulpman-mono-basic src/gulpman.c
cp gulpman-mono-basic gulpman-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o gulpman-sg6 src/gulpman.c
cp gulpman-sg6 gulpman-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o gulpman-sg6-basic src/gulpman.c
cp gulpman-sg6-basic gulpman-sg6-basic.bin
ls -lh gulpman.bin gulpman.cas gulpman.wav \
       gulpman-basic.bin gulpman-basic.cas gulpman-basic.wav \
       gulpman-mono.bin gulpman-mono.cas gulpman-mono.wav \
       gulpman-mono-basic.bin gulpman-mono-basic.cas \
       gulpman-mono-basic.wav \
       gulpman-sg6.bin gulpman-sg6.cas gulpman-sg6.wav \
       gulpman-sg6-basic.bin gulpman-sg6-basic.cas \
       gulpman-sg6-basic.wav
