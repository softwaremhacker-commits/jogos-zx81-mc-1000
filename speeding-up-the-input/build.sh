#!/bin/sh
# Recompila o speeding-up-the-input ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/speeding-up-the-input.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one speeding-up-the-input -subtype=gaming
build_one speeding-up-the-input-basic
build_one speeding-up-the-input-mono -subtype=gaming -DMONO
build_one speeding-up-the-input-mono-basic -DMONO
build_one speeding-up-the-input-sg6 -subtype=gaming -DSG6
build_one speeding-up-the-input-sg6-basic -DSG6
ls -lh speeding-up-the-input.bin speeding-up-the-input.cas speeding-up-the-input.wav \
       speeding-up-the-input-basic.bin speeding-up-the-input-basic.cas speeding-up-the-input-basic.wav \
       speeding-up-the-input-mono.bin speeding-up-the-input-mono.cas speeding-up-the-input-mono.wav \
       speeding-up-the-input-mono-basic.bin speeding-up-the-input-mono-basic.cas \
       speeding-up-the-input-mono-basic.wav \
       speeding-up-the-input-sg6.bin speeding-up-the-input-sg6.cas speeding-up-the-input-sg6.wav \
       speeding-up-the-input-sg6-basic.bin speeding-up-the-input-sg6-basic.cas \
       speeding-up-the-input-sg6-basic.wav
