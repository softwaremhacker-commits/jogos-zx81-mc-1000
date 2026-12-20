# Hit It - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Three Little Kittens
nao tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Hit It**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 81), na
secao de jogos de tabuleiro e simulacoes. O slug
`hit-it` estava livre no catalogo, no repo e na
sequencia 148 (conferido antes de fixar e de novo
antes de escrever; `dragons-gold`, cogitado antes,
foi ocupado por outro conversor da sequencia e
evitado), e a pasta foi renomeada de
`three-little-kittens/` para `hit-it/`.

A descricao publica do livro apresenta sete caixas
numeradas de 1 a 7 no topo da tela, o aviso de
preparar piscando e, apos uma espera aleatoria, um
quadrado preto surgindo numa das caixas, com pouco
mais de um segundo para apertar a tecla do numero
correspondente; acerto, tecla errada e atraso tem
mensagens proprias, e o livro sugere melhor de
cinco com placar entre jogadores. A mecanica foi
recriada dessa descricao, sem ROM, codigo, arte ou
textos copiados, com adaptacoes declaradas: a
partida vai ate a meta de acertos (10 ou 15) com 5
erros permitidos; apertar antes de o quadrado
surgir tambem conta erro; o acerto vale 100 mais
bonus pelo tempo restante da janela e pela
sequencia de acertos; a cada 4 acertos a janela
encolhe um pouco e a espera fica mais curta; uma
barra mostra o tempo restante. Opcoes no titulo:
A velocidade (lenta/normal/rapida, muda a janela),
B meta (10/15 acertos), H ajuda.

## Controles

- Teclado: teclas 1 a 7 acertam a caixa do numero,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: esquerda/direita movem o cursor sob
  as caixas, fogo acerta a caixa do cursor e
  comeca o jogo.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `hit-it.wav/.cas`,
  `hit-it-basic.wav/.cas` (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `hit-it-mono.wav/.cas`,
  `hit-it-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `hit-it-sg6.wav/.cas`,
  `hit-it-sg6-basic.wav/.cas` (previews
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

- hit-it.bin BSS_END=$2371
- hit-it-basic.bin BSS_END=$254F
- hit-it-mono.bin BSS_END=$23A8
- hit-it-mono-basic.bin BSS_END=$2586
- hit-it-sg6.bin BSS_END=$2598
- hit-it-sg6-basic.bin BSS_END=$2776

Fonte unica em `src/hit-it.c` (C original, modo de
jogo, IRQ propria, teclado direto da matriz AY com
reg7 reescrito, desenho incremental sem flicker;
o frame em que o alvo surge nao redesenha HUD nem
digito, para nao comer a janela de reacao).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, alvo surgindo
numa caixa, acerto pela tecla do numero, erro pela
tecla errada, pausa, recomecar, relogio e joystick
(cursor esquerda/direita e fogo acertando a caixa
do cursor). Resultado: 27/27 verificacoes em cada
uma das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
