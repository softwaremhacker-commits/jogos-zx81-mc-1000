#!/bin/sh
# Recompila o MAZOGS MC-1000 nas tres versoes, cada uma em fita
# gaming (TLOAD) e fita BASIC (LOAD+RUN):
#   mazogs       colorida CG6 128x192/4 cores (pixel)
#   mazogs-sg6   fiel-colorida SG6 64x48 blocos (grade do ZX81)
#   mazogs-mono  fiel monocromatica RG6 256x192
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
for cand in ../../../../projects/freeway-mc1000/tools/z88dk \
            ../../../projects/freeway-mc1000/tools/z88dk \
            ../freeway-mc1000/tools/z88dk; do
    if [ -x "$cand/bin/zcc" ]; then
        Z88DK_HOME="$(cd "$cand" && pwd)"
        PATH="$Z88DK_HOME/bin:$PATH"
        ZCCCFG="$Z88DK_HOME/lib/config"
        export Z88DK_HOME PATH ZCCCFG
        break
    fi
done
for name in mazogs mazogs-sg6 mazogs-mono; do
    if [ ! -f "src/$name.c" ]; then
        echo "sem src/$name.c, pulando"
        continue
    fi
    zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o "$name" "src/$name.c"
    cp "$name" "$name.bin"
    zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o "$name-basic" "src/$name.c"
    cp "$name-basic" "$name-basic.bin"
done
ls -lh mazogs*.bin mazogs*.cas mazogs*.wav
