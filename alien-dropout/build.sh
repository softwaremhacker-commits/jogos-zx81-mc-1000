#!/bin/sh
# Recompila o ALIEN DROPOUT MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o alien-dropout src/alien-dropout.c
cp alien-dropout alien-dropout.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o alien-dropout-basic src/alien-dropout.c
cp alien-dropout-basic alien-dropout-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o alien-dropout-mono src/alien-dropout.c
cp alien-dropout-mono alien-dropout-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o alien-dropout-mono-basic src/alien-dropout.c
cp alien-dropout-mono-basic alien-dropout-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o alien-dropout-sg6 src/alien-dropout.c
cp alien-dropout-sg6 alien-dropout-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o alien-dropout-sg6-basic src/alien-dropout.c
cp alien-dropout-sg6-basic alien-dropout-sg6-basic.bin
ls -lh alien-dropout.bin alien-dropout.cas alien-dropout.wav \
       alien-dropout-basic.bin alien-dropout-basic.cas alien-dropout-basic.wav \
       alien-dropout-mono.bin alien-dropout-mono.cas alien-dropout-mono.wav \
       alien-dropout-mono-basic.bin alien-dropout-mono-basic.cas \
       alien-dropout-mono-basic.wav \
       alien-dropout-sg6.bin alien-dropout-sg6.cas alien-dropout-sg6.wav \
       alien-dropout-sg6-basic.bin alien-dropout-sg6-basic.cas \
       alien-dropout-sg6-basic.wav
