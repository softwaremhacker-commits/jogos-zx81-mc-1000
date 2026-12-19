#!/bin/sh
# Recompila o BLACK CRYSTAL MC-1000 nas duas variantes (colorida
# CG6 e fiel monocromatica RG6/HGR -DMONO), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o black-crystal src/black-crystal.c
cp black-crystal black-crystal.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o black-crystal-basic src/black-crystal.c
cp black-crystal-basic black-crystal-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o black-crystal-mono src/black-crystal.c
cp black-crystal-mono black-crystal-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o black-crystal-mono-basic src/black-crystal.c
cp black-crystal-mono-basic black-crystal-mono-basic.bin
ls -lh black-crystal.bin black-crystal.cas black-crystal.wav \
       black-crystal-basic.bin black-crystal-basic.cas black-crystal-basic.wav \
       black-crystal-mono.bin black-crystal-mono.cas black-crystal-mono.wav \
       black-crystal-mono-basic.bin black-crystal-mono-basic.cas \
       black-crystal-mono-basic.wav
grep "__BSS_END_head" black-crystal.map black-crystal-basic.map black-crystal-mono.map black-crystal-mono-basic.map || true
