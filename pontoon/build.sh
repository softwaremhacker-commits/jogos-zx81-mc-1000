#!/bin/sh
# Recompila o PONTOON MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o pontoon src/pontoon.c
cp pontoon pontoon.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o pontoon-basic src/pontoon.c
cp pontoon-basic pontoon-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pontoon-mono src/pontoon.c
cp pontoon-mono pontoon-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pontoon-mono-basic src/pontoon.c
cp pontoon-mono-basic pontoon-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pontoon-sg6 src/pontoon.c
cp pontoon-sg6 pontoon-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pontoon-sg6-basic src/pontoon.c
cp pontoon-sg6-basic pontoon-sg6-basic.bin
for f in pontoon pontoon-basic pontoon-mono \
         pontoon-mono-basic pontoon-sg6 \
         pontoon-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh pontoon.bin pontoon.cas pontoon.wav \
       pontoon-basic.bin pontoon-basic.cas \
       pontoon-basic.wav \
       pontoon-mono.bin pontoon-mono.cas \
       pontoon-mono.wav \
       pontoon-mono-basic.bin pontoon-mono-basic.cas \
       pontoon-mono-basic.wav \
       pontoon-sg6.bin pontoon-sg6.cas pontoon-sg6.wav \
       pontoon-sg6-basic.bin pontoon-sg6-basic.cas \
       pontoon-sg6-basic.wav
