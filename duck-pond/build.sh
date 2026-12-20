#!/bin/sh
# Recompila o DUCK POND ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/duck-pond.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one duck-pond -subtype=gaming
build_one duck-pond-basic
build_one duck-pond-mono -subtype=gaming -DMONO
build_one duck-pond-mono-basic -DMONO
build_one duck-pond-sg6 -subtype=gaming -DSG6
build_one duck-pond-sg6-basic -DSG6
ls -lh duck-pond.bin duck-pond.cas duck-pond.wav \
       duck-pond-basic.bin duck-pond-basic.cas duck-pond-basic.wav \
       duck-pond-mono.bin duck-pond-mono.cas duck-pond-mono.wav \
       duck-pond-mono-basic.bin duck-pond-mono-basic.cas \
       duck-pond-mono-basic.wav \
       duck-pond-sg6.bin duck-pond-sg6.cas duck-pond-sg6.wav \
       duck-pond-sg6-basic.bin duck-pond-sg6-basic.cas \
       duck-pond-sg6-basic.wav
