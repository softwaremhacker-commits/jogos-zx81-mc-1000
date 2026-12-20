#!/bin/sh
# Recompila o DOMINOES MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o dominoes src/dominoes.c
cp dominoes dominoes.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o dominoes-basic src/dominoes.c
cp dominoes-basic dominoes-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o dominoes-mono src/dominoes.c
cp dominoes-mono dominoes-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o dominoes-mono-basic src/dominoes.c
cp dominoes-mono-basic dominoes-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o dominoes-sg6 src/dominoes.c
cp dominoes-sg6 dominoes-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o dominoes-sg6-basic src/dominoes.c
cp dominoes-sg6-basic dominoes-sg6-basic.bin
for f in dominoes dominoes-basic dominoes-mono \
         dominoes-mono-basic dominoes-sg6 \
         dominoes-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh dominoes.bin dominoes.cas dominoes.wav \
       dominoes-basic.bin dominoes-basic.cas \
       dominoes-basic.wav \
       dominoes-mono.bin dominoes-mono.cas \
       dominoes-mono.wav \
       dominoes-mono-basic.bin dominoes-mono-basic.cas \
       dominoes-mono-basic.wav \
       dominoes-sg6.bin dominoes-sg6.cas dominoes-sg6.wav \
       dominoes-sg6-basic.bin dominoes-sg6-basic.cas \
       dominoes-sg6-basic.wav
