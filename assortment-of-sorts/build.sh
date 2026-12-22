#!/bin/sh
# Recompila o assortment-of-sorts ZX81 MC-1000 nas tres variantes
# (colorida CG6, monocromatica fiel RG6/HGR -DMONO e
# semigrafica de blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
# Confere BSS < $4000 (limite 16 KB) nos seis builds.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
build_one() {
    out="$1"; shift
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/assortment-of-sorts.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one assortment-of-sorts -subtype=gaming
build_one assortment-of-sorts-basic
build_one assortment-of-sorts-mono -subtype=gaming -DMONO
build_one assortment-of-sorts-mono-basic -DMONO
build_one assortment-of-sorts-sg6 -subtype=gaming -DSG6
build_one assortment-of-sorts-sg6-basic -DSG6
ls -lh assortment-of-sorts.bin assortment-of-sorts.cas assortment-of-sorts.wav \
       assortment-of-sorts-basic.bin assortment-of-sorts-basic.cas assortment-of-sorts-basic.wav \
       assortment-of-sorts-mono.bin assortment-of-sorts-mono.cas assortment-of-sorts-mono.wav \
       assortment-of-sorts-mono-basic.bin assortment-of-sorts-mono-basic.cas \
       assortment-of-sorts-mono-basic.wav \
       assortment-of-sorts-sg6.bin assortment-of-sorts-sg6.cas assortment-of-sorts-sg6.wav \
       assortment-of-sorts-sg6-basic.bin assortment-of-sorts-sg6-basic.cas \
       assortment-of-sorts-sg6-basic.wav
