# Rear Gunner - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Flying Trunk nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indices de type-ins); e o conto de
Andersen (1839). A pasta reservada
foi renomeada de
`the-flying-trunk/` para
`rear-gunner/`, slug conferido livre
no catalogo, no repo e na sequencia
171 antes de fixar o substituto e de
novo antes de escrever.

Substituto: Rear Gunner, type-in
TS1000 publicado como "Program
Printout" na Timex Sinclair User
n. 1, conforme o acervo
Timex/Sinclair Computers
(timexsinclair.com): programa para
iniciantes demonstrando o modo
grafico e a manobra de um desenho
sob controle do cursor - na tela, um
alvo grafico e um sinal de mais como
mira.

Mecanica recriada dessa descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: a
mira em cruz (+) se move na grade
14x9 sobre o ceu; 5 avioes inimigos
cruzam a tela nos dois sentidos e,
ao sair, renascem na borda oposta em
fileira sorteada (dourado vale +250,
normal +100); o tiro acerta aviao na
mesma fileira da mira, a ate 1
celula de distancia; completar a
cota antes do tempo vence, com bonus
do tempo restante e das vidas; aviao
que foge conta fuga, e 3 fugas
custam uma vida (3 vidas); os avioes
aceleram a cada abate; niveis A
(FACIL 150 s, NORMAL 130 s, DIFICIL
90 s, com avioes mais rapidos); B
cota 10 ou 15; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a mira, M
  atira. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem a mira,
  fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `rear-gunner` e
  `rear-gunner-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `rear-gunner-mono` e
  `rear-gunner-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `rear-gunner-sg6` e
  `rear-gunner-sg6-basic`.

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

- rear-gunner.bin BSS_END=$28F6
- rear-gunner-basic.bin BSS_END=$2AD4
- rear-gunner-mono.bin BSS_END=$2919
- rear-gunner-mono-basic.bin
  BSS_END=$2AF7
- rear-gunner-sg6.bin BSS_END=$295A
- rear-gunner-sg6-basic.bin
  BSS_END=$2B38

Fonte unica em `src/rear-gunner.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que persegue os avioes com a
mira e atira ate completar a cota,
borda bloqueando, tiro, cota completa
vencendo, derrota por fugas (3 fugas
por vida, sem atirar), pausa,
recomecar, cota 15 e joystick (baixo,
sobe e abate aviao).
Resultado: 65/65 na CG6, 66/66 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
