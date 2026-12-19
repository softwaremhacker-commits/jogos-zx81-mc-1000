#!/bin/sh
# Recompila o CENTIPEDE MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o centipede src/centipede.c
cp centipede centipede.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o centipede-basic src/centipede.c
cp centipede-basic centipede-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o centipede-mono src/centipede.c
cp centipede-mono centipede-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o centipede-mono-basic src/centipede.c
cp centipede-mono-basic centipede-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o centipede-sg6 src/centipede.c
cp centipede-sg6 centipede-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o centipede-sg6-basic src/centipede.c
cp centipede-sg6-basic centipede-sg6-basic.bin
ls -lh centipede.bin centipede.cas centipede.wav \
       centipede-basic.bin centipede-basic.cas centipede-basic.wav \
       centipede-mono.bin centipede-mono.cas centipede-mono.wav \
       centipede-mono-basic.bin centipede-mono-basic.cas \
       centipede-mono-basic.wav \
       centipede-sg6.bin centipede-sg6.cas centipede-sg6.wav \
       centipede-sg6-basic.bin centipede-sg6-basic.cas \
       centipede-sg6-basic.wav
