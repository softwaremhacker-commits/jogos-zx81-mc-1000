#!/bin/sh
# Recompila o SOLITAIRE MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o solitaire src/solitaire.c
cp solitaire solitaire.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o solitaire-basic src/solitaire.c
cp solitaire-basic solitaire-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o solitaire-mono src/solitaire.c
cp solitaire-mono solitaire-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o solitaire-mono-basic src/solitaire.c
cp solitaire-mono-basic solitaire-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o solitaire-sg6 src/solitaire.c
cp solitaire-sg6 solitaire-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o solitaire-sg6-basic src/solitaire.c
cp solitaire-sg6-basic solitaire-sg6-basic.bin
for f in solitaire solitaire-basic solitaire-mono \
         solitaire-mono-basic solitaire-sg6 \
         solitaire-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh solitaire.bin solitaire.cas solitaire.wav \
       solitaire-basic.bin solitaire-basic.cas \
       solitaire-basic.wav \
       solitaire-mono.bin solitaire-mono.cas \
       solitaire-mono.wav \
       solitaire-mono-basic.bin solitaire-mono-basic.cas \
       solitaire-mono-basic.wav \
       solitaire-sg6.bin solitaire-sg6.cas solitaire-sg6.wav \
       solitaire-sg6-basic.bin solitaire-sg6-basic.cas \
       solitaire-sg6-basic.wav
