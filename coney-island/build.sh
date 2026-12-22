#!/bin/sh
# Recompila o coney-island ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/coney-island.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one coney-island -subtype=gaming
build_one coney-island-basic
build_one coney-island-mono -subtype=gaming -DMONO
build_one coney-island-mono-basic -DMONO
build_one coney-island-sg6 -subtype=gaming -DSG6
build_one coney-island-sg6-basic -DSG6
ls -lh coney-island.bin coney-island.cas coney-island.wav \
       coney-island-basic.bin coney-island-basic.cas coney-island-basic.wav \
       coney-island-mono.bin coney-island-mono.cas coney-island-mono.wav \
       coney-island-mono-basic.bin coney-island-mono-basic.cas \
       coney-island-mono-basic.wav \
       coney-island-sg6.bin coney-island-sg6.cas coney-island-sg6.wav \
       coney-island-sg6-basic.bin coney-island-sg6-basic.cas \
       coney-island-sg6-basic.wav
