# Calendar - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O titulo cogitado, **Simple Simon** (cantiga infantil), nao
tem edicao ZX81/TS1000 confirmada: na Sinclair Library
consta so para ZX Spectrum 48K (editora nao registrada), e
o Simon eletronico ja esta convertido no conjunto. Por
isso houve troca declarada: o substituto e **Calendar**,
listagem da secao de utilitarios de *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 205). O slug `calendar` estava
livre no catalogo, no repo e na sequencia 153 (conferido
antes de fixar e de novo antes de escrever); a pasta foi
renomeada de `simple-simon/` para `calendar/`.

Mecanica recriada do titulo, com adaptacao declarada: o
utilitario de calendario vira jogo. A pagina do mes mostra
a data sorteada (dia destacado na grade); diga em que dia
da semana ela cai (DOM a SAB). No modo BISSEXTO, dado o
ano, diga se ele e bissexto (SIM/NAO). Sao 10 acertos para
vencer e 3 vidas; erro ou tempo esgotado tira uma vida e
mostra a resposta certa. Pontos: 100 mais bonus pelo tempo
restante. Niveis: FACIL (anos 2000-2030, mais tempo),
NORMAL (1950-2050) e DIFICIL (1900-2099, menos tempo).
Nenhuma ROM, codigo, arte ou texto do original foi
copiado; textos proprios em pt-BR sem acentos.

## Controles

Titulo: A muda o nivel, B muda o modo (SEMANA/BISSEXTO),
H mostra a ajuda. ENTER (ou M/espaco) comeca no teclado;
o fogo do joystick 1 comeca no joystick. Quem comeca
escolhe o controle; nao misture teclado e joystick no
meio da partida.

Teclado: O/P escolhe a resposta, ENTER/M responde; as
teclas 1 a 7 respondem direto (1 = DOM); no modo
BISSEXTO, S = SIM e N = NAO. Q e inerte no teclado (e o
baixo do joystick 1). T pausa, R recomeca.

Joystick 1: esquerda/direita (ou cima/baixo) escolhe,
fogo responde.

## Versoes e fitas

Tres versoes, cada uma com a fita principal (modo de
jogo, TLOAD) e a reserva BASIC (LOAD + RUN): 6 builds,
12 fitas WAV/CAS.

- CG6 colorida: `calendar.wav` / `calendar.cas` e
  `calendar-basic.wav` / `calendar-basic.cas`.
- RG6 fiel monocromatica (preto sobre branco):
  `calendar-mono.wav` / `.cas` e
  `calendar-mono-basic.wav` / `.cas`.
- SG6 em blocos (tela toda em blocos, placar em blocos;
  o SG4/SG6 do MC-1000 e global pela porta $80, sem
  mistura de texto com blocos):
  `calendar-sg6.wav` / `.cas` e
  `calendar-sg6-basic.wav` / `.cas`.

Carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a maquina ate o prompt do BASIC, monte
e rebobine a fita no gerenciador de arquivos, digite
`TLOAD` e aperte Play no controle da fita. A tela parada
apos o `TLOAD`, antes do Play, e o esperado. Reserva:
monte o WAV `-basic`, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de titulo `preview-title*.png`.

## Build

`./build.sh` recompila os 6 builds com o z88dk local
(+mc1000) e confere BSS_END < $4000 (16 KB) em todos:
calendar $267B, calendar-basic $2859, calendar-mono
$26A3, calendar-mono-basic $2881, calendar-sg6 $2734,
calendar-sg6-basic $2912.

Fonte unica `src/calendar.c` (C original, modo de jogo,
IRQ propria, teclado direto da matriz AY com reg7
reescrito, desenho incremental sem flicker; -DMONO para
RG6, -DSG6 para blocos).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so teclas/joystick simulados):
opcoes, ajuda, Q inerte no teclado, cursor, erro tirando
vida, acerto conferido contra o calendario real
(datetime), pausa, recomecar, modo bissexto e joystick
escolhendo/respondendo. Resultado: CG6 52/52, RG6 53/53
(checagem extra de preto sobre branco), SG6 52/52.

O smoke nao prova: carregamento da fita, cores exatas,
ritmo e leitura do teclado no MAME4droid real - isso e
teste de Marcelo no aparelho. A versao SG6 nao tem teste
em hardware e o EMU1000 nao renderiza SG6; ela foi
conferida so no emulador Z80 generico e no preview.
