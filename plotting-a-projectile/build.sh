#!/bin/sh
# Recompila plotting-a-projectile ZX81 MC-1000 (CG6, RG6 -DMONO, SG6 -DSG6)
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/plotting-a-projectile.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one plotting-a-projectile -subtype=gaming
build_one plotting-a-projectile-basic
build_one plotting-a-projectile-mono -subtype=gaming -DMONO
build_one plotting-a-projectile-mono-basic -DMONO
build_one plotting-a-projectile-sg6 -subtype=gaming -DSG6
build_one plotting-a-projectile-sg6-basic -DSG6
ls -lh plotting-a-projectile.bin plotting-a-projectile.cas plotting-a-projectile.wav \
       plotting-a-projectile-basic.bin plotting-a-projectile-basic.cas plotting-a-projectile-basic.wav \
       plotting-a-projectile-mono.bin plotting-a-projectile-mono.cas plotting-a-projectile-mono.wav \
       plotting-a-projectile-mono-basic.bin plotting-a-projectile-mono-basic.cas \
       plotting-a-projectile-mono-basic.wav \
       plotting-a-projectile-sg6.bin plotting-a-projectile-sg6.cas plotting-a-projectile-sg6.wav \
       plotting-a-projectile-sg6-basic.bin plotting-a-projectile-sg6-basic.cas \
       plotting-a-projectile-sg6-basic.wav
