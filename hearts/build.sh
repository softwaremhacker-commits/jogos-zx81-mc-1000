#!/bin/sh
# Recompila o HEARTS MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o hearts src/hearts.c
cp hearts hearts.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o hearts-basic src/hearts.c
cp hearts-basic hearts-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o hearts-mono src/hearts.c
cp hearts-mono hearts-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o hearts-mono-basic src/hearts.c
cp hearts-mono-basic hearts-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o hearts-sg6 src/hearts.c
cp hearts-sg6 hearts-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o hearts-sg6-basic src/hearts.c
cp hearts-sg6-basic hearts-sg6-basic.bin
for f in hearts hearts-basic hearts-mono \
         hearts-mono-basic hearts-sg6 \
         hearts-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh hearts.bin hearts.cas hearts.wav \
       hearts-basic.bin hearts-basic.cas \
       hearts-basic.wav \
       hearts-mono.bin hearts-mono.cas \
       hearts-mono.wav \
       hearts-mono-basic.bin hearts-mono-basic.cas \
       hearts-mono-basic.wav \
       hearts-sg6.bin hearts-sg6.cas hearts-sg6.wav \
       hearts-sg6-basic.bin hearts-sg6-basic.cas \
       hearts-sg6-basic.wav
