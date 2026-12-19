#!/bin/sh
# Recompila o FIGHTER PILOT MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o fighter-pilot src/fighter-pilot.c
cp fighter-pilot fighter-pilot.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o fighter-pilot-basic src/fighter-pilot.c
cp fighter-pilot-basic fighter-pilot-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o fighter-pilot-mono src/fighter-pilot.c
cp fighter-pilot-mono fighter-pilot-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o fighter-pilot-mono-basic src/fighter-pilot.c
cp fighter-pilot-mono-basic fighter-pilot-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o fighter-pilot-sg6 src/fighter-pilot.c
cp fighter-pilot-sg6 fighter-pilot-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o fighter-pilot-sg6-basic src/fighter-pilot.c
cp fighter-pilot-sg6-basic fighter-pilot-sg6-basic.bin
ls -lh fighter-pilot.bin fighter-pilot.cas fighter-pilot.wav \
       fighter-pilot-basic.bin fighter-pilot-basic.cas fighter-pilot-basic.wav \
       fighter-pilot-mono.bin fighter-pilot-mono.cas fighter-pilot-mono.wav \
       fighter-pilot-mono-basic.bin fighter-pilot-mono-basic.cas \
       fighter-pilot-mono-basic.wav \
       fighter-pilot-sg6.bin fighter-pilot-sg6.cas fighter-pilot-sg6.wav \
       fighter-pilot-sg6-basic.bin fighter-pilot-sg6-basic.cas \
       fighter-pilot-sg6-basic.wav
