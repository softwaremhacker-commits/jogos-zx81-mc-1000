# Zoomer - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Three Blind Mice nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); consta so no ZX Spectrum
16K/48K. Substituto: **Zoomer**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 8). O slug
`zoomer` estava livre no catalogo, no repo e na
sequencia 143 (conferido antes de fixar e de novo
antes de escrever), e a pasta foi renomeada de
`three-blind-mice/` para `zoomer/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
a nave voa para cima e barreiras descem com uma
brecha; passe pela brecha (+10, brecha dourada
+50) e nao bata na barreira (tira uma vida).
A cada 10 brechas sobe o nivel (descida mais
rapida, brecha mais estreita); 50 brechas vencem;
3 ou 5 vidas. M/fogo liga o turbo curto, que vale
o dobro dos pontos, com recarga. Opcoes no titulo:
A velocidade (lenta/normal/rapida), B vidas (3/5),
H ajuda.

## Controles

- Teclado: O/P move a nave, A/Z altura,
  M turbo, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo turbo e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `zoomer.wav/.cas`,
  `zoomer-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `zoomer-mono.wav/.cas`,
  `zoomer-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `zoomer-sg6.wav/.cas`,
  `zoomer-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, ligue ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN` (rebobine antes
de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB) em todos:

- zoomer.bin BSS_END=$254E
- zoomer-basic.bin BSS_END=$272C
- zoomer-mono.bin BSS_END=$2574
- zoomer-mono-basic.bin BSS_END=$2752
- zoomer-sg6.bin BSS_END=$26F2
- zoomer-sg6-basic.bin BSS_END=$28D0

Fonte unica em `src/zoomer.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, nave move
nas 4 direcoes, barreiras descem, turbo, pausa,
recomecar, relogio e joystick completo. Resultado:
35/35 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
