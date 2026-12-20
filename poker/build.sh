#!/bin/sh
# Recompila o POKER MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o poker src/poker.c
cp poker poker.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o poker-basic src/poker.c
cp poker-basic poker-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o poker-mono src/poker.c
cp poker-mono poker-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o poker-mono-basic src/poker.c
cp poker-mono-basic poker-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o poker-sg6 src/poker.c
cp poker-sg6 poker-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o poker-sg6-basic src/poker.c
cp poker-sg6-basic poker-sg6-basic.bin
for f in poker poker-basic poker-mono \
         poker-mono-basic poker-sg6 \
         poker-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh poker.bin poker.cas poker.wav \
       poker-basic.bin poker-basic.cas \
       poker-basic.wav \
       poker-mono.bin poker-mono.cas \
       poker-mono.wav \
       poker-mono-basic.bin poker-mono-basic.cas \
       poker-mono-basic.wav \
       poker-sg6.bin poker-sg6.cas poker-sg6.wav \
       poker-sg6-basic.bin poker-sg6-basic.cas \
       poker-sg6-basic.wav
