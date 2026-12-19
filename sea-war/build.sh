#!/bin/sh
# Recompila o SEA WAR MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o sea-war src/sea-war.c
cp sea-war sea-war.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o sea-war-basic src/sea-war.c
cp sea-war-basic sea-war-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o sea-war-mono src/sea-war.c
cp sea-war-mono sea-war-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o sea-war-mono-basic src/sea-war.c
cp sea-war-mono-basic sea-war-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o sea-war-sg6 src/sea-war.c
cp sea-war-sg6 sea-war-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o sea-war-sg6-basic src/sea-war.c
cp sea-war-sg6-basic sea-war-sg6-basic.bin
ls -lh sea-war.bin sea-war.cas sea-war.wav \
       sea-war-basic.bin sea-war-basic.cas sea-war-basic.wav \
       sea-war-mono.bin sea-war-mono.cas sea-war-mono.wav \
       sea-war-mono-basic.bin sea-war-mono-basic.cas \
       sea-war-mono-basic.wav \
       sea-war-sg6.bin sea-war-sg6.cas sea-war-sg6.wav \
       sea-war-sg6-basic.bin sea-war-sg6-basic.cas \
       sea-war-sg6-basic.wav
