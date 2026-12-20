# Dodger - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Emperor's New Clothes nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen. A pasta reservada
foi renomeada de
`the-emperors-new-clothes/` para
`dodger/`, slug conferido livre no
catalogo, no repo e na sequencia 169
antes de fixar o substituto e de novo
antes de escrever.

Substituto: Dodger, de Tim Grubb,
type-in ZX81 em Sinclair Programs,
maio de 1983, p. 35, conforme o
indice The Type Fantastic dos
type-ins ZX80/81 da revista. Nao foi
localizada descricao publica alem de
titulo, autor e pagina.

Mecanica recriada do titulo (desviar),
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: no patio
(grade 14x9) 5 pedras caem das
fileiras de cima e, ao chegar ao
chao, renascem no topo em coluna
sorteada; pedra que chega ao chao
sem acertar vale +10 pelo desvio.
Recolher estrelas (+100, dourada
+250; 3 na tela, renascem longe)
ate completar a cota antes do tempo,
com bonus do tempo restante e das
vidas; pedra que acerta custa uma
vida (3 vidas) e devolve o jogador
ao ponto de partida embaixo,
invencivel por uns segundos; o
empurrao congela a pedra vizinha por
uns segundos e vale +50; pocas de
lama custam 25 e contam erro, e 3
erros custam uma vida; as pedras
aceleram a cada estrela; niveis A
(FACIL 150 s, NORMAL 130 s, DIFICIL
90 s, com pedras mais rapidas); B
cota 10 ou 15; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move, M empurrao.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  empurrao.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `dodger` e
  `dodger-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `dodger-mono` e
  `dodger-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `dodger-sg6` e
  `dodger-sg6-basic`.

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

- dodger.bin BSS_END=$2FE9
- dodger-basic.bin BSS_END=$31C7
- dodger-mono.bin BSS_END=$300A
- dodger-mono-basic.bin
  BSS_END=$31E8
- dodger-sg6.bin BSS_END=$2F13
- dodger-sg6-basic.bin
  BSS_END=$30F1

Fonte unica em `src/dodger.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que recolhe as estrelas (busca
de caminho desviando da lama e das
pedras que caem), parede bloqueando,
empurrao, cota completa vencendo,
derrota por 9 pocas de lama (3 erros
por vida), pausa, recomecar, cota 15
e joystick (baixo no chao, sobe e
recolhe estrela).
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
