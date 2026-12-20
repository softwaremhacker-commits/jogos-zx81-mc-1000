#!/bin/sh
# Recompila o LEAP FROG ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/leap-frog.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one leap-frog -subtype=gaming
build_one leap-frog-basic
build_one leap-frog-mono -subtype=gaming -DMONO
build_one leap-frog-mono-basic -DMONO
build_one leap-frog-sg6 -subtype=gaming -DSG6
build_one leap-frog-sg6-basic -DSG6
ls -lh leap-frog.bin leap-frog.cas leap-frog.wav \
       leap-frog-basic.bin leap-frog-basic.cas leap-frog-basic.wav \
       leap-frog-mono.bin leap-frog-mono.cas leap-frog-mono.wav \
       leap-frog-mono-basic.bin leap-frog-mono-basic.cas \
       leap-frog-mono-basic.wav \
       leap-frog-sg6.bin leap-frog-sg6.cas leap-frog-sg6.wav \
       leap-frog-sg6-basic.bin leap-frog-sg6-basic.cas \
       leap-frog-sg6-basic.wav
