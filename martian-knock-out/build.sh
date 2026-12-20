#!/bin/sh
# Recompila o MARTIAN KNOCK OUT ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/martian-knock-out.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one martian-knock-out -subtype=gaming
build_one martian-knock-out-basic
build_one martian-knock-out-mono -subtype=gaming -DMONO
build_one martian-knock-out-mono-basic -DMONO
build_one martian-knock-out-sg6 -subtype=gaming -DSG6
build_one martian-knock-out-sg6-basic -DSG6
ls -lh martian-knock-out.bin martian-knock-out.cas martian-knock-out.wav \
       martian-knock-out-basic.bin martian-knock-out-basic.cas martian-knock-out-basic.wav \
       martian-knock-out-mono.bin martian-knock-out-mono.cas martian-knock-out-mono.wav \
       martian-knock-out-mono-basic.bin martian-knock-out-mono-basic.cas \
       martian-knock-out-mono-basic.wav \
       martian-knock-out-sg6.bin martian-knock-out-sg6.cas martian-knock-out-sg6.wav \
       martian-knock-out-sg6-basic.bin martian-knock-out-sg6-basic.cas \
       martian-knock-out-sg6-basic.wav
