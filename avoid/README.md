# Avoid - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Star Light Star
Bright nao tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff); e cantiga
infantil. Substituto: **Avoid**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 34). O slug
`avoid` estava livre no catalogo, no repo e
na sequencia 147 (conferido antes de fixar e de
novo antes de escrever; `avoider` e outro titulo
ja convertido), e a pasta foi renomeada de
`star-light-star-bright/` para `avoid/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
o orbe do jogador desvia de blocos que caem do
ceu (alguns derivam para os lados e os vermelhos
caem mais rapido). Bloco que passa vale 10,
estrela apanhada vale 50; colisao tira uma vida;
a cada 10 blocos sobe o nivel (caem mais rapido);
40 blocos vencem; 3 ou 5 vidas. M/fogo da um
impulso curto de velocidade, com recarga. Opcoes
no titulo: A velocidade (lenta/normal/rapida),
B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P move para os lados, A/Z sobe/desce,
  M impulso, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo da impulso
  e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `avoid.wav/.cas`,
  `avoid-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `avoid-mono.wav/.cas`,
  `avoid-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `avoid-sg6.wav/.cas`,
  `avoid-sg6-basic.wav/.cas` (previews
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

- avoid.bin BSS_END=$27CC
- avoid-basic.bin BSS_END=$29AA
- avoid-mono.bin BSS_END=$27E9
- avoid-mono-basic.bin BSS_END=$29C7
- avoid-sg6.bin BSS_END=$2970
- avoid-sg6-basic.bin BSS_END=$2B4E

Fonte unica em `src/avoid.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, orbe nas
4 direcoes, bloco cai do ceu, impulso
(teclado e joystick), pausa, recomecar, relogio e
joystick completo. Resultado: 35/35 verificacoes
em cada uma das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
