#!/bin/sh
# Recompila o a-degree-of-conversion ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/a-degree-of-conversion.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one a-degree-of-conversion -subtype=gaming
build_one a-degree-of-conversion-basic
build_one a-degree-of-conversion-mono -subtype=gaming -DMONO
build_one a-degree-of-conversion-mono-basic -DMONO
build_one a-degree-of-conversion-sg6 -subtype=gaming -DSG6
build_one a-degree-of-conversion-sg6-basic -DSG6
ls -lh a-degree-of-conversion.bin a-degree-of-conversion.cas a-degree-of-conversion.wav \
       a-degree-of-conversion-basic.bin a-degree-of-conversion-basic.cas a-degree-of-conversion-basic.wav \
       a-degree-of-conversion-mono.bin a-degree-of-conversion-mono.cas a-degree-of-conversion-mono.wav \
       a-degree-of-conversion-mono-basic.bin a-degree-of-conversion-mono-basic.cas \
       a-degree-of-conversion-mono-basic.wav \
       a-degree-of-conversion-sg6.bin a-degree-of-conversion-sg6.cas a-degree-of-conversion-sg6.wav \
       a-degree-of-conversion-sg6-basic.bin a-degree-of-conversion-sg6-basic.cas \
       a-degree-of-conversion-sg6-basic.wav
