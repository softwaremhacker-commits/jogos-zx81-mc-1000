#!/bin/sh
# Recompila o SNAKES AND LADDERS MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o snakes-and-ladders src/snakes-and-ladders.c
cp snakes-and-ladders snakes-and-ladders.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o snakes-and-ladders-basic src/snakes-and-ladders.c
cp snakes-and-ladders-basic snakes-and-ladders-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o snakes-and-ladders-mono src/snakes-and-ladders.c
cp snakes-and-ladders-mono snakes-and-ladders-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o snakes-and-ladders-mono-basic src/snakes-and-ladders.c
cp snakes-and-ladders-mono-basic snakes-and-ladders-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o snakes-and-ladders-sg6 src/snakes-and-ladders.c
cp snakes-and-ladders-sg6 snakes-and-ladders-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o snakes-and-ladders-sg6-basic src/snakes-and-ladders.c
cp snakes-and-ladders-sg6-basic snakes-and-ladders-sg6-basic.bin
for f in snakes-and-ladders snakes-and-ladders-basic snakes-and-ladders-mono \
         snakes-and-ladders-mono-basic snakes-and-ladders-sg6 \
         snakes-and-ladders-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh snakes-and-ladders.bin snakes-and-ladders.cas snakes-and-ladders.wav \
       snakes-and-ladders-basic.bin snakes-and-ladders-basic.cas \
       snakes-and-ladders-basic.wav \
       snakes-and-ladders-mono.bin snakes-and-ladders-mono.cas \
       snakes-and-ladders-mono.wav \
       snakes-and-ladders-mono-basic.bin snakes-and-ladders-mono-basic.cas \
       snakes-and-ladders-mono-basic.wav \
       snakes-and-ladders-sg6.bin snakes-and-ladders-sg6.cas snakes-and-ladders-sg6.wav \
       snakes-and-ladders-sg6-basic.bin snakes-and-ladders-sg6-basic.cas \
       snakes-and-ladders-sg6-basic.wav
