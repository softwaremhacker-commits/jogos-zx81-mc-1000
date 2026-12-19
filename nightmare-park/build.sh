#!/bin/sh
# Recompila o NIGHTMARE PARK MC-1000 nas tres variantes
# (colorida CG6, fiel RG6/HGR -DMONO e blocos SG6 -DSG6),
# cada uma com a fita principal (TLOAD/gaming) e a
# alternativa (BASIC LOAD+RUN).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o nightmare-park src/nightmare-park.c
cp nightmare-park nightmare-park.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o nightmare-park-basic src/nightmare-park.c
cp nightmare-park-basic nightmare-park-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o nightmare-park-mono src/nightmare-park.c
cp nightmare-park-mono nightmare-park-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o nightmare-park-mono-basic src/nightmare-park.c
cp nightmare-park-mono-basic nightmare-park-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o nightmare-park-sg6 src/nightmare-park.c
cp nightmare-park-sg6 nightmare-park-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o nightmare-park-sg6-basic src/nightmare-park.c
cp nightmare-park-sg6-basic nightmare-park-sg6-basic.bin
ls -lh nightmare-park.bin nightmare-park.cas nightmare-park.wav \
       nightmare-park-basic.bin nightmare-park-basic.cas \
       nightmare-park-basic.wav \
       nightmare-park-mono.bin nightmare-park-mono.cas \
       nightmare-park-mono.wav \
       nightmare-park-mono-basic.bin nightmare-park-mono-basic.cas \
       nightmare-park-mono-basic.wav \
       nightmare-park-sg6.bin nightmare-park-sg6.cas \
       nightmare-park-sg6.wav \
       nightmare-park-sg6-basic.bin nightmare-park-sg6-basic.cas \
       nightmare-park-sg6-basic.wav
