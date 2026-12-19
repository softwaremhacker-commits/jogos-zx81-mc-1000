#!/bin/sh
# Recompila o REVERSI MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o reversi src/reversi.c
cp reversi reversi.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o reversi-basic src/reversi.c
cp reversi-basic reversi-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o reversi-mono src/reversi.c
cp reversi-mono reversi-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o reversi-mono-basic src/reversi.c
cp reversi-mono-basic reversi-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o reversi-sg6 src/reversi.c
cp reversi-sg6 reversi-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o reversi-sg6-basic src/reversi.c
cp reversi-sg6-basic reversi-sg6-basic.bin
ls -lh reversi.bin reversi.cas reversi.wav \
       reversi-basic.bin reversi-basic.cas reversi-basic.wav \
       reversi-mono.bin reversi-mono.cas reversi-mono.wav \
       reversi-mono-basic.bin reversi-mono-basic.cas \
       reversi-mono-basic.wav \
       reversi-sg6.bin reversi-sg6.cas reversi-sg6.wav \
       reversi-sg6-basic.bin reversi-sg6-basic.cas \
       reversi-sg6-basic.wav
