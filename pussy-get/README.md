# Pussy-Get - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Skip to My Lou nao tem
edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil. Substituto: **Pussy-Get**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 12), na
secao de jogos graficos em movimento, de Nick
Wilson. O slug `pussy-get` estava livre no
catalogo, no repo e na sequencia 149 (conferido
antes de fixar e de novo antes de escrever), e a
pasta foi renomeada de `skip-to-my-lou/` para
`pussy-get/`.

A mecanica segue a descricao publica do livro, sem
ROM, codigo, arte ou textos copiados: 7 pesos no
topo da tela e 6 gatos correndo embaixo, um apos o
outro; as teclas 1 a 7 soltam o peso da coluna
correspondente e o gato para enquanto ele cai; se
errar, o gato foge. Adaptacoes declaradas: os
pesos viram redes de captura (o gato capturado
vira um coracao, sem esmagar ninguem); rodadas de
6 gatos com meta de capturas, 3 vidas, nivel que
acelera o gato e completar o nivel 4 vence;
captura vale 90 + 10 por nivel, mais bonus ao
fechar a rodada. Opcoes no titulo: A velocidade
do gato (lento/normal/rapido), B meta (3 ou 4 de
6), H ajuda.

## Controles

- Teclado: teclas 1 a 7 soltam a rede da coluna,
  O/P movem o marcador, M solta a rede marcada,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: esquerda/direita movem o marcador,
  fogo solta a rede e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `pussy-get.wav/.cas`,
  `pussy-get-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `pussy-get-mono.wav/.cas`,
  `pussy-get-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `pussy-get-sg6.wav/.cas`,
  `pussy-get-sg6-basic.wav/.cas` (previews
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

- pussy-get.bin BSS_END=$257F
- pussy-get-basic.bin BSS_END=$275D
- pussy-get-mono.bin BSS_END=$25B5
- pussy-get-mono-basic.bin BSS_END=$2793
- pussy-get-sg6.bin BSS_END=$2500
- pussy-get-sg6-basic.bin BSS_END=$26DE

Fonte unica em `src/pussy-get.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
gato correndo, marcador nas duas direcoes,
captura soltando a rede pela tecla da coluna com
o gato alinhado, erro com rede desalinhada e fuga,
pontos, pausa, recomecar, relogio e joystick
(marcador, Q/baixo e fogo soltando a rede).
Resultado: 33/33 verificacoes em cada uma das
tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
