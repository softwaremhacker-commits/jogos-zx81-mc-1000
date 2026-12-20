# Squeezer IV - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Little Jack Horner nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Squeezer IV**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 58, secao
de jogos de direcao). O slug `squeezer-iv` estava
livre no catalogo, no repo e na sequencia 146
(conferido antes de fixar e de novo antes de
escrever; Jet Fighter ja tinha sido reivindicado
por outro conversor da sequencia), e a pasta foi
renomeada de `little-jack-horner/` para
`squeezer-iv/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
dirigir espremendo-se entre os carros do transito;
ultrapassar vale 10, passar raspando vale +20,
carro dourado 30; turbo com recarga; mancha de
oleo faz derrapar e perder ritmo; bater tira vida.
A cada 8 ultrapassagens sobe o nivel (transito
mais denso e rapido); 30 ultrapassagens vencem;
3 ou 5 vidas. Opcoes no titulo: A velocidade
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P direcao, A acelera, Z freia,
  M turbo, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes dirigem/aceleram/freiam,
  fogo usa o turbo e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `squeezer-iv.wav/.cas`,
  `squeezer-iv-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `squeezer-iv-mono.wav/.cas`,
  `squeezer-iv-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `squeezer-iv-sg6.wav/.cas`,
  `squeezer-iv-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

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

- squeezer-iv.bin BSS_END=$2A13
- squeezer-iv-basic.bin BSS_END=$2BF1
- squeezer-iv-mono.bin BSS_END=$2A33
- squeezer-iv-mono-basic.bin BSS_END=$2C11
- squeezer-iv-sg6.bin BSS_END=$2BB7
- squeezer-iv-sg6-basic.bin BSS_END=$2D95

Fonte unica em `src/squeezer-iv.c`
(C original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, direcao,
acelerar/freiar, transito descendo, turbo
(teclado e joystick), pausa, recomecar,
relogio e joystick completo. Resultado:
35/35 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
