#!/bin/sh
# Recompila o THE VALLEY MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/the-valley.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one the-valley -subtype=gaming
build_one the-valley-basic
build_one the-valley-mono -subtype=gaming -DMONO
build_one the-valley-mono-basic -DMONO
build_one the-valley-sg6 -subtype=gaming -DSG6
build_one the-valley-sg6-basic -DSG6
ls -lh the-valley.bin the-valley.cas the-valley.wav \
       the-valley-basic.bin the-valley-basic.cas the-valley-basic.wav \
       the-valley-mono.bin the-valley-mono.cas the-valley-mono.wav \
       the-valley-mono-basic.bin the-valley-mono-basic.cas \
       the-valley-mono-basic.wav \
       the-valley-sg6.bin the-valley-sg6.cas the-valley-sg6.wav \
       the-valley-sg6-basic.bin the-valley-sg6-basic.cas \
       the-valley-sg6-basic.wav
