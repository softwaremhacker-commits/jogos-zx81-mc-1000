# Alphabet Invaders - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Bobby Shafto nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`bobby-shafto/` para
`alphabet-invaders/`, slug conferido
livre no catalogo, no repo e na
sequencia 158 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Alphabet Invaders, de
Adam Leonard, listagem para o
ZX81 publicada em Sinclair User,
outubro de 1984, p. 118, conforme
o indice de type-ins da revista.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: letras
descem em 8 colunas e o jogador
digita a letra para derrubar a
mais baixa daquela letra antes
que toque o solo (custa uma das
3 vidas); sem a letra Q entre as
invasoras, pois Q e o baixo do
joystick 1 e fica inerte no
teclado; niveis A (FACIL, NORMAL,
DIFICIL - velocidade de descida e
de surgimento), modos B 26 LETRAS
(derrubar 26 vence) e TEMPO
(90 segundos; 15 letras vencem),
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: digite a letra da
  invasora para atirar nela; letra
  ausente conta erro e zera o
  combo. Q e inerte no teclado (e
  o baixo do joystick 1). No titulo,
  A muda o nivel, B muda o modo,
  H ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move
  o canhao, fogo ou cima atira na
  coluna, baixo freia a descida.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `alphabet-invaders` e
  `alphabet-invaders-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `alphabet-invaders-mono` e
  `alphabet-invaders-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `alphabet-invaders-sg6` e
  `alphabet-invaders-sg6-basic`.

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

- alphabet-invaders.bin BSS_END=$2754
- alphabet-invaders-basic.bin BSS_END=$2932
- alphabet-invaders-mono.bin BSS_END=$2777
- alphabet-invaders-mono-basic.bin BSS_END=$2955
- alphabet-invaders-sg6.bin BSS_END=$2865
- alphabet-invaders-sg6-basic.bin BSS_END=$2A43

Fonte unica em
`src/alphabet-invaders.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
invasoras sem Q, Q inerte no
teclado, erro com letra ausente,
digitar e derrubar, letra tocando
o solo e perdendo vida, pausa,
recomecar, modo TEMPO com relogio
e joystick (baixo freia, move o
canhao e atira na coluna).
Resultado: 51/51 na CG6, 52/52 na
RG6 mono (checagem extra de preto
sobre branco) e 51/51 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
