#!/bin/sh
# Recompila o DAMPER MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o damper src/damper.c
cp damper damper.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o damper-basic src/damper.c
cp damper-basic damper-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o damper-mono src/damper.c
cp damper-mono damper-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o damper-mono-basic src/damper.c
cp damper-mono-basic damper-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o damper-sg6 src/damper.c
cp damper-sg6 damper-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o damper-sg6-basic src/damper.c
cp damper-sg6-basic damper-sg6-basic.bin
ls -lh damper.bin damper.cas damper.wav \
       damper-basic.bin damper-basic.cas damper-basic.wav \
       damper-mono.bin damper-mono.cas damper-mono.wav \
       damper-mono-basic.bin damper-mono-basic.cas \
       damper-mono-basic.wav \
       damper-sg6.bin damper-sg6.cas damper-sg6.wav \
       damper-sg6-basic.bin damper-sg6-basic.cas \
       damper-sg6-basic.wav
