#!/bin/sh
# Recompila o the-err-sp-variable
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/the-err-sp-variable.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one the-err-sp-variable -subtype=gaming
build_one the-err-sp-variable-basic
build_one the-err-sp-variable-mono -subtype=gaming -DMONO
build_one the-err-sp-variable-mono-basic -DMONO
build_one the-err-sp-variable-sg6 -subtype=gaming -DSG6
build_one the-err-sp-variable-sg6-basic -DSG6
ls -lh the-err-sp-variable.bin the-err-sp-variable.cas the-err-sp-variable.wav \
       the-err-sp-variable-basic.bin the-err-sp-variable-basic.cas the-err-sp-variable-basic.wav \
       the-err-sp-variable-mono.bin the-err-sp-variable-mono.cas the-err-sp-variable-mono.wav \
       the-err-sp-variable-mono-basic.bin the-err-sp-variable-mono-basic.cas \
       the-err-sp-variable-mono-basic.wav \
       the-err-sp-variable-sg6.bin the-err-sp-variable-sg6.cas the-err-sp-variable-sg6.wav \
       the-err-sp-variable-sg6-basic.bin the-err-sp-variable-sg6-basic.cas \
       the-err-sp-variable-sg6-basic.wav
