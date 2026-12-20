# Wallpaper - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado A-Tisket A-Tasket nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil. Substituto: **Wallpaper**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 145), na
secao de jogos de palavras e letras. O slug
`wallpaper` estava livre no catalogo, no repo e na
sequencia 148 (conferido antes de fixar e de novo
antes de escrever), e a pasta foi renomeada de
`a-tisket-a-tasket/` para `wallpaper/`.

A mecanica foi recriada do titulo e da secao, sem
ROM, codigo, arte ou textos copiados, com
adaptacoes declaradas: papel de parede de 6x4
casas com desenhos (cruz, anel, triangulo e, nos
niveis seguintes, bloco). O padrao aparece por
alguns segundos, some, e o jogador reproduz de
memoria girando o desenho de cada casa. Completar
vale 100 pontos mais bonus do tempo restante;
espiar o padrao por 1 segundo custa 25 pontos; o
tempo da rodada acabando custa 1 vida (3 no total)
e mostra o padrao de novo, mantendo o que ja foi
feito. Cada rodada completa sobe o nivel: mais
desenhos e menos tempo de vista. Completar a meta
de rodadas vence. Opcoes no titulo: A tempo de
vista (longo/normal/curto), B meta (3/5 rodadas),
H ajuda.

## Controles

- Teclado: O/P esquerda/direita, A/Z cima/baixo,
  M gira o desenho da casa, K espia o padrao,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem o cursor, fogo gira
  o desenho e comeca; fogo+baixo espia.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `wallpaper.wav/.cas`,
  `wallpaper-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `wallpaper-mono.wav/.cas`,
  `wallpaper-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `wallpaper-sg6.wav/.cas`,
  `wallpaper-sg6-basic.wav/.cas` (previews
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

- wallpaper.bin BSS_END=$2579
- wallpaper-basic.bin BSS_END=$2757
- wallpaper-mono.bin BSS_END=$259B
- wallpaper-mono-basic.bin BSS_END=$2779
- wallpaper-sg6.bin BSS_END=$2570
- wallpaper-sg6-basic.bin BSS_END=$274E

Fonte unica em `src/wallpaper.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
padrao aparecendo e sumindo, cursor nas 4
direcoes, girar desenho, espiar, completar a
rodada reproduzindo o padrao lido da memoria,
pontos, pausa, recomecar, relogio, joystick e
fogo+baixo espiando. Resultado: 40/40
verificacoes em cada uma das tres versoes (CG6,
RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
