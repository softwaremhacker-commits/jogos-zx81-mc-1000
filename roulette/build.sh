#!/bin/sh
# Recompila o ROULETTE MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o roulette src/roulette.c
cp roulette roulette.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o roulette-basic src/roulette.c
cp roulette-basic roulette-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o roulette-mono src/roulette.c
cp roulette-mono roulette-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o roulette-mono-basic src/roulette.c
cp roulette-mono-basic roulette-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o roulette-sg6 src/roulette.c
cp roulette-sg6 roulette-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o roulette-sg6-basic src/roulette.c
cp roulette-sg6-basic roulette-sg6-basic.bin
for f in roulette roulette-basic roulette-mono \
         roulette-mono-basic roulette-sg6 \
         roulette-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh roulette.bin roulette.cas roulette.wav \
       roulette-basic.bin roulette-basic.cas \
       roulette-basic.wav \
       roulette-mono.bin roulette-mono.cas \
       roulette-mono.wav \
       roulette-mono-basic.bin roulette-mono-basic.cas \
       roulette-mono-basic.wav \
       roulette-sg6.bin roulette-sg6.cas roulette-sg6.wav \
       roulette-sg6-basic.bin roulette-sg6-basic.cas \
       roulette-sg6-basic.wav
