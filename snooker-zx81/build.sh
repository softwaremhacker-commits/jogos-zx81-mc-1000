#!/bin/sh
# Recompila o SNOOKER (ZX81) MC-1000 nas tres variantes (colorida
# CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica de
# blocos SG6 -DSG6), cada uma com a fita principal
# (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN). Usa o
# z88dk local do projeto do Freeway se existir, senao o do
# PATH. Confere BSS < $4000 (maquina de 16 KB).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o snooker-zx81 src/snooker-zx81.c
cp snooker-zx81 snooker-zx81.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o snooker-zx81-basic src/snooker-zx81.c
cp snooker-zx81-basic snooker-zx81-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o snooker-zx81-mono src/snooker-zx81.c
cp snooker-zx81-mono snooker-zx81-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o snooker-zx81-mono-basic src/snooker-zx81.c
cp snooker-zx81-mono-basic snooker-zx81-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o snooker-zx81-sg6 src/snooker-zx81.c
cp snooker-zx81-sg6 snooker-zx81-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o snooker-zx81-sg6-basic src/snooker-zx81.c
cp snooker-zx81-sg6-basic snooker-zx81-sg6-basic.bin
python3 - <<'PY'
import re, sys
for name in ("snooker-zx81", "snooker-zx81-basic",
             "snooker-zx81-mono", "snooker-zx81-mono-basic",
             "snooker-zx81-sg6", "snooker-zx81-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh snooker-zx81.bin snooker-zx81.cas snooker-zx81.wav \
       snooker-zx81-basic.bin snooker-zx81-basic.cas snooker-zx81-basic.wav \
       snooker-zx81-mono.bin snooker-zx81-mono.cas snooker-zx81-mono.wav \
       snooker-zx81-mono-basic.bin snooker-zx81-mono-basic.cas \
       snooker-zx81-mono-basic.wav \
       snooker-zx81-sg6.bin snooker-zx81-sg6.cas snooker-zx81-sg6.wav \
       snooker-zx81-sg6-basic.bin snooker-zx81-sg6-basic.cas \
       snooker-zx81-sg6-basic.wav
