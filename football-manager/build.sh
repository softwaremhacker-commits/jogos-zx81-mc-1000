#!/bin/sh
# Recompila o FOOTBALL MANAGER MC-1000 nas duas variantes
# (colorida CG6 com cena de partida SG6 e fiel monocromatica
# RG6/HGR -DMONO), cada uma com a fita principal (TLOAD/gaming)
# e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o football-manager src/football-manager.c
cp football-manager football-manager.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o football-manager-basic src/football-manager.c
cp football-manager-basic football-manager-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o football-manager-mono src/football-manager.c
cp football-manager-mono football-manager-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o football-manager-mono-basic src/football-manager.c
cp football-manager-mono-basic football-manager-mono-basic.bin
ls -lh football-manager.bin football-manager.cas football-manager.wav \
       football-manager-basic.bin football-manager-basic.cas \
       football-manager-basic.wav \
       football-manager-mono.bin football-manager-mono.cas \
       football-manager-mono.wav \
       football-manager-mono-basic.bin football-manager-mono-basic.cas \
       football-manager-mono-basic.wav
