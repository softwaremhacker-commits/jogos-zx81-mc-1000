#!/bin/sh
# Recompila o curve-plotting-graphics ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/curve-plotting-graphics.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one curve-plotting-graphics -subtype=gaming
build_one curve-plotting-graphics-basic
build_one curve-plotting-graphics-mono -subtype=gaming -DMONO
build_one curve-plotting-graphics-mono-basic -DMONO
build_one curve-plotting-graphics-sg6 -subtype=gaming -DSG6
build_one curve-plotting-graphics-sg6-basic -DSG6
ls -lh curve-plotting-graphics.bin curve-plotting-graphics.cas curve-plotting-graphics.wav \
       curve-plotting-graphics-basic.bin curve-plotting-graphics-basic.cas curve-plotting-graphics-basic.wav \
       curve-plotting-graphics-mono.bin curve-plotting-graphics-mono.cas curve-plotting-graphics-mono.wav \
       curve-plotting-graphics-mono-basic.bin curve-plotting-graphics-mono-basic.cas \
       curve-plotting-graphics-mono-basic.wav \
       curve-plotting-graphics-sg6.bin curve-plotting-graphics-sg6.cas curve-plotting-graphics-sg6.wav \
       curve-plotting-graphics-sg6-basic.bin curve-plotting-graphics-sg6-basic.cas \
       curve-plotting-graphics-sg6-basic.wav
