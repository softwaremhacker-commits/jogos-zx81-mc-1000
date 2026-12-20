#!/bin/sh
# Recompila o CONNECT FOUR MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o connect-four src/connect-four.c
cp connect-four connect-four.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o connect-four-basic src/connect-four.c
cp connect-four-basic connect-four-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o connect-four-mono src/connect-four.c
cp connect-four-mono connect-four-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o connect-four-mono-basic src/connect-four.c
cp connect-four-mono-basic connect-four-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o connect-four-sg6 src/connect-four.c
cp connect-four-sg6 connect-four-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o connect-four-sg6-basic src/connect-four.c
cp connect-four-sg6-basic connect-four-sg6-basic.bin
for f in connect-four connect-four-basic connect-four-mono \
         connect-four-mono-basic connect-four-sg6 \
         connect-four-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh connect-four.bin connect-four.cas connect-four.wav \
       connect-four-basic.bin connect-four-basic.cas \
       connect-four-basic.wav \
       connect-four-mono.bin connect-four-mono.cas \
       connect-four-mono.wav \
       connect-four-mono-basic.bin connect-four-mono-basic.cas \
       connect-four-mono-basic.wav \
       connect-four-sg6.bin connect-four-sg6.cas connect-four-sg6.wav \
       connect-four-sg6-basic.bin connect-four-sg6-basic.cas \
       connect-four-sg6-basic.wav
