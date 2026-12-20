#!/bin/sh
# Recompila o RUMMY MC-1000 nas tres variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o rummy src/rummy.c
cp rummy rummy.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o rummy-basic src/rummy.c
cp rummy-basic rummy-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o rummy-mono src/rummy.c
cp rummy-mono rummy-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o rummy-mono-basic src/rummy.c
cp rummy-mono-basic rummy-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o rummy-sg6 src/rummy.c
cp rummy-sg6 rummy-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o rummy-sg6-basic src/rummy.c
cp rummy-sg6-basic rummy-sg6-basic.bin
for f in rummy rummy-basic rummy-mono \
         rummy-mono-basic rummy-sg6 \
         rummy-sg6-basic; do
    bss=$(awk '/^__BSS_END_head/{print $3}' "$f.map" | tr -d '$')
    size=$(wc -c < "$f.bin")
    echo "$f: binario $size bytes, BSS termina em \$$bss"
    # limite duro 16 KB: BSS < $4000
    if [ "$(printf '%d' "0x$bss")" -ge 16384 ]; then
        echo "ERRO: $f estoura 16 KB (BSS \$$bss >= \$4000)" >&2
        exit 1
    fi
done
ls -lh rummy.bin rummy.cas rummy.wav \
       rummy-basic.bin rummy-basic.cas \
       rummy-basic.wav \
       rummy-mono.bin rummy-mono.cas \
       rummy-mono.wav \
       rummy-mono-basic.bin rummy-mono-basic.cas \
       rummy-mono-basic.wav \
       rummy-sg6.bin rummy-sg6.cas rummy-sg6.wav \
       rummy-sg6-basic.bin rummy-sg6-basic.cas \
       rummy-sg6-basic.wav
