#!/bin/sh
# Recompila o TENPIN BOWLING (ZX81) MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o tenpin-bowling src/tenpin-bowling.c
cp tenpin-bowling tenpin-bowling.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o tenpin-bowling-basic src/tenpin-bowling.c
cp tenpin-bowling-basic tenpin-bowling-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o tenpin-bowling-mono src/tenpin-bowling.c
cp tenpin-bowling-mono tenpin-bowling-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o tenpin-bowling-mono-basic src/tenpin-bowling.c
cp tenpin-bowling-mono-basic tenpin-bowling-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o tenpin-bowling-sg6 src/tenpin-bowling.c
cp tenpin-bowling-sg6 tenpin-bowling-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o tenpin-bowling-sg6-basic src/tenpin-bowling.c
cp tenpin-bowling-sg6-basic tenpin-bowling-sg6-basic.bin
python3 - <<'PY'
import re, sys
for name in ("tenpin-bowling", "tenpin-bowling-basic",
             "tenpin-bowling-mono", "tenpin-bowling-mono-basic",
             "tenpin-bowling-sg6", "tenpin-bowling-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh tenpin-bowling.bin tenpin-bowling.cas tenpin-bowling.wav \
       tenpin-bowling-basic.bin tenpin-bowling-basic.cas tenpin-bowling-basic.wav \
       tenpin-bowling-mono.bin tenpin-bowling-mono.cas tenpin-bowling-mono.wav \
       tenpin-bowling-mono-basic.bin tenpin-bowling-mono-basic.cas \
       tenpin-bowling-mono-basic.wav \
       tenpin-bowling-sg6.bin tenpin-bowling-sg6.cas tenpin-bowling-sg6.wav \
       tenpin-bowling-sg6-basic.bin tenpin-bowling-sg6-basic.cas \
       tenpin-bowling-sg6-basic.wav
