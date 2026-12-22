#!/bin/sh
# Recompila o home-management-graphics ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/home-management-graphics.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one home-management-graphics -subtype=gaming
build_one home-management-graphics-basic
build_one home-management-graphics-mono -subtype=gaming -DMONO
build_one home-management-graphics-mono-basic -DMONO
build_one home-management-graphics-sg6 -subtype=gaming -DSG6
build_one home-management-graphics-sg6-basic -DSG6
ls -lh home-management-graphics.bin home-management-graphics.cas home-management-graphics.wav \
       home-management-graphics-basic.bin home-management-graphics-basic.cas home-management-graphics-basic.wav \
       home-management-graphics-mono.bin home-management-graphics-mono.cas home-management-graphics-mono.wav \
       home-management-graphics-mono-basic.bin home-management-graphics-mono-basic.cas \
       home-management-graphics-mono-basic.wav \
       home-management-graphics-sg6.bin home-management-graphics-sg6.cas home-management-graphics-sg6.wav \
       home-management-graphics-sg6-basic.bin home-management-graphics-sg6-basic.cas \
       home-management-graphics-sg6-basic.wav
