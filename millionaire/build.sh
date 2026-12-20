#!/bin/sh
# Recompila o MILLIONAIRE MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o millionaire src/millionaire.c
cp millionaire millionaire.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o millionaire-basic src/millionaire.c
cp millionaire-basic millionaire-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o millionaire-rg6 src/millionaire.c
cp millionaire-rg6 millionaire-rg6.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o millionaire-rg6-basic src/millionaire.c
cp millionaire-rg6-basic millionaire-rg6-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o millionaire-sg6 src/millionaire.c
cp millionaire-sg6 millionaire-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o millionaire-sg6-basic src/millionaire.c
cp millionaire-sg6-basic millionaire-sg6-basic.bin
for f in millionaire millionaire-basic millionaire-rg6 \
         millionaire-rg6-basic millionaire-sg6 \
         millionaire-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh millionaire.bin millionaire.cas millionaire.wav \
       millionaire-basic.bin millionaire-basic.cas \
       millionaire-basic.wav \
       millionaire-rg6.bin millionaire-rg6.cas \
       millionaire-rg6.wav \
       millionaire-rg6-basic.bin millionaire-rg6-basic.cas \
       millionaire-rg6-basic.wav \
       millionaire-sg6.bin millionaire-sg6.cas millionaire-sg6.wav \
       millionaire-sg6-basic.bin millionaire-sg6-basic.cas \
       millionaire-sg6-basic.wav
