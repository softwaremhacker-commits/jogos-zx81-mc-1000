#!/bin/sh
# Recompila o the-fp-calculator-restart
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/the-fp-calculator-restart.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one the-fp-calculator-restart -subtype=gaming
build_one the-fp-calculator-restart-basic
build_one the-fp-calculator-restart-mono -subtype=gaming -DMONO
build_one the-fp-calculator-restart-mono-basic -DMONO
build_one the-fp-calculator-restart-sg6 -subtype=gaming -DSG6
build_one the-fp-calculator-restart-sg6-basic -DSG6
ls -lh the-fp-calculator-restart.bin the-fp-calculator-restart.cas the-fp-calculator-restart.wav \
       the-fp-calculator-restart-basic.bin the-fp-calculator-restart-basic.cas the-fp-calculator-restart-basic.wav \
       the-fp-calculator-restart-mono.bin the-fp-calculator-restart-mono.cas the-fp-calculator-restart-mono.wav \
       the-fp-calculator-restart-mono-basic.bin the-fp-calculator-restart-mono-basic.cas \
       the-fp-calculator-restart-mono-basic.wav \
       the-fp-calculator-restart-sg6.bin the-fp-calculator-restart-sg6.cas the-fp-calculator-restart-sg6.wav \
       the-fp-calculator-restart-sg6-basic.bin the-fp-calculator-restart-sg6-basic.cas \
       the-fp-calculator-restart-sg6-basic.wav
