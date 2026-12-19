#!/bin/sh
# Recompila o THRO THE WALL MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o thro-the-wall src/thro-the-wall.c
cp thro-the-wall thro-the-wall.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o thro-the-wall-basic src/thro-the-wall.c
cp thro-the-wall-basic thro-the-wall-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o thro-the-wall-mono src/thro-the-wall.c
cp thro-the-wall-mono thro-the-wall-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o thro-the-wall-mono-basic src/thro-the-wall.c
cp thro-the-wall-mono-basic thro-the-wall-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o thro-the-wall-sg6 src/thro-the-wall.c
cp thro-the-wall-sg6 thro-the-wall-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o thro-the-wall-sg6-basic src/thro-the-wall.c
cp thro-the-wall-sg6-basic thro-the-wall-sg6-basic.bin
ls -lh thro-the-wall.bin thro-the-wall.cas thro-the-wall.wav \
       thro-the-wall-basic.bin thro-the-wall-basic.cas thro-the-wall-basic.wav \
       thro-the-wall-mono.bin thro-the-wall-mono.cas thro-the-wall-mono.wav \
       thro-the-wall-mono-basic.bin thro-the-wall-mono-basic.cas \
       thro-the-wall-mono-basic.wav \
       thro-the-wall-sg6.bin thro-the-wall-sg6.cas thro-the-wall-sg6.wav \
       thro-the-wall-sg6-basic.bin thro-the-wall-sg6-basic.cas \
       thro-the-wall-sg6-basic.wav
