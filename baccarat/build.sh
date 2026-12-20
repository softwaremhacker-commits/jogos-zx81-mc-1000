#!/bin/sh
# Recompila o BACCARAT ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/baccarat.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one baccarat -subtype=gaming
build_one baccarat-basic
build_one baccarat-mono -subtype=gaming -DMONO
build_one baccarat-mono-basic -DMONO
build_one baccarat-sg6 -subtype=gaming -DSG6
build_one baccarat-sg6-basic -DSG6
ls -lh baccarat.bin baccarat.cas baccarat.wav \
       baccarat-basic.bin baccarat-basic.cas baccarat-basic.wav \
       baccarat-mono.bin baccarat-mono.cas baccarat-mono.wav \
       baccarat-mono-basic.bin baccarat-mono-basic.cas \
       baccarat-mono-basic.wav \
       baccarat-sg6.bin baccarat-sg6.cas baccarat-sg6.wav \
       baccarat-sg6-basic.bin baccarat-sg6-basic.cas \
       baccarat-sg6-basic.wav
