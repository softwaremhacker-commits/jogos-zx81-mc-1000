#!/bin/sh
# Recompila o I LOVE THE SOUND OF BREAKING GLASS? ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/i-love-the-sound-of-breaking-glass.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one i-love-the-sound-of-breaking-glass -subtype=gaming
build_one i-love-the-sound-of-breaking-glass-basic
build_one i-love-the-sound-of-breaking-glass-mono -subtype=gaming -DMONO
build_one i-love-the-sound-of-breaking-glass-mono-basic -DMONO
build_one i-love-the-sound-of-breaking-glass-sg6 -subtype=gaming -DSG6
build_one i-love-the-sound-of-breaking-glass-sg6-basic -DSG6
ls -lh i-love-the-sound-of-breaking-glass.bin i-love-the-sound-of-breaking-glass.cas i-love-the-sound-of-breaking-glass.wav \
       i-love-the-sound-of-breaking-glass-basic.bin i-love-the-sound-of-breaking-glass-basic.cas i-love-the-sound-of-breaking-glass-basic.wav \
       i-love-the-sound-of-breaking-glass-mono.bin i-love-the-sound-of-breaking-glass-mono.cas i-love-the-sound-of-breaking-glass-mono.wav \
       i-love-the-sound-of-breaking-glass-mono-basic.bin i-love-the-sound-of-breaking-glass-mono-basic.cas \
       i-love-the-sound-of-breaking-glass-mono-basic.wav \
       i-love-the-sound-of-breaking-glass-sg6.bin i-love-the-sound-of-breaking-glass-sg6.cas i-love-the-sound-of-breaking-glass-sg6.wav \
       i-love-the-sound-of-breaking-glass-sg6-basic.bin i-love-the-sound-of-breaking-glass-sg6-basic.cas \
       i-love-the-sound-of-breaking-glass-sg6-basic.wav
