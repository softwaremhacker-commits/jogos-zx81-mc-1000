#!/bin/sh
# Recompila o SNAKEBITE MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/snakebite.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one snakebite -subtype=gaming
build_one snakebite-basic
build_one snakebite-mono -subtype=gaming -DMONO
build_one snakebite-mono-basic -DMONO
build_one snakebite-sg6 -subtype=gaming -DSG6
build_one snakebite-sg6-basic -DSG6
ls -lh snakebite.bin snakebite.cas snakebite.wav \
       snakebite-basic.bin snakebite-basic.cas snakebite-basic.wav \
       snakebite-mono.bin snakebite-mono.cas snakebite-mono.wav \
       snakebite-mono-basic.bin snakebite-mono-basic.cas \
       snakebite-mono-basic.wav \
       snakebite-sg6.bin snakebite-sg6.cas snakebite-sg6.wav \
       snakebite-sg6-basic.bin snakebite-sg6-basic.cas \
       snakebite-sg6-basic.wav
