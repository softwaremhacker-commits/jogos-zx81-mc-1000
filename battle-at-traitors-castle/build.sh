#!/bin/sh
# Recompila o The Vital Message ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/battle-at-traitors-castle.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one battle-at-traitors-castle -subtype=gaming
build_one battle-at-traitors-castle-basic
build_one battle-at-traitors-castle-mono -subtype=gaming -DMONO
build_one battle-at-traitors-castle-mono-basic -DMONO
build_one battle-at-traitors-castle-sg6 -subtype=gaming -DSG6
build_one battle-at-traitors-castle-sg6-basic -DSG6
ls -lh battle-at-traitors-castle.bin battle-at-traitors-castle.cas battle-at-traitors-castle.wav \
       battle-at-traitors-castle-basic.bin battle-at-traitors-castle-basic.cas battle-at-traitors-castle-basic.wav \
       battle-at-traitors-castle-mono.bin battle-at-traitors-castle-mono.cas battle-at-traitors-castle-mono.wav \
       battle-at-traitors-castle-mono-basic.bin battle-at-traitors-castle-mono-basic.cas \
       battle-at-traitors-castle-mono-basic.wav \
       battle-at-traitors-castle-sg6.bin battle-at-traitors-castle-sg6.cas battle-at-traitors-castle-sg6.wav \
       battle-at-traitors-castle-sg6-basic.bin battle-at-traitors-castle-sg6-basic.cas \
       battle-at-traitors-castle-sg6-basic.wav
