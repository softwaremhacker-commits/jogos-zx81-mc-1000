#!/bin/sh
# Recompila o QS DEFENDA MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o qs-defenda src/qs-defenda.c
cp qs-defenda qs-defenda.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o qs-defenda-basic src/qs-defenda.c
cp qs-defenda-basic qs-defenda-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o qs-defenda-mono src/qs-defenda.c
cp qs-defenda-mono qs-defenda-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o qs-defenda-mono-basic src/qs-defenda.c
cp qs-defenda-mono-basic qs-defenda-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o qs-defenda-sg6 src/qs-defenda.c
cp qs-defenda-sg6 qs-defenda-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o qs-defenda-sg6-basic src/qs-defenda.c
cp qs-defenda-sg6-basic qs-defenda-sg6-basic.bin
ls -lh qs-defenda.bin qs-defenda.cas qs-defenda.wav \
       qs-defenda-basic.bin qs-defenda-basic.cas qs-defenda-basic.wav \
       qs-defenda-mono.bin qs-defenda-mono.cas qs-defenda-mono.wav \
       qs-defenda-mono-basic.bin qs-defenda-mono-basic.cas \
       qs-defenda-mono-basic.wav \
       qs-defenda-sg6.bin qs-defenda-sg6.cas qs-defenda-sg6.wav \
       qs-defenda-sg6-basic.bin qs-defenda-sg6-basic.cas \
       qs-defenda-sg6-basic.wav
