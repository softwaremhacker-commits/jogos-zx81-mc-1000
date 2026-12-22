#!/bin/sh
# Recompila o a-small-business-payroll-program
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/a-small-business-payroll-program.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one a-small-business-payroll-program -subtype=gaming
build_one a-small-business-payroll-program-basic
build_one a-small-business-payroll-program-mono -subtype=gaming -DMONO
build_one a-small-business-payroll-program-mono-basic -DMONO
build_one a-small-business-payroll-program-sg6 -subtype=gaming -DSG6
build_one a-small-business-payroll-program-sg6-basic -DSG6
ls -lh a-small-business-payroll-program.bin a-small-business-payroll-program.cas a-small-business-payroll-program.wav \
       a-small-business-payroll-program-basic.bin a-small-business-payroll-program-basic.cas a-small-business-payroll-program-basic.wav \
       a-small-business-payroll-program-mono.bin a-small-business-payroll-program-mono.cas a-small-business-payroll-program-mono.wav \
       a-small-business-payroll-program-mono-basic.bin a-small-business-payroll-program-mono-basic.cas \
       a-small-business-payroll-program-mono-basic.wav \
       a-small-business-payroll-program-sg6.bin a-small-business-payroll-program-sg6.cas a-small-business-payroll-program-sg6.wav \
       a-small-business-payroll-program-sg6-basic.bin a-small-business-payroll-program-sg6-basic.cas \
       a-small-business-payroll-program-sg6-basic.wav
