#!/bin/sh
# Recompila o AVENTURAS NA SELVA MC-1000 nas duas variantes
# (colorida CG6 e fiel monocromatica RG6/HGR -DMONO), cada uma
# com a fita principal (TLOAD/gaming) e a alternativa (BASIC
# LOAD+RUN). Usa o z88dk local do projeto do Freeway se existir,
# senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o aventuras-na-selva src/aventuras-na-selva.c
cp aventuras-na-selva aventuras-na-selva.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o aventuras-na-selva-basic src/aventuras-na-selva.c
cp aventuras-na-selva-basic aventuras-na-selva-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o aventuras-na-selva-mono src/aventuras-na-selva.c
cp aventuras-na-selva-mono aventuras-na-selva-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o aventuras-na-selva-mono-basic src/aventuras-na-selva.c
cp aventuras-na-selva-mono-basic aventuras-na-selva-mono-basic.bin
ls -lh aventuras-na-selva.bin aventuras-na-selva.cas aventuras-na-selva.wav \
       aventuras-na-selva-basic.bin aventuras-na-selva-basic.cas aventuras-na-selva-basic.wav \
       aventuras-na-selva-mono.bin aventuras-na-selva-mono.cas aventuras-na-selva-mono.wav \
       aventuras-na-selva-mono-basic.bin aventuras-na-selva-mono-basic.cas \
       aventuras-na-selva-mono-basic.wav
