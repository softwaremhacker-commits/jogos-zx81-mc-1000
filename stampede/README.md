# Stampede - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Little Match Girl nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen. A pasta reservada
foi renomeada de
`the-little-match-girl/` para
`stampede/`, slug conferido livre no
catalogo, no repo e na sequencia 170
antes de fixar o substituto e de novo
antes de escrever.

Substituto: Stampede, de A. Chetwode,
type-in ZX81 em Sinclair Programs,
janeiro de 1984, p. 47, conforme o
indice The Type Fantastic dos
type-ins ZX80/81 da revista. Nao foi
localizada descricao publica alem de
titulo, autor e pagina.

Mecanica recriada do titulo (estouro
de boiada), sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: no
curral (grade 14x9) 5 bois descem em
estouro das fileiras de cima e, ao
passar pela cerca de baixo, renascem
no topo em coluna sorteada; boi que
passa sem pisotear vale +10.
Recolher fardos de feno (+100,
dourado +250; 3 na tela, renascem
longe) ate completar a cota antes do
tempo, com bonus do tempo restante e
das vidas; boi que pisoteia custa uma
vida (3 vidas) e devolve o vaqueiro
ao ponto de partida embaixo,
invencivel por uns segundos; o grito
congela o boi vizinho por uns
segundos e vale +50; pocas de lama
custam 25 e contam erro, e 3 erros
custam uma vida; a boiada acelera a
cada fardo; niveis A (FACIL 150 s,
NORMAL 130 s, DIFICIL 90 s, com bois
mais rapidos); B cota 10 ou 15;
ESPACO pausa (na pausa, R recomeca e
T volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move, M grito.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  grito.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `stampede` e
  `stampede-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `stampede-mono` e
  `stampede-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `stampede-sg6` e
  `stampede-sg6-basic`.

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

- stampede.bin BSS_END=$300A
- stampede-basic.bin BSS_END=$31E8
- stampede-mono.bin BSS_END=$302D
- stampede-mono-basic.bin
  BSS_END=$320B
- stampede-sg6.bin BSS_END=$2F1F
- stampede-sg6-basic.bin
  BSS_END=$30FD

Fonte unica em `src/stampede.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que recolhe os fardos (busca
de caminho desviando da lama e dos
bois que descem), parede bloqueando,
grito, cota completa vencendo,
derrota por 9 pocas de lama (3 erros
por vida), pausa, recomecar, cota 15
e joystick (baixo no chao, sobe e
recolhe fardo).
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
