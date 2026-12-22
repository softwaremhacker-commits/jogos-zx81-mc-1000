#!/bin/sh
# Recompila o line-drawer ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/line-drawer.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one line-drawer -subtype=gaming
build_one line-drawer-basic
build_one line-drawer-mono -subtype=gaming -DMONO
build_one line-drawer-mono-basic -DMONO
build_one line-drawer-sg6 -subtype=gaming -DSG6
build_one line-drawer-sg6-basic -DSG6
ls -lh line-drawer.bin line-drawer.cas line-drawer.wav \
       line-drawer-basic.bin line-drawer-basic.cas line-drawer-basic.wav \
       line-drawer-mono.bin line-drawer-mono.cas line-drawer-mono.wav \
       line-drawer-mono-basic.bin line-drawer-mono-basic.cas \
       line-drawer-mono-basic.wav \
       line-drawer-sg6.bin line-drawer-sg6.cas line-drawer-sg6.wav \
       line-drawer-sg6-basic.bin line-drawer-sg6-basic.cas \
       line-drawer-sg6-basic.wav
