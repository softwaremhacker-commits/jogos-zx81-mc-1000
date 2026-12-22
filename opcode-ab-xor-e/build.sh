#!/bin/sh
# Recompila o opcode-ab-xor-e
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/opcode-ab-xor-e.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one opcode-ab-xor-e -subtype=gaming
build_one opcode-ab-xor-e-basic
build_one opcode-ab-xor-e-mono -subtype=gaming -DMONO
build_one opcode-ab-xor-e-mono-basic -DMONO
build_one opcode-ab-xor-e-sg6 -subtype=gaming -DSG6
build_one opcode-ab-xor-e-sg6-basic -DSG6
ls -lh opcode-ab-xor-e.bin opcode-ab-xor-e.cas opcode-ab-xor-e.wav \
       opcode-ab-xor-e-basic.bin opcode-ab-xor-e-basic.cas opcode-ab-xor-e-basic.wav \
       opcode-ab-xor-e-mono.bin opcode-ab-xor-e-mono.cas opcode-ab-xor-e-mono.wav \
       opcode-ab-xor-e-mono-basic.bin opcode-ab-xor-e-mono-basic.cas \
       opcode-ab-xor-e-mono-basic.wav \
       opcode-ab-xor-e-sg6.bin opcode-ab-xor-e-sg6.cas opcode-ab-xor-e-sg6.wav \
       opcode-ab-xor-e-sg6-basic.bin opcode-ab-xor-e-sg6-basic.cas \
       opcode-ab-xor-e-sg6-basic.wav
