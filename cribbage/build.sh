#!/bin/sh
# Recompila o CRIBBAGE MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o cribbage src/cribbage.c
cp cribbage cribbage.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o cribbage-basic src/cribbage.c
cp cribbage-basic cribbage-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o cribbage-mono src/cribbage.c
cp cribbage-mono cribbage-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o cribbage-mono-basic src/cribbage.c
cp cribbage-mono-basic cribbage-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o cribbage-sg6 src/cribbage.c
cp cribbage-sg6 cribbage-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o cribbage-sg6-basic src/cribbage.c
cp cribbage-sg6-basic cribbage-sg6-basic.bin
for f in cribbage cribbage-basic cribbage-mono \
         cribbage-mono-basic cribbage-sg6 \
         cribbage-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh cribbage.bin cribbage.cas cribbage.wav \
       cribbage-basic.bin cribbage-basic.cas \
       cribbage-basic.wav \
       cribbage-mono.bin cribbage-mono.cas \
       cribbage-mono.wav \
       cribbage-mono-basic.bin cribbage-mono-basic.cas \
       cribbage-mono-basic.wav \
       cribbage-sg6.bin cribbage-sg6.cas cribbage-sg6.wav \
       cribbage-sg6-basic.bin cribbage-sg6-basic.cas \
       cribbage-sg6-basic.wav
