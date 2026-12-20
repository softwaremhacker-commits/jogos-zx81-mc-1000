# Cake Bake - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
To Market To Market nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta reservada
foi renomeada de `to-market-to-market/`
para `cake-bake/`, slug conferido
livre no catalogo, no repo e na
sequencia 163 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Cake Bake, de Colin
Beesting, type-in ZX81 em Sinclair
Programs, janeiro de 1985, p. 47,
conforme a lista The Type Fantastic
dos type-ins da revista (programa
de jogo, BASIC, ZX81).

Mecanica recriada do tema, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: grade 8x6 de cozinha
(bancada com forno em cima,
prateleira embaixo); os ingredientes
ficam em sacos na prateleira e so
vale pegar na ordem da receita
(FARINHA, OVOS, LEITE, ACUCAR,
MANTEIGA, FERMENTO; os pontos no
saco sao a posicao na ordem);
M/fogo pega (leva ate 2, so o da
vez e o seguinte); o deposito e
automatico ao chegar ao forno na
bancada; o relogio cai fora da
bancada e enche nela; 2 gatos de
patrulha custam uma vida ao tocar
o padeiro (os ingredientes
carregados voltam a prateleira);
niveis A (FACIL 4, NORMAL 5,
DIFICIL 6 ingredientes, com gato
mais rapido e menos tempo); B vidas
3 ou 5; ESPACO pausa (na pausa,
R recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o padeiro,
  M pega o saco na prateleira. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda as vidas, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem,
  fogo pega.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `cake-bake` e
  `cake-bake-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `cake-bake-mono` e
  `cake-bake-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `cake-bake-sg6` e
  `cake-bake-sg6-basic`.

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

- cake-bake.bin BSS_END=$2B83
- cake-bake-basic.bin BSS_END=$2D61
- cake-bake-mono.bin BSS_END=$2BA9
- cake-bake-mono-basic.bin BSS_END=$2D87
- cake-bake-sg6.bin BSS_END=$2B7B
- cake-bake-sg6-basic.bin BSS_END=$2D59

Fonte unica em `src/cake-bake.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e vidas, ajuda, Q
inerte no teclado, movimentos,
pega vazia e fora da receita na
prateleira, relogio caindo e
enchendo, piloto entrega os 5
ingredientes na ordem e vence,
derrota ficando na rota do gato,
pausa, recomecar, vidas 5 e
joystick (baixo, volta a bancada
e fogo entrega ingrediente).
Resultado: 65/65 na CG6, 66/66 na
RG6 mono (checagem extra de preto
sobre branco) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
