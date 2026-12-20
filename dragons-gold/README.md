# Dragon's Gold - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado The Muffin Man nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Dragon's Gold**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 77), na
secao de jogos de tabuleiro e simulacoes. O slug
`dragons-gold` estava livre no catalogo, no
repo e na sequencia 148 (conferido antes de fixar
e de novo antes de escrever), e a pasta foi
renomeada de `the-muffin-man/` para
`dragons-gold/`.

A mecanica foi recriada do titulo, sem ROM,
codigo, arte ou textos copiados, com adaptacoes
declaradas: caverna 16x10 com pilares; o
cavaleiro recolhe 8 pilhas de ouro (100 pontos)
e 1 gema (250); o dragao persegue o cavaleiro e,
alinhado na mesma linha ou coluna a 2-4 celulas,
avisa e cospe fogo (fuja do alinhamento); a
espada golpeia a celula a frente (150 pontos,
atordoa e afasta o dragao; 3 golpes o espantam
para o canto). Com todo o ouro recolhido a porta
da direita abre; sair vale 500 e sobe de nivel
(pilares mudam, dragao mais rapido); 3 niveis
vencem. Contato ou fogo tira 1 vida. Opcoes no
titulo: A velocidade (lenta/normal/rapida),
B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P esquerda/direita, A/Z sobe/desce,
  M espada, T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo golpeia e
  comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `dragons-gold.wav/.cas`,
  `dragons-gold-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `dragons-gold-mono.wav/.cas`,
  `dragons-gold-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `dragons-gold-sg6.wav/.cas`,
  `dragons-gold-sg6-basic.wav/.cas` (previews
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
`+mc1000` local do projeto do Freeway (ou o do
PATH) e confere BSS_END < $4000 (16 KB) em todos:

- dragons-gold.bin BSS_END=$3254
- dragons-gold-basic.bin BSS_END=$3432
- dragons-gold-mono.bin BSS_END=$3276
- dragons-gold-mono-basic.bin BSS_END=$3454
- dragons-gold-sg6.bin BSS_END=$3004
- dragons-gold-sg6-basic.bin BSS_END=$31E2

Fonte unica em `src/dragons-gold.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
cavaleiro nas 4 direcoes (teclado e joystick),
dragao perseguindo, golpe de espada (teclado e
joystick), pausa, recomecar e relogio.
Resultado: 35/35 verificacoes em cada uma das
tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
