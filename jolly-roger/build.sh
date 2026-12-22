#!/bin/sh
# Recompila o jolly-roger ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/jolly-roger.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one jolly-roger -subtype=gaming
build_one jolly-roger-basic
build_one jolly-roger-mono -subtype=gaming -DMONO
build_one jolly-roger-mono-basic -DMONO
build_one jolly-roger-sg6 -subtype=gaming -DSG6
build_one jolly-roger-sg6-basic -DSG6
ls -lh jolly-roger.bin jolly-roger.cas jolly-roger.wav \
       jolly-roger-basic.bin jolly-roger-basic.cas jolly-roger-basic.wav \
       jolly-roger-mono.bin jolly-roger-mono.cas jolly-roger-mono.wav \
       jolly-roger-mono-basic.bin jolly-roger-mono-basic.cas \
       jolly-roger-mono-basic.wav \
       jolly-roger-sg6.bin jolly-roger-sg6.cas jolly-roger-sg6.wav \
       jolly-roger-sg6-basic.bin jolly-roger-sg6-basic.cas \
       jolly-roger-sg6-basic.wav
