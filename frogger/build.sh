#!/bin/sh
# Recompila o FROGGER MC-1000 nas tres variantes (paralela
# colorida CG6, fiel monocromatica RG6/HGR -DMONO e
# fiel-colorida de blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o
# do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o frogger src/frogger.c
cp frogger frogger.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o frogger-basic src/frogger.c
cp frogger-basic frogger-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o frogger-mono src/frogger.c
cp frogger-mono frogger-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o frogger-mono-basic src/frogger.c
cp frogger-mono-basic frogger-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o frogger-sg6 src/frogger.c
cp frogger-sg6 frogger-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o frogger-sg6-basic src/frogger.c
cp frogger-sg6-basic frogger-sg6-basic.bin
ls -lh frogger.bin frogger.cas frogger.wav \
       frogger-basic.bin frogger-basic.cas frogger-basic.wav \
       frogger-mono.bin frogger-mono.cas frogger-mono.wav \
       frogger-mono-basic.bin frogger-mono-basic.cas \
       frogger-mono-basic.wav \
       frogger-sg6.bin frogger-sg6.cas frogger-sg6.wav \
       frogger-sg6-basic.bin frogger-sg6-basic.cas \
       frogger-sg6-basic.wav
