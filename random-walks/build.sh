#!/bin/sh
# Recompila o random-walks ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/random-walks.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one random-walks -subtype=gaming
build_one random-walks-basic
build_one random-walks-mono -subtype=gaming -DMONO
build_one random-walks-mono-basic -DMONO
build_one random-walks-sg6 -subtype=gaming -DSG6
build_one random-walks-sg6-basic -DSG6
ls -lh random-walks.bin random-walks.cas random-walks.wav \
       random-walks-basic.bin random-walks-basic.cas random-walks-basic.wav \
       random-walks-mono.bin random-walks-mono.cas random-walks-mono.wav \
       random-walks-mono-basic.bin random-walks-mono-basic.cas \
       random-walks-mono-basic.wav \
       random-walks-sg6.bin random-walks-sg6.cas random-walks-sg6.wav \
       random-walks-sg6-basic.bin random-walks-sg6-basic.cas \
       random-walks-sg6-basic.wav
