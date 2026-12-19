#!/bin/sh
# Recompila o SORCERER'S CASTLE MC-1000 nas tres variantes
# (colorida CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica
# de blocos SG6 -DSG6), cada uma com a fita principal
# (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o sorcerers-castle src/sorcerers-castle.c
cp sorcerers-castle sorcerers-castle.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o sorcerers-castle-basic src/sorcerers-castle.c
cp sorcerers-castle-basic sorcerers-castle-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o sorcerers-castle-mono src/sorcerers-castle.c
cp sorcerers-castle-mono sorcerers-castle-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o sorcerers-castle-mono-basic src/sorcerers-castle.c
cp sorcerers-castle-mono-basic sorcerers-castle-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o sorcerers-castle-sg6 src/sorcerers-castle.c
cp sorcerers-castle-sg6 sorcerers-castle-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o sorcerers-castle-sg6-basic src/sorcerers-castle.c
cp sorcerers-castle-sg6-basic sorcerers-castle-sg6-basic.bin
ls -lh sorcerers-castle.bin sorcerers-castle.cas sorcerers-castle.wav \
       sorcerers-castle-basic.bin sorcerers-castle-basic.cas sorcerers-castle-basic.wav \
       sorcerers-castle-mono.bin sorcerers-castle-mono.cas sorcerers-castle-mono.wav \
       sorcerers-castle-mono-basic.bin sorcerers-castle-mono-basic.cas \
       sorcerers-castle-mono-basic.wav \
       sorcerers-castle-sg6.bin sorcerers-castle-sg6.cas sorcerers-castle-sg6.wav \
       sorcerers-castle-sg6-basic.bin sorcerers-castle-sg6-basic.cas \
       sorcerers-castle-sg6-basic.wav
