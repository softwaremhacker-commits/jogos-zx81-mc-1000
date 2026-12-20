# Alphabet Game - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Little Ida's Flowers nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen, de 1835. A pasta
reservada foi renomeada de
`the-little-idas-flowers/` para
`alphabet-game/`, slug conferido livre
no catalogo, no repo e na sequencia
171 antes de fixar o substituto e de
novo antes de escrever.

Substituto: Alphabet Game, de John
Gregory, type-in ZX81 1K em Sinclair
Programs, abril de 1984, p. 13,
conforme o indice The Type Fantastic
dos type-ins ZX80/81 da revista. A
descricao publica diz que as letras
do alfabeto aparecem e o jogador
aperta uma tecla quando a letra esta
sob a correspondente.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: na
sala (grade 14x9) 8 letras caem do
teto; pisar na letra da vez do
alfabeto (A, B, C..., em destaque)
vale +100 e avanca a vez; letra da
vez que cai na cesta tambem conta;
pisar em letra errada custa 25, sem
contar para a vida, e a errada que
cai na cesta escorrega sem erro;
errada que chega ao chao vale +10
pelo desvio e renasce no topo; cota
B de 13 ou 26 letras antes do tempo,
com bonus do tempo restante e das
vidas; borroes de tinta custam 25 e
contam erro, e 3 erros custam uma
vida (3 vidas); a borracha apaga
letra errada vizinha e vale +50; as
letras aceleram a cada acerto; niveis
A (FACIL 280 s, NORMAL 240 s, DIFICIL
180 s, com letras mais rapidas);
ESPACO pausa (na pausa, R recomeca e
T volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move, M borracha.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  borracha.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `alphabet-game` e
  `alphabet-game-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `alphabet-game-mono` e
  `alphabet-game-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `alphabet-game-sg6` e
  `alphabet-game-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- alphabet-game.bin BSS_END=$2D27
- alphabet-game-basic.bin BSS_END=$2F05
- alphabet-game-mono.bin BSS_END=$2D4A
- alphabet-game-mono-basic.bin
  BSS_END=$2F28
- alphabet-game-sg6.bin BSS_END=$2D77
- alphabet-game-sg6-basic.bin
  BSS_END=$2F55

Fonte unica em `src/alphabet-game.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que pega as letras na ordem
(busca de caminho desviando das
erradas e dos borroes), parede
bloqueando, borracha, cota completa
vencendo, derrota por 9 borroes (3
erros por vida), pausa, recomecar,
cota 26 e joystick (baixo no chao,
sobe e pega letra).
Resultado: 66/66 na CG6, 67/67 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
