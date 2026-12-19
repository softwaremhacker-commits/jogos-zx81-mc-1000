#!/bin/sh
# Recompila o NIGHT GUNNER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o night-gunner src/night-gunner.c
cp night-gunner night-gunner.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o night-gunner-basic src/night-gunner.c
cp night-gunner-basic night-gunner-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o night-gunner-mono src/night-gunner.c
cp night-gunner-mono night-gunner-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o night-gunner-mono-basic src/night-gunner.c
cp night-gunner-mono-basic night-gunner-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o night-gunner-sg6 src/night-gunner.c
cp night-gunner-sg6 night-gunner-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o night-gunner-sg6-basic src/night-gunner.c
cp night-gunner-sg6-basic night-gunner-sg6-basic.bin
ls -lh night-gunner.bin night-gunner.cas night-gunner.wav \
       night-gunner-basic.bin night-gunner-basic.cas night-gunner-basic.wav \
       night-gunner-mono.bin night-gunner-mono.cas night-gunner-mono.wav \
       night-gunner-mono-basic.bin night-gunner-mono-basic.cas \
       night-gunner-mono-basic.wav \
       night-gunner-sg6.bin night-gunner-sg6.cas night-gunner-sg6.wav \
       night-gunner-sg6-basic.bin night-gunner-sg6-basic.cas \
       night-gunner-sg6-basic.wav
