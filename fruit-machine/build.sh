#!/bin/sh
# Recompila o FRUIT MACHINE MC-1000 nas tres variantes
# (colorida CG6, monocromatica fiel RG6/HGR -DMONO e
# semigrafica de blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC
# LOAD+RUN), WAV+CAS com -Cz--fast. Confere o limite
# duro de 16 KB: fim do BSS abaixo de $4000 nas seis.
# Usa o z88dk local do projeto do Freeway se existir,
# senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o fruit-machine src/fruit-machine.c
cp fruit-machine fruit-machine.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o fruit-machine-basic src/fruit-machine.c
cp fruit-machine-basic fruit-machine-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o fruit-machine-mono src/fruit-machine.c
cp fruit-machine-mono fruit-machine-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o fruit-machine-mono-basic src/fruit-machine.c
cp fruit-machine-mono-basic fruit-machine-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o fruit-machine-sg6 src/fruit-machine.c
cp fruit-machine-sg6 fruit-machine-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o fruit-machine-sg6-basic src/fruit-machine.c
cp fruit-machine-sg6-basic fruit-machine-sg6-basic.bin
for f in fruit-machine fruit-machine-basic fruit-machine-mono \
         fruit-machine-mono-basic fruit-machine-sg6 \
         fruit-machine-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh fruit-machine.bin fruit-machine.cas fruit-machine.wav \
       fruit-machine-basic.bin fruit-machine-basic.cas \
       fruit-machine-basic.wav \
       fruit-machine-mono.bin fruit-machine-mono.cas \
       fruit-machine-mono.wav \
       fruit-machine-mono-basic.bin fruit-machine-mono-basic.cas \
       fruit-machine-mono-basic.wav \
       fruit-machine-sg6.bin fruit-machine-sg6.cas fruit-machine-sg6.wav \
       fruit-machine-sg6-basic.bin fruit-machine-sg6-basic.cas \
       fruit-machine-sg6-basic.wav
