#!/bin/sh
# Recompila o tables-of-z80-machine-code-language-instructions ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/tables-of-z80-machine-code-language-instructions.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one tables-of-z80-machine-code-language-instructions -subtype=gaming
build_one tables-of-z80-machine-code-language-instructions-basic
build_one tables-of-z80-machine-code-language-instructions-mono -subtype=gaming -DMONO
build_one tables-of-z80-machine-code-language-instructions-mono-basic -DMONO
build_one tables-of-z80-machine-code-language-instructions-sg6 -subtype=gaming -DSG6
build_one tables-of-z80-machine-code-language-instructions-sg6-basic -DSG6
ls -lh tables-of-z80-machine-code-language-instructions.bin tables-of-z80-machine-code-language-instructions.cas tables-of-z80-machine-code-language-instructions.wav \
       tables-of-z80-machine-code-language-instructions-basic.bin tables-of-z80-machine-code-language-instructions-basic.cas tables-of-z80-machine-code-language-instructions-basic.wav \
       tables-of-z80-machine-code-language-instructions-mono.bin tables-of-z80-machine-code-language-instructions-mono.cas tables-of-z80-machine-code-language-instructions-mono.wav \
       tables-of-z80-machine-code-language-instructions-mono-basic.bin tables-of-z80-machine-code-language-instructions-mono-basic.cas \
       tables-of-z80-machine-code-language-instructions-mono-basic.wav \
       tables-of-z80-machine-code-language-instructions-sg6.bin tables-of-z80-machine-code-language-instructions-sg6.cas tables-of-z80-machine-code-language-instructions-sg6.wav \
       tables-of-z80-machine-code-language-instructions-sg6-basic.bin tables-of-z80-machine-code-language-instructions-sg6-basic.cas \
       tables-of-z80-machine-code-language-instructions-sg6-basic.wav
