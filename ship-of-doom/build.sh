#!/bin/sh
# Recompila o SHIP OF DOOM MC-1000 nas duas variantes
# (colorida CG6 e fiel monocromatica RG6/HGR -DMONO), cada uma
# com a fita principal (TLOAD/gaming) e a alternativa (BASIC
# LOAD+RUN). Usa o z88dk local do projeto do Freeway se existir,
# senao o do PATH. Confere BSS < $4000 (maquina de 16 KB).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o ship-of-doom src/ship-of-doom.c
cp ship-of-doom ship-of-doom.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o ship-of-doom-basic src/ship-of-doom.c
cp ship-of-doom-basic ship-of-doom-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o ship-of-doom-mono src/ship-of-doom.c
cp ship-of-doom-mono ship-of-doom-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o ship-of-doom-mono-basic src/ship-of-doom.c
cp ship-of-doom-mono-basic ship-of-doom-mono-basic.bin
python3 - <<'PY'
import re, sys
for name in ("ship-of-doom", "ship-of-doom-basic",
             "ship-of-doom-mono", "ship-of-doom-mono-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh ship-of-doom.bin ship-of-doom.cas ship-of-doom.wav \
       ship-of-doom-basic.bin ship-of-doom-basic.cas \
       ship-of-doom-basic.wav ship-of-doom-mono.bin \
       ship-of-doom-mono.cas ship-of-doom-mono.wav \
       ship-of-doom-mono-basic.bin \
       ship-of-doom-mono-basic.cas ship-of-doom-mono-basic.wav
