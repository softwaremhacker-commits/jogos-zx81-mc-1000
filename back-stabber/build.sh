#!/bin/sh
# Recompila o back-stabber ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/back-stabber.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one back-stabber -subtype=gaming
build_one back-stabber-basic
build_one back-stabber-mono -subtype=gaming -DMONO
build_one back-stabber-mono-basic -DMONO
build_one back-stabber-sg6 -subtype=gaming -DSG6
build_one back-stabber-sg6-basic -DSG6
ls -lh back-stabber.bin back-stabber.cas back-stabber.wav \
       back-stabber-basic.bin back-stabber-basic.cas back-stabber-basic.wav \
       back-stabber-mono.bin back-stabber-mono.cas back-stabber-mono.wav \
       back-stabber-mono-basic.bin back-stabber-mono-basic.cas \
       back-stabber-mono-basic.wav \
       back-stabber-sg6.bin back-stabber-sg6.cas back-stabber-sg6.wav \
       back-stabber-sg6-basic.bin back-stabber-sg6-basic.cas \
       back-stabber-sg6-basic.wav
