#!/bin/sh
# Recompila o DICTATOR MC-1000 nas duas variantes (colorida CG6
# e fiel monocromatica RG6/HGR -DMONO), cada uma com a fita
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o dictator src/dictator.c
cp dictator dictator.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o dictator-basic src/dictator.c
cp dictator-basic dictator-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o dictator-mono src/dictator.c
cp dictator-mono dictator-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o dictator-mono-basic src/dictator.c
cp dictator-mono-basic dictator-mono-basic.bin
ls -lh dictator.bin dictator.cas dictator.wav \
       dictator-basic.bin dictator-basic.cas dictator-basic.wav \
       dictator-mono.bin dictator-mono.cas dictator-mono.wav \
       dictator-mono-basic.bin dictator-mono-basic.cas \
       dictator-mono-basic.wav
