# Tenby - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Head Shoulders
Knees and Toes nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff,
INDEX TSLIB/NVG); e cantiga infantil.
Substituto: **Tenby**, listagem em *70 Games
for the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 94), na
secao de jogos de tabuleiro e simulacoes. O
slug `tenby` estava livre no catalogo, no repo
e na sequencia 150 (conferido antes de fixar
e de novo antes de escrever), e a pasta foi
renomeada de `head-shoulders-knees-and-toes/`
para `tenby/`.

A mecanica foi recriada da descricao publica
do livro, sem ROM, codigo, arte ou textos
copiados, com adaptacoes declaradas: dados
de craps - na rolagem de saida, 7 ou 11
ganha, 2, 3 ou 12 perde, e outro total vira
o ponto, que deve sair de novo antes de sair
um 7. Apostas em fichas (variante sugerida
no proprio livro): comeca com 100 fichas,
bater a meta vence, zerar perde. Opcoes no
titulo: A aposta inicial (5/10/20), B meta
(200/300), H ajuda.

## Controles

- Teclado: O/P ajusta a aposta de 5 em 5,
  M (ou espaco) rola os dados, K dobra a
  aposta, T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: esquerda/direita ajusta a
  aposta, fogo rola e comeca; fogo com baixo
  segurado dobra a aposta.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o
  baixo do joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `tenby.wav/.cas`, `tenby-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no preview):
  `tenby-mono.wav/.cas`,
  `tenby-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `tenby-sg6.wav/.cas`,
  `tenby-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms`
ao lado do `mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita (Gerenciador
de Arquivos > Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite `LOAD`,
Play, depois `RUN` (rebobine antes de tentar
de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do Freeway
(ou o do PATH) e confere BSS_END < $4000
(16 KB) em todos:

- tenby.bin BSS_END=$22A6
- tenby-basic.bin BSS_END=$2484
- tenby-mono.bin BSS_END=$22CA
- tenby-mono-basic.bin BSS_END=$24A8
- tenby-sg6.bin BSS_END=$241E
- tenby-sg6-basic.bin BSS_END=$25FC

Fonte unica em `src/tenby.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes, ajuda, Q inerte no
teclado, ajuste e dobra da aposta, rolagens
ate resolver duas rodadas conferindo a regra
(fichas, ponto e placar a cada rolagem),
pausa, recomecar, relogio, joystick (aposta,
rolagem com fogo e fogo+baixo dobrando).
Resultado: 33/33 verificacoes em cada uma
das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real - isso e
teste de Marcelo no aparelho. A versao SG6
nao tem teste em hardware real e o EMU1000
nao renderiza SG6; ela foi conferida so no
harness proprio.
