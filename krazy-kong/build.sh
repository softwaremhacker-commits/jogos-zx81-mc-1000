#!/bin/sh
# Recompila o KRAZY KONG MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o krazy-kong src/krazy-kong.c
cp krazy-kong krazy-kong.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o krazy-kong-basic src/krazy-kong.c
cp krazy-kong-basic krazy-kong-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o krazy-kong-mono src/krazy-kong.c
cp krazy-kong-mono krazy-kong-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o krazy-kong-mono-basic src/krazy-kong.c
cp krazy-kong-mono-basic krazy-kong-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o krazy-kong-sg6 src/krazy-kong.c
cp krazy-kong-sg6 krazy-kong-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o krazy-kong-sg6-basic src/krazy-kong.c
cp krazy-kong-sg6-basic krazy-kong-sg6-basic.bin
ls -lh krazy-kong.bin krazy-kong.cas krazy-kong.wav \
       krazy-kong-basic.bin krazy-kong-basic.cas krazy-kong-basic.wav \
       krazy-kong-mono.bin krazy-kong-mono.cas krazy-kong-mono.wav \
       krazy-kong-mono-basic.bin krazy-kong-mono-basic.cas \
       krazy-kong-mono-basic.wav \
       krazy-kong-sg6.bin krazy-kong-sg6.cas krazy-kong-sg6.wav \
       krazy-kong-sg6-basic.bin krazy-kong-sg6-basic.cas \
       krazy-kong-sg6-basic.wav
