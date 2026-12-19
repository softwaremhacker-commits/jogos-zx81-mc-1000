#!/bin/sh
# Recompila o SPACE RAIDERS MC-1000 nas tres versoes (fiel
# monocromatica RG6, paralela colorida CG6 e fiel-colorida
# SG6 de blocos), cada uma TLOAD (modo de jogo) e BASIC
# LOAD+RUN. Usa o z88dk local do projeto do Freeway se
# existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x ../../../../projects/freeway-mc1000/tools/z88dk/bin/zcc ]; then
    Z88DK_HOME="$PWD/../../../../projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
(cd src && python3 gen_sprites.py)
for modo in rg6 cg6 sg6; do
    case "$modo" in
        cg6) DEF=-DVIDEO_MODE=0 ;;
        rg6) DEF=-DVIDEO_MODE=1 ;;
        sg6) DEF=-DVIDEO_MODE=2 ;;
    esac
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o space-raiders-$modo src/space-raiders.c
    cp space-raiders-$modo space-raiders-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o space-raiders-$modo-basic src/space-raiders.c
    cp space-raiders-$modo-basic space-raiders-$modo-basic.bin
done
ls -lh space-raiders-rg6.bin space-raiders-rg6.cas space-raiders-rg6.wav \
       space-raiders-rg6-basic.bin space-raiders-rg6-basic.cas space-raiders-rg6-basic.wav \
       space-raiders-cg6.bin space-raiders-cg6.cas space-raiders-cg6.wav \
       space-raiders-cg6-basic.bin space-raiders-cg6-basic.cas space-raiders-cg6-basic.wav \
       space-raiders-sg6.bin space-raiders-sg6.cas space-raiders-sg6.wav \
       space-raiders-sg6-basic.bin space-raiders-sg6-basic.cas space-raiders-sg6-basic.wav
