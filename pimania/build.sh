#!/bin/sh
# Recompila o PIMANIA MC-1000 nas tres variantes (colorida
# CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica de
# blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o pimania src/pimania.c
cp pimania pimania.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o pimania-basic src/pimania.c
cp pimania-basic pimania-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pimania-mono src/pimania.c
cp pimania-mono pimania-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o pimania-mono-basic src/pimania.c
cp pimania-mono-basic pimania-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pimania-sg6 src/pimania.c
cp pimania-sg6 pimania-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o pimania-sg6-basic src/pimania.c
cp pimania-sg6-basic pimania-sg6-basic.bin
python3 - <<'PYEOF'
import re, sys
for name in ("pimania", "pimania-basic", "pimania-mono",
             "pimania-mono-basic", "pimania-sg6",
             "pimania-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PYEOF
ls -lh pimania.bin pimania.cas pimania.wav \
       pimania-basic.bin pimania-basic.cas pimania-basic.wav \
       pimania-mono.bin pimania-mono.cas pimania-mono.wav \
       pimania-mono-basic.bin pimania-mono-basic.cas \
       pimania-mono-basic.wav \
       pimania-sg6.bin pimania-sg6.cas pimania-sg6.wav \
       pimania-sg6-basic.bin pimania-sg6-basic.cas \
       pimania-sg6-basic.wav
