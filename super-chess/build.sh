#!/bin/sh
# Recompila o SUPER CHESS MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o super-chess src/super-chess.c
cp super-chess super-chess.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o super-chess-basic src/super-chess.c
cp super-chess-basic super-chess-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o super-chess-mono src/super-chess.c
cp super-chess-mono super-chess-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o super-chess-mono-basic src/super-chess.c
cp super-chess-mono-basic super-chess-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o super-chess-sg6 src/super-chess.c
cp super-chess-sg6 super-chess-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o super-chess-sg6-basic src/super-chess.c
cp super-chess-sg6-basic super-chess-sg6-basic.bin
ls -lh super-chess.bin super-chess.cas super-chess.wav \
       super-chess-basic.bin super-chess-basic.cas super-chess-basic.wav \
       super-chess-mono.bin super-chess-mono.cas super-chess-mono.wav \
       super-chess-mono-basic.bin super-chess-mono-basic.cas \
       super-chess-mono-basic.wav \
       super-chess-sg6.bin super-chess-sg6.cas super-chess-sg6.wav \
       super-chess-sg6-basic.bin super-chess-sg6-basic.cas \
       super-chess-sg6-basic.wav
