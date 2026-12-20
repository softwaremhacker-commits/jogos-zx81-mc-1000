#!/bin/sh
# Recompila o LASER BASES ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/laser-bases.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one laser-bases -subtype=gaming
build_one laser-bases-basic
build_one laser-bases-mono -subtype=gaming -DMONO
build_one laser-bases-mono-basic -DMONO
build_one laser-bases-sg6 -subtype=gaming -DSG6
build_one laser-bases-sg6-basic -DSG6
ls -lh laser-bases.bin laser-bases.cas laser-bases.wav \
       laser-bases-basic.bin laser-bases-basic.cas laser-bases-basic.wav \
       laser-bases-mono.bin laser-bases-mono.cas laser-bases-mono.wav \
       laser-bases-mono-basic.bin laser-bases-mono-basic.cas \
       laser-bases-mono-basic.wav \
       laser-bases-sg6.bin laser-bases-sg6.cas laser-bases-sg6.wav \
       laser-bases-sg6-basic.bin laser-bases-sg6-basic.cas \
       laser-bases-sg6-basic.wav
