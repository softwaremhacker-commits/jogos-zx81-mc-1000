# Graphics Toolkit - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
A Visit from St Nicholas nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
poema/cantiga infantil de Natal.
Substituto: **Graphics Toolkit**,
listagem de utilitario em *70 Games
for the Timex/Sinclair 1000 and
1500* (Tim Hartnell, Addison-Wesley,
1983, p. 195). O slug
`graphics-toolkit` estava livre no
catalogo, no repo e na sequencia
155 (conferido antes de fixar e de
novo antes de escrever), e a pasta
foi renomeada de
`a-visit-from-st-nicholas/` para
`graphics-toolkit/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: o desenho alvo, feito
carimbando ferramentas graficas
numa grade 12x7, aparece por
alguns segundos e some; o jogador
reproduz de memoria com as
ferramentas PONTO, LINHA (4
celulas), COLUNA (4), CAIXA (3x3
oca) e BORRACHA (limpa 3x3), e
confirma. Exato vale 100 mais bonus
de tempo; parcial vale pela
proporcao de celulas certas menos
2 por celula errada. Adaptacoes
declaradas: utilitario virado jogo
de memoria, 10 rodadas, vence com
5 exatos ou mais, espiar com D
custa 25 pontos (so teclado),
niveis A (facil 3 carimbos no alvo,
normal 4, dificil 6, com tempo de
vista menor), modos B TEMPO
(relogio por rodada, 3 vidas) e
LIVRE (sem relogio), H ajuda.

## Controles

- Teclado: O/P/A/Z move o cursor,
  F troca a ferramenta, ESPACO
  carimba, ENTER confirma, D espia
  o alvo, T pausa, R recomeca.
- Joystick 1: direcoes movem o
  cursor, fogo carimba, cima+fogo
  troca a ferramenta, baixo+fogo
  confirma; fogo/direcao comeca.
- Quem comeca escolhe o controle;
  nao misture teclado e joystick no
  meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `graphics-toolkit.wav/.cas`,
  `graphics-toolkit-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `graphics-toolkit-mono.wav/.cas`,
  `graphics-toolkit-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `graphics-toolkit-sg6.wav/.cas`,
  `graphics-toolkit-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a
pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita
(Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds
com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB)
em todos:

- graphics-toolkit.bin BSS_END=$2B85
- graphics-toolkit-basic.bin BSS_END=$2D63
- graphics-toolkit-mono.bin BSS_END=$2BAB
- graphics-toolkit-mono-basic.bin BSS_END=$2D89
- graphics-toolkit-sg6.bin BSS_END=$2C86
- graphics-toolkit-sg6-basic.bin BSS_END=$2E64

Fonte unica em
`src/graphics-toolkit.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, vista do alvo,
cursor nas quatro direcoes, troca
de ferramenta com F, espiada,
desenho exato carimbando PONTO nas
celulas lidas de `tgt[]`, pontos e
score espelhado, nova rodada,
pausa, recomecar, tempo esgotado
custando vida, modo livre
resolvendo e joystick (move nas
quatro direcoes, cima+fogo troca a
ferramenta, fogo carimba,
baixo+fogo confirma). Resultado:
64/64 na CG6, 65/65 na RG6 mono
(checagem extra de preto sobre
branco) e 64/64 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
