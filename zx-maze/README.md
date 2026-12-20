# ZX Maze - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Who Killed Cock Robin nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); o jogo educativo
conhecido e do ZX Spectrum 48K e
do Commodore 64 (Widgit, 1984,
junto de Humpty Dumpty Mystery).
A pasta reservada foi renomeada de
`who-killed-cock-robin/` para
`zx-maze/`, slug conferido livre
no catalogo, no repo e na
sequencia 163 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: ZX Maze, de Thomas
B. Woods, type-in para ZX81 ou
Timex/Sinclair 1000 com 16K em
SYNC, volume 3, numero 2,
marco/abril de 1983, pp. 76 e 78,
conforme o acervo Timex/Sinclair
Computers. A descricao publica
diz: pegar o tesouro dentro do
tempo dado, 50 piscadas do homem.

Mecanica recriada dessa descricao,
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: labirinto
proprio de 16x11 celulas; o
tesouro fica no canto inferior
direito e vale 200 mais bonus das
piscadas restantes e das vidas;
5 gemas pelo caminho valem 50
cada; 2 guardas de patrulha
custam uma vida ao tocar o homem
(que pisca, como no original);
M/fogo deixa uma marca no chao
para nao se perder (8 marcas);
niveis A (FACIL 70, NORMAL 50,
DIFICIL 35 piscadas, com guarda
mais rapido); B vidas 3 ou 5;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o homem
  pelo labirinto, M deixa marca.
  Q e inerte no teclado (e o baixo
  do joystick 1). No titulo, A
  muda o nivel, B muda as vidas,
  H ajuda, ENTER comeca.
- Joystick 1: direcoes movem,
  fogo deixa marca.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `zx-maze` e
  `zx-maze-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `zx-maze-mono` e
  `zx-maze-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `zx-maze-sg6` e
  `zx-maze-sg6-basic`.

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

- zx-maze.bin BSS_END=$2922
- zx-maze-basic.bin BSS_END=$2B00
- zx-maze-mono.bin BSS_END=$2941
- zx-maze-mono-basic.bin BSS_END=$2B1F
- zx-maze-sg6.bin BSS_END=$28BA
- zx-maze-sg6-basic.bin BSS_END=$2A98

Fonte unica em `src/zx-maze.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e vidas, ajuda, Q
inerte no teclado, parede
bloqueando, movimentos, marca,
gema, piloto BFS (busca em largura
no labirinto, esperando os guardas)
chega ao tesouro e vence, derrota
ficando na rota do guarda, pausa,
recomecar, vidas 5 e joystick
(baixo, volta a entrada e gema).
Resultado: 66/66 na CG6, 67/67 na
RG6 mono (checagem extra de preto
sobre branco) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
