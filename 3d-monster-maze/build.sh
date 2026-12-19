#!/bin/sh
# Recompila o 3D MONSTER MAZE MC-1000 nas duas variantes:
# fiel RG6 monocromatica e paralela CG6 colorida, cada uma
# em TLOAD (-subtype=gaming) e BASIC (LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o 3d-monster-maze src/3d-monster-maze.c
cp 3d-monster-maze 3d-monster-maze.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o 3d-monster-maze-basic src/3d-monster-maze.c
cp 3d-monster-maze-basic 3d-monster-maze-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DCOLOR_CG6 -Cz--audio -Cz--fast -o 3d-monster-maze-color src/3d-monster-maze.c
cp 3d-monster-maze-color 3d-monster-maze-color.bin
zcc +mc1000 -create-app -m -O3 -DCOLOR_CG6 -Cz--audio -Cz--fast -o 3d-monster-maze-color-basic src/3d-monster-maze.c
cp 3d-monster-maze-color-basic 3d-monster-maze-color-basic.bin
ls -lh 3d-monster-maze.bin 3d-monster-maze.cas 3d-monster-maze.wav \
       3d-monster-maze-basic.bin 3d-monster-maze-basic.cas 3d-monster-maze-basic.wav \
       3d-monster-maze-color.bin 3d-monster-maze-color.cas 3d-monster-maze-color.wav \
       3d-monster-maze-color-basic.bin 3d-monster-maze-color-basic.cas 3d-monster-maze-color-basic.wav
