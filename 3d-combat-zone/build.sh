#!/bin/sh
# Recompila o 3D COMBAT ZONE MC-1000 nas duas versoes (fiel
# monocromatica RG6 e paralela colorida CG6), cada uma
# TLOAD (-subtype=gaming) e BASIC (LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao
# o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
for modo in rg6 cg6; do
    if [ "$modo" = rg6 ]; then DEF=-DVIDEO_RG6=1; else DEF=-DVIDEO_RG6=0; fi
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o 3d-combat-zone-$modo src/3d-combat-zone.c
    cp 3d-combat-zone-$modo 3d-combat-zone-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o 3d-combat-zone-$modo-basic src/3d-combat-zone.c
    cp 3d-combat-zone-$modo-basic 3d-combat-zone-$modo-basic.bin
done
ls -lh 3d-combat-zone-rg6.bin 3d-combat-zone-rg6.cas 3d-combat-zone-rg6.wav \
       3d-combat-zone-rg6-basic.bin 3d-combat-zone-rg6-basic.cas 3d-combat-zone-rg6-basic.wav \
       3d-combat-zone-cg6.bin 3d-combat-zone-cg6.cas 3d-combat-zone-cg6.wav \
       3d-combat-zone-cg6-basic.bin 3d-combat-zone-cg6-basic.cas 3d-combat-zone-cg6-basic.wav
