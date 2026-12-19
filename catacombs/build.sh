#!/bin/sh
# Recompila o CATACOMBS MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o catacombs src/catacombs.c
cp catacombs catacombs.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o catacombs-basic src/catacombs.c
cp catacombs-basic catacombs-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o catacombs-mono src/catacombs.c
cp catacombs-mono catacombs-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o catacombs-mono-basic src/catacombs.c
cp catacombs-mono-basic catacombs-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o catacombs-sg6 src/catacombs.c
cp catacombs-sg6 catacombs-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o catacombs-sg6-basic src/catacombs.c
cp catacombs-sg6-basic catacombs-sg6-basic.bin
ls -lh catacombs.bin catacombs.cas catacombs.wav \
       catacombs-basic.bin catacombs-basic.cas catacombs-basic.wav \
       catacombs-mono.bin catacombs-mono.cas catacombs-mono.wav \
       catacombs-mono-basic.bin catacombs-mono-basic.cas \
       catacombs-mono-basic.wav \
       catacombs-sg6.bin catacombs-sg6.cas catacombs-sg6.wav \
       catacombs-sg6-basic.bin catacombs-sg6-basic.cas \
       catacombs-sg6-basic.wav
