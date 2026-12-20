# Poetry - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Yankee Doodle nao tem
edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil. Substituto: **Poetry**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 148), na
secao de jogos de palavras e letras. O slug
`poetry` estava livre no catalogo, no repo e na
sequencia 149 (conferido antes de fixar e de novo
antes de escrever; `tile-crazy`, cogitado antes,
ja estava tomado por outro conversor da
sequencia), e a pasta foi renomeada de
`yankee-doodle/` para `poetry/`.

A mecanica foi recriada do titulo e da secao, sem
ROM, codigo, arte ou textos copiados, com
adaptacoes declaradas e versos proprios em pt-BR
sem acentos: cada poema tem 4 versos sorteados
de um banco de 12; em cada verso aparece a
primeira linha e o comeco da segunda, e o
jogador escolhe entre 3 palavras a que rima e
completa o verso, contra o relogio. Acerto vale
25 pontos; poema perfeito (4 de 4) vale +50;
erro ou tempo esgotado custa 1 vida (3 no total)
e avanca o verso. A dica elimina uma palavra
errada e custa 15 pontos. Cada poema completo
sobe o nivel e encurta o tempo do verso.
Completar a meta de poemas vence. Opcoes no
titulo: A tempo do verso (longo/normal/curto),
B meta (3/5 poemas), H ajuda.

## Controles

- Teclado: O/P e A/Z movem entre as 3 palavras,
  M escolhe, K pede a dica, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem entre as palavras,
  fogo escolhe e comeca; fogo+baixo pede a dica.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `poetry.wav/.cas`,
  `poetry-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `poetry-mono.wav/.cas`,
  `poetry-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `poetry-sg6.wav/.cas`,
  `poetry-sg6-basic.wav/.cas` (previews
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

- poetry.bin BSS_END=$269E
- poetry-basic.bin BSS_END=$287C
- poetry-mono.bin BSS_END=$26C4
- poetry-mono-basic.bin BSS_END=$28A2
- poetry-sg6.bin BSS_END=$275C
- poetry-sg6-basic.bin BSS_END=$293A

Fonte unica em `src/poetry.c` (C original, modo
de jogo, IRQ propria, teclado direto da matriz
AY com reg7 reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
cursor entre as palavras nas 4 direcoes, dica
eliminando errada, erro custando vida, completar
o poema escolhendo a rima certa lida da memoria,
pontos, pausa, recomecar, relogio, joystick e
fogo+baixo pedindo dica. Resultado: 37/37
verificacoes em cada uma das tres versoes (CG6,
RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
