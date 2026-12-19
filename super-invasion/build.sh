#!/bin/sh
# Recompila o SUPER-INVASION MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o super-invasion src/super-invasion.c
cp super-invasion super-invasion.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o super-invasion-basic src/super-invasion.c
cp super-invasion-basic super-invasion-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o super-invasion-mono src/super-invasion.c
cp super-invasion-mono super-invasion-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o super-invasion-mono-basic src/super-invasion.c
cp super-invasion-mono-basic super-invasion-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o super-invasion-sg6 src/super-invasion.c
cp super-invasion-sg6 super-invasion-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o super-invasion-sg6-basic src/super-invasion.c
cp super-invasion-sg6-basic super-invasion-sg6-basic.bin
ls -lh super-invasion.bin super-invasion.cas super-invasion.wav \
       super-invasion-basic.bin super-invasion-basic.cas super-invasion-basic.wav \
       super-invasion-mono.bin super-invasion-mono.cas super-invasion-mono.wav \
       super-invasion-mono-basic.bin super-invasion-mono-basic.cas \
       super-invasion-mono-basic.wav \
       super-invasion-sg6.bin super-invasion-sg6.cas super-invasion-sg6.wav \
       super-invasion-sg6-basic.bin super-invasion-sg6-basic.cas \
       super-invasion-sg6-basic.wav
