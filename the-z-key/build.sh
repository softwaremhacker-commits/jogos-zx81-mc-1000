#!/bin/sh
# Recompila o the-z-key
# ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/the-z-key.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one the-z-key -subtype=gaming
build_one the-z-key-basic
build_one the-z-key-mono -subtype=gaming -DMONO
build_one the-z-key-mono-basic -DMONO
build_one the-z-key-sg6 -subtype=gaming -DSG6
build_one the-z-key-sg6-basic -DSG6
ls -lh the-z-key.bin the-z-key.cas the-z-key.wav \
       the-z-key-basic.bin the-z-key-basic.cas the-z-key-basic.wav \
       the-z-key-mono.bin the-z-key-mono.cas the-z-key-mono.wav \
       the-z-key-mono-basic.bin the-z-key-mono-basic.cas \
       the-z-key-mono-basic.wav \
       the-z-key-sg6.bin the-z-key-sg6.cas the-z-key-sg6.wav \
       the-z-key-sg6-basic.bin the-z-key-sg6-basic.cas \
       the-z-key-sg6-basic.wav
