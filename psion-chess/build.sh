#!/bin/sh
# Recompila o CHESS (PSION) MC-1000 nas tres variantes
# (colorida CG6, monocromatica fiel RG6/HGR -DMONO e
# semigrafica de blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC
# LOAD+RUN), WAV+CAS com -Cz--fast. Confere o limite
# duro de 16 KB: fim do BSS abaixo de $4000 nas seis.
# Usa o z88dk local do projeto do Freeway se existir,
# senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o psion-chess src/psion-chess.c
cp psion-chess psion-chess.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o psion-chess-basic src/psion-chess.c
cp psion-chess-basic psion-chess-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o psion-chess-mono src/psion-chess.c
cp psion-chess-mono psion-chess-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o psion-chess-mono-basic src/psion-chess.c
cp psion-chess-mono-basic psion-chess-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o psion-chess-sg6 src/psion-chess.c
cp psion-chess-sg6 psion-chess-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o psion-chess-sg6-basic src/psion-chess.c
cp psion-chess-sg6-basic psion-chess-sg6-basic.bin
for f in psion-chess psion-chess-basic psion-chess-mono \
         psion-chess-mono-basic psion-chess-sg6 \
         psion-chess-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh psion-chess.bin psion-chess.cas psion-chess.wav \
       psion-chess-basic.bin psion-chess-basic.cas \
       psion-chess-basic.wav \
       psion-chess-mono.bin psion-chess-mono.cas \
       psion-chess-mono.wav \
       psion-chess-mono-basic.bin psion-chess-mono-basic.cas \
       psion-chess-mono-basic.wav \
       psion-chess-sg6.bin psion-chess-sg6.cas psion-chess-sg6.wav \
       psion-chess-sg6-basic.bin psion-chess-sg6-basic.cas \
       psion-chess-sg6-basic.wav
