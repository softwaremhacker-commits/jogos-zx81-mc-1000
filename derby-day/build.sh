#!/bin/sh
# Recompila o DERBY DAY MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o derby-day src/derby-day.c
cp derby-day derby-day.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o derby-day-basic src/derby-day.c
cp derby-day-basic derby-day-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o derby-day-mono src/derby-day.c
cp derby-day-mono derby-day-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o derby-day-mono-basic src/derby-day.c
cp derby-day-mono-basic derby-day-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o derby-day-sg6 src/derby-day.c
cp derby-day-sg6 derby-day-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o derby-day-sg6-basic src/derby-day.c
cp derby-day-sg6-basic derby-day-sg6-basic.bin
for f in derby-day derby-day-basic derby-day-mono \
         derby-day-mono-basic derby-day-sg6 \
         derby-day-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh derby-day.bin derby-day.cas derby-day.wav \
       derby-day-basic.bin derby-day-basic.cas \
       derby-day-basic.wav \
       derby-day-mono.bin derby-day-mono.cas \
       derby-day-mono.wav \
       derby-day-mono-basic.bin derby-day-mono-basic.cas \
       derby-day-mono-basic.wav \
       derby-day-sg6.bin derby-day-sg6.cas derby-day-sg6.wav \
       derby-day-sg6-basic.bin derby-day-sg6-basic.cas \
       derby-day-sg6-basic.wav
