#!/bin/sh
# Recompila o useful-subroutines ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/useful-subroutines.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one useful-subroutines -subtype=gaming
build_one useful-subroutines-basic
build_one useful-subroutines-mono -subtype=gaming -DMONO
build_one useful-subroutines-mono-basic -DMONO
build_one useful-subroutines-sg6 -subtype=gaming -DSG6
build_one useful-subroutines-sg6-basic -DSG6
ls -lh useful-subroutines.bin useful-subroutines.cas useful-subroutines.wav \
       useful-subroutines-basic.bin useful-subroutines-basic.cas useful-subroutines-basic.wav \
       useful-subroutines-mono.bin useful-subroutines-mono.cas useful-subroutines-mono.wav \
       useful-subroutines-mono-basic.bin useful-subroutines-mono-basic.cas \
       useful-subroutines-mono-basic.wav \
       useful-subroutines-sg6.bin useful-subroutines-sg6.cas useful-subroutines-sg6.wav \
       useful-subroutines-sg6-basic.bin useful-subroutines-sg6-basic.cas \
       useful-subroutines-sg6-basic.wav
