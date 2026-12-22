#!/bin/sh
# Recompila o merging-with-randomness ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/merging-with-randomness.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one merging-with-randomness -subtype=gaming
build_one merging-with-randomness-basic
build_one merging-with-randomness-mono -subtype=gaming -DMONO
build_one merging-with-randomness-mono-basic -DMONO
build_one merging-with-randomness-sg6 -subtype=gaming -DSG6
build_one merging-with-randomness-sg6-basic -DSG6
ls -lh merging-with-randomness.bin merging-with-randomness.cas merging-with-randomness.wav \
       merging-with-randomness-basic.bin merging-with-randomness-basic.cas merging-with-randomness-basic.wav \
       merging-with-randomness-mono.bin merging-with-randomness-mono.cas merging-with-randomness-mono.wav \
       merging-with-randomness-mono-basic.bin merging-with-randomness-mono-basic.cas \
       merging-with-randomness-mono-basic.wav \
       merging-with-randomness-sg6.bin merging-with-randomness-sg6.cas merging-with-randomness-sg6.wav \
       merging-with-randomness-sg6-basic.bin merging-with-randomness-sg6-basic.cas \
       merging-with-randomness-sg6-basic.wav
