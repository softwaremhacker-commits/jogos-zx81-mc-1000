#!/bin/sh
# Recompila o KONGS REVENGE MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o kongs-revenge src/kongs-revenge.c
cp kongs-revenge kongs-revenge.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o kongs-revenge-basic src/kongs-revenge.c
cp kongs-revenge-basic kongs-revenge-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o kongs-revenge-mono src/kongs-revenge.c
cp kongs-revenge-mono kongs-revenge-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o kongs-revenge-mono-basic src/kongs-revenge.c
cp kongs-revenge-mono-basic kongs-revenge-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o kongs-revenge-sg6 src/kongs-revenge.c
cp kongs-revenge-sg6 kongs-revenge-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o kongs-revenge-sg6-basic src/kongs-revenge.c
cp kongs-revenge-sg6-basic kongs-revenge-sg6-basic.bin
ls -lh kongs-revenge.bin kongs-revenge.cas kongs-revenge.wav \
       kongs-revenge-basic.bin kongs-revenge-basic.cas kongs-revenge-basic.wav \
       kongs-revenge-mono.bin kongs-revenge-mono.cas kongs-revenge-mono.wav \
       kongs-revenge-mono-basic.bin kongs-revenge-mono-basic.cas \
       kongs-revenge-mono-basic.wav \
       kongs-revenge-sg6.bin kongs-revenge-sg6.cas kongs-revenge-sg6.wav \
       kongs-revenge-sg6-basic.bin kongs-revenge-sg6-basic.cas \
       kongs-revenge-sg6-basic.wav
