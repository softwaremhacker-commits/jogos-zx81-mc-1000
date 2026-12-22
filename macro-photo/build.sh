#!/bin/sh
# Recompila o macro-photo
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/macro-photo.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one macro-photo -subtype=gaming
build_one macro-photo-basic
build_one macro-photo-mono -subtype=gaming -DMONO
build_one macro-photo-mono-basic -DMONO
build_one macro-photo-sg6 -subtype=gaming -DSG6
build_one macro-photo-sg6-basic -DSG6
ls -lh macro-photo.bin macro-photo.cas macro-photo.wav \
       macro-photo-basic.bin macro-photo-basic.cas macro-photo-basic.wav \
       macro-photo-mono.bin macro-photo-mono.cas macro-photo-mono.wav \
       macro-photo-mono-basic.bin macro-photo-mono-basic.cas \
       macro-photo-mono-basic.wav \
       macro-photo-sg6.bin macro-photo-sg6.cas macro-photo-sg6.wav \
       macro-photo-sg6-basic.bin macro-photo-sg6-basic.cas \
       macro-photo-sg6-basic.wav
