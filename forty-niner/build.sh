#!/bin/sh
# Recompila o FORTY NINER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o forty-niner src/forty-niner.c
cp forty-niner forty-niner.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o forty-niner-basic src/forty-niner.c
cp forty-niner-basic forty-niner-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o forty-niner-mono src/forty-niner.c
cp forty-niner-mono forty-niner-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o forty-niner-mono-basic src/forty-niner.c
cp forty-niner-mono-basic forty-niner-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o forty-niner-sg6 src/forty-niner.c
cp forty-niner-sg6 forty-niner-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o forty-niner-sg6-basic src/forty-niner.c
cp forty-niner-sg6-basic forty-niner-sg6-basic.bin
ls -lh forty-niner.bin forty-niner.cas forty-niner.wav \
       forty-niner-basic.bin forty-niner-basic.cas forty-niner-basic.wav \
       forty-niner-mono.bin forty-niner-mono.cas forty-niner-mono.wav \
       forty-niner-mono-basic.bin forty-niner-mono-basic.cas \
       forty-niner-mono-basic.wav \
       forty-niner-sg6.bin forty-niner-sg6.cas forty-niner-sg6.wav \
       forty-niner-sg6-basic.bin forty-niner-sg6-basic.cas \
       forty-niner-sg6-basic.wav
