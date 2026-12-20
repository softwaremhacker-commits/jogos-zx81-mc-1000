#!/bin/sh
# Recompila o LUDO MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o ludo src/ludo.c
cp ludo ludo.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o ludo-basic src/ludo.c
cp ludo-basic ludo-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o ludo-mono src/ludo.c
cp ludo-mono ludo-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o ludo-mono-basic src/ludo.c
cp ludo-mono-basic ludo-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o ludo-sg6 src/ludo.c
cp ludo-sg6 ludo-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o ludo-sg6-basic src/ludo.c
cp ludo-sg6-basic ludo-sg6-basic.bin
for f in ludo ludo-basic ludo-mono \
         ludo-mono-basic ludo-sg6 \
         ludo-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh ludo.bin ludo.cas ludo.wav \
       ludo-basic.bin ludo-basic.cas \
       ludo-basic.wav \
       ludo-mono.bin ludo-mono.cas \
       ludo-mono.wav \
       ludo-mono-basic.bin ludo-mono-basic.cas \
       ludo-mono-basic.wav \
       ludo-sg6.bin ludo-sg6.cas ludo-sg6.wav \
       ludo-sg6-basic.bin ludo-sg6-basic.cas \
       ludo-sg6-basic.wav
