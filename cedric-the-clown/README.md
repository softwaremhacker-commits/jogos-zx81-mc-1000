# Cedric the Clown - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Gingerbread Man nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); e o conto infantil do
boneco de gengibre. A pasta
reservada foi renomeada de
`the-gingerbread-man/` para
`cedric-the-clown/`, slug conferido
livre no catalogo, no repo e na
sequencia 165 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Cedric the Clown, de
Paul Askew, type-in para ZX81 em
Sinclair User, agosto de 1983,
p. 60, conforme o indice The Type
Fantastic dos type-ins ZX80/81 da
revista, com registro ZX81 16K na
Sinclair Library. Nao foi
localizada descricao publica alem
de titulo, autor, pagina e genero
educativo.

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
Cedric anda no picadeiro apanhando
no chapeu as bolas numeradas que
caem, na ordem do alvo indicado
(1 a 5, em ciclo), 100 pontos cada;
numero errado custa 50, perder o
alvo custa 100 e apanhar o balde
de agua custa uma vida (3 vidas);
a buzina estoura o balde que
estiver na coluna de Cedric por 25
pontos, e balde que cai no chao
tambem vale 25; vence quem
completar a cota antes do tempo,
com bonus do tempo restante e das
vidas; as bolas aceleram a cada
acerto; niveis A (FACIL 100 s,
NORMAL 80 s, DIFICIL 55 s, com
queda mais rapida); B cota 10 ou
15; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o Cedric,
  M buzina. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem o
  Cedric, fogo buzina.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `cedric-the-clown`
  e `cedric-the-clown-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `cedric-the-clown-mono` e
  `cedric-the-clown-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `cedric-the-clown-sg6` e
  `cedric-the-clown-sg6-basic`.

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

- cedric-the-clown.bin BSS_END=$2B4E
- cedric-the-clown-basic.bin BSS_END=$2D2C
- cedric-the-clown-mono.bin BSS_END=$2B6F
- cedric-the-clown-mono-basic.bin BSS_END=$2D4D
- cedric-the-clown-sg6.bin BSS_END=$2AF1
- cedric-the-clown-sg6-basic.bin BSS_END=$2CCF

Fonte unica em
`src/cedric-the-clown.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, piloto que
apanha as bolas na ordem, cortina
bloqueando, buzina, cota completa
vencendo, derrota procurando o
balde, pausa, recomecar, cota 15 e
joystick (sobe, baixo e apanha
bola). Resultado: 66/66 na CG6,
67/67 na RG6 mono (checagem extra
de preto sobre branco) e 66/66 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
