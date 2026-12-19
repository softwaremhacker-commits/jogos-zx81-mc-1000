#!/bin/sh
# Recompila o SPACE SHUTTLE MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o space-shuttle src/space-shuttle.c
cp space-shuttle space-shuttle.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o space-shuttle-basic src/space-shuttle.c
cp space-shuttle-basic space-shuttle-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o space-shuttle-mono src/space-shuttle.c
cp space-shuttle-mono space-shuttle-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o space-shuttle-mono-basic src/space-shuttle.c
cp space-shuttle-mono-basic space-shuttle-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o space-shuttle-sg6 src/space-shuttle.c
cp space-shuttle-sg6 space-shuttle-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o space-shuttle-sg6-basic src/space-shuttle.c
cp space-shuttle-sg6-basic space-shuttle-sg6-basic.bin
ls -lh space-shuttle.bin space-shuttle.cas space-shuttle.wav \
       space-shuttle-basic.bin space-shuttle-basic.cas space-shuttle-basic.wav \
       space-shuttle-mono.bin space-shuttle-mono.cas space-shuttle-mono.wav \
       space-shuttle-mono-basic.bin space-shuttle-mono-basic.cas \
       space-shuttle-mono-basic.wav \
       space-shuttle-sg6.bin space-shuttle-sg6.cas space-shuttle-sg6.wav \
       space-shuttle-sg6-basic.bin space-shuttle-sg6-basic.cas \
       space-shuttle-sg6-basic.wav
