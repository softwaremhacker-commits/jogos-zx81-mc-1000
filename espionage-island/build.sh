#!/bin/sh
# Recompila o ESPIONAGE ISLAND MC-1000 nas duas variantes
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o espionage-island src/espionage-island.c
cp espionage-island espionage-island.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o espionage-island-basic src/espionage-island.c
cp espionage-island-basic espionage-island-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o espionage-island-mono src/espionage-island.c
cp espionage-island-mono espionage-island-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o espionage-island-mono-basic src/espionage-island.c
cp espionage-island-mono-basic espionage-island-mono-basic.bin
python3 - <<'PY'
import re, sys
for name in ("espionage-island", "espionage-island-basic",
             "espionage-island-mono", "espionage-island-mono-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh espionage-island.bin espionage-island.cas espionage-island.wav \
       espionage-island-basic.bin espionage-island-basic.cas \
       espionage-island-basic.wav espionage-island-mono.bin \
       espionage-island-mono.cas espionage-island-mono.wav \
       espionage-island-mono-basic.bin \
       espionage-island-mono-basic.cas espionage-island-mono-basic.wav
