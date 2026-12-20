#!/bin/sh
# Recompila o Cosmic Dustman ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/cosmic-dustman.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one cosmic-dustman -subtype=gaming
build_one cosmic-dustman-basic
build_one cosmic-dustman-mono -subtype=gaming -DMONO
build_one cosmic-dustman-mono-basic -DMONO
build_one cosmic-dustman-sg6 -subtype=gaming -DSG6
build_one cosmic-dustman-sg6-basic -DSG6
ls -lh cosmic-dustman.bin cosmic-dustman.cas cosmic-dustman.wav \
       cosmic-dustman-basic.bin cosmic-dustman-basic.cas cosmic-dustman-basic.wav \
       cosmic-dustman-mono.bin cosmic-dustman-mono.cas cosmic-dustman-mono.wav \
       cosmic-dustman-mono-basic.bin cosmic-dustman-mono-basic.cas \
       cosmic-dustman-mono-basic.wav \
       cosmic-dustman-sg6.bin cosmic-dustman-sg6.cas cosmic-dustman-sg6.wav \
       cosmic-dustman-sg6-basic.bin cosmic-dustman-sg6-basic.cas \
       cosmic-dustman-sg6-basic.wav
