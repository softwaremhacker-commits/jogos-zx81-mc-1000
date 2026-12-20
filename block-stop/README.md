# Block Stop - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Lucy Locket nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`lucy-locket/` para `block-stop/`,
slug conferido livre no catalogo,
no repo e na sequencia 157 antes
de fixar o substituto e de novo
antes de escrever.

Substituto: Block Stop, type-in de
M Thompson publicado em Sinclair
Programs, agosto de 1983, para o
ZX81 de 16K. A descricao publica
da revista: o quadrado preto
atravessa a tela deixando um
rastro de quadrados pretos e quer
chegar ao fundo e fugir; o jogador
e o quadrado cinza, tambem
deixando rastro; quando o preto
bate num quadrado preto desce uma
linha, quando bate num cinza sobe
uma linha; ao fugir sai a
pontuacao; nao bata na borda da
area de jogo.

Mecanica recriada dessa descricao,
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: jogador
parado ate a primeira direcao e
seguindo na direcao escolhida,
rastro cinza cobre o preto onde
passa, a celula cinza que empurra
o preto e consumida (a parede
gasta, senao uma celula so
segurava o preto para sempre),
preto desce ao bater na borda
lateral e volta do outro lado,
captura ao encurralar o preto no
topo contra o cinza tres vezes,
3 vidas (bater na borda tira uma
e reposiciona), M/fogo impulso
(passo extra), niveis A (FACIL,
NORMAL, DIFICIL - velocidade),
modos B 3 FUGAS (tres fugas
seguidas, cada uma mais rapida,
pontos somam) e 1 FUGA, H ajuda,
T pausa e R recomeca. Pontos: 1
por passo do preto, +15 por
empurrao para cima, +50 por fuga
sobrevivida, +200 na captura.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move nas quatro
  direcoes, M impulso. Q e inerte
  no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  impulso.

Faca paredes de rastro cinza no
caminho do preto para empurra-lo
para cima; reponha o que gastar.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `block-stop` e
  `block-stop-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (rastro cinza em
  xadrez para distinguir):
  `block-stop-mono` e
  `block-stop-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `block-stop-sg6` e
  `block-stop-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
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

- block-stop.bin BSS_END=$26DA
- block-stop-basic.bin BSS_END=$28B8
- block-stop-mono.bin BSS_END=$2735
- block-stop-mono-basic.bin BSS_END=$2913
- block-stop-sg6.bin BSS_END=$27F8
- block-stop-sg6-basic.bin BSS_END=$29D6

Fonte unica em `src/block-stop.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, mover nas
quatro direcoes, passos e pontos,
pausa, recomecar, empurrao para
cima e fuga do preto com a proxima
fuga comecando, borda tirando
vida, modo 1 FUGA e joystick
(quatro direcoes e fogo impulso).
Resultado: 53/53 na CG6, 54/54 na
RG6 mono (checagem extra de preto
sobre branco) e 53/53 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
