#!/bin/sh
# Recompila o monster-masher ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/monster-masher.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one monster-masher -subtype=gaming
build_one monster-masher-basic
build_one monster-masher-mono -subtype=gaming -DMONO
build_one monster-masher-mono-basic -DMONO
build_one monster-masher-sg6 -subtype=gaming -DSG6
build_one monster-masher-sg6-basic -DSG6
ls -lh monster-masher.bin monster-masher.cas monster-masher.wav \
       monster-masher-basic.bin monster-masher-basic.cas monster-masher-basic.wav \
       monster-masher-mono.bin monster-masher-mono.cas monster-masher-mono.wav \
       monster-masher-mono-basic.bin monster-masher-mono-basic.cas \
       monster-masher-mono-basic.wav \
       monster-masher-sg6.bin monster-masher-sg6.cas monster-masher-sg6.wav \
       monster-masher-sg6-basic.bin monster-masher-sg6-basic.cas \
       monster-masher-sg6-basic.wav
