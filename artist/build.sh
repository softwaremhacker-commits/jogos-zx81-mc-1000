#!/bin/sh
# Recompila o ARTIST MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o artist src/artist.c
cp artist artist.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o artist-basic src/artist.c
cp artist-basic artist-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o artist-mono src/artist.c
cp artist-mono artist-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o artist-mono-basic src/artist.c
cp artist-mono-basic artist-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o artist-sg6 src/artist.c
cp artist-sg6 artist-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o artist-sg6-basic src/artist.c
cp artist-sg6-basic artist-sg6-basic.bin
ls -lh artist.bin artist.cas artist.wav \
       artist-basic.bin artist-basic.cas artist-basic.wav \
       artist-mono.bin artist-mono.cas artist-mono.wav \
       artist-mono-basic.bin artist-mono-basic.cas \
       artist-mono-basic.wav \
       artist-sg6.bin artist-sg6.cas artist-sg6.wav \
       artist-sg6-basic.bin artist-sg6-basic.cas \
       artist-sg6-basic.wav
