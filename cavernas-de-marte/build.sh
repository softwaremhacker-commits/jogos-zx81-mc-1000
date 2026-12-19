#!/bin/sh
# Recompila o CAVERNAS DE MARTE MC-1000 nas duas variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o cavernas-de-marte src/cavernas-de-marte.c
cp cavernas-de-marte cavernas-de-marte.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o cavernas-de-marte-basic src/cavernas-de-marte.c
cp cavernas-de-marte-basic cavernas-de-marte-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o cavernas-de-marte-mono src/cavernas-de-marte.c
cp cavernas-de-marte-mono cavernas-de-marte-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o cavernas-de-marte-mono-basic src/cavernas-de-marte.c
cp cavernas-de-marte-mono-basic cavernas-de-marte-mono-basic.bin
ls -lh cavernas-de-marte.bin cavernas-de-marte.cas cavernas-de-marte.wav \
       cavernas-de-marte-basic.bin cavernas-de-marte-basic.cas cavernas-de-marte-basic.wav \
       cavernas-de-marte-mono.bin cavernas-de-marte-mono.cas cavernas-de-marte-mono.wav \
       cavernas-de-marte-mono-basic.bin cavernas-de-marte-mono-basic.cas \
       cavernas-de-marte-mono-basic.wav
grep __BSS_END_head cavernas-de-marte.map cavernas-de-marte-basic.map \
     cavernas-de-marte-mono.map cavernas-de-marte-mono-basic.map
