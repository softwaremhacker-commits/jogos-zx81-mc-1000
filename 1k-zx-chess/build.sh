#!/bin/sh
# Recompila o 1K ZX CHESS MC-1000 nas tres variantes (colorida
# CG6, fiel monocromatica RG6/HGR -DMONO e fiel-colorida de
# blocos SG6 -DSG6), cada uma com a fita principal (TLOAD/
# gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o 1k-zx-chess src/1k-zx-chess.c
cp 1k-zx-chess 1k-zx-chess.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o 1k-zx-chess-basic src/1k-zx-chess.c
cp 1k-zx-chess-basic 1k-zx-chess-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o 1k-zx-chess-mono src/1k-zx-chess.c
cp 1k-zx-chess-mono 1k-zx-chess-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o 1k-zx-chess-mono-basic src/1k-zx-chess.c
cp 1k-zx-chess-mono-basic 1k-zx-chess-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o 1k-zx-chess-sg6 src/1k-zx-chess.c
cp 1k-zx-chess-sg6 1k-zx-chess-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o 1k-zx-chess-sg6-basic src/1k-zx-chess.c
cp 1k-zx-chess-sg6-basic 1k-zx-chess-sg6-basic.bin
ls -lh 1k-zx-chess.bin 1k-zx-chess.cas 1k-zx-chess.wav \
       1k-zx-chess-basic.bin 1k-zx-chess-basic.cas 1k-zx-chess-basic.wav \
       1k-zx-chess-mono.bin 1k-zx-chess-mono.cas 1k-zx-chess-mono.wav \
       1k-zx-chess-mono-basic.bin 1k-zx-chess-mono-basic.cas \
       1k-zx-chess-mono-basic.wav \
       1k-zx-chess-sg6.bin 1k-zx-chess-sg6.cas 1k-zx-chess-sg6.wav \
       1k-zx-chess-sg6-basic.bin 1k-zx-chess-sg6-basic.cas \
       1k-zx-chess-sg6-basic.wav
