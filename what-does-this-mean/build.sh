#!/bin/sh
# Recompila o what-does-this-mean ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/what-does-this-mean.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one what-does-this-mean -subtype=gaming
build_one what-does-this-mean-basic
build_one what-does-this-mean-mono -subtype=gaming -DMONO
build_one what-does-this-mean-mono-basic -DMONO
build_one what-does-this-mean-sg6 -subtype=gaming -DSG6
build_one what-does-this-mean-sg6-basic -DSG6
ls -lh what-does-this-mean.bin what-does-this-mean.cas what-does-this-mean.wav \
       what-does-this-mean-basic.bin what-does-this-mean-basic.cas what-does-this-mean-basic.wav \
       what-does-this-mean-mono.bin what-does-this-mean-mono.cas what-does-this-mean-mono.wav \
       what-does-this-mean-mono-basic.bin what-does-this-mean-mono-basic.cas \
       what-does-this-mean-mono-basic.wav \
       what-does-this-mean-sg6.bin what-does-this-mean-sg6.cas what-does-this-mean-sg6.wav \
       what-does-this-mean-sg6-basic.bin what-does-this-mean-sg6-basic.cas \
       what-does-this-mean-sg6-basic.wav
