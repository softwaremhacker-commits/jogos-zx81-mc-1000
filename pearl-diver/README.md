# Pearl Diver - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Peter Piper nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG e a
lista de type-ins da Sinclair
Programs); e so o trava-lingua
infantil. A pasta reservada foi
renomeada de `peter-piper/` para
`pearl-diver/`, slug conferido
livre no catalogo, no repo e na
sequencia 162 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Pearl Diver, de
G Layton, type-in ZX81 em
Sinclair Programs, julho/agosto
de 1982, p. 24, conforme a lista
The Type Fantastic dos type-ins
da revista (programa de jogo,
BASIC, ZX81).

Mecanica recriada do tema, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: grade 8x6
(superficie com barco, agua e
fundo de areia); as perolas ficam
em ostras no fundo; M/fogo pega
(leva ate 2 por viagem); o
deposito e automatico ao voltar
ao barco na superficie; o
oxigenio cai debaixo dagua e
enche na superficie; 2 tubaroes
de patrulha custam uma vida ao
tocar o mergulhador (as perolas
carregadas voltam ao fundo);
niveis A (FACIL 4, NORMAL 5,
DIFICIL 6 perolas, com tubarao
mais rapido e menos ar); B vidas
3 ou 5; ESPACO pausa (na pausa,
R recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o
  mergulhador, M pega a perola no
  fundo. Q e inerte no teclado (e
  o baixo do joystick 1). No
  titulo, A muda o nivel, B muda
  as vidas, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem,
  fogo pega.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `pearl-diver` e
  `pearl-diver-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `pearl-diver-mono`
  e `pearl-diver-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `pearl-diver-sg6` e
  `pearl-diver-sg6-basic`.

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

- pearl-diver.bin BSS_END=$29A0
- pearl-diver-basic.bin BSS_END=$2B7E
- pearl-diver-mono.bin BSS_END=$29C8
- pearl-diver-mono-basic.bin BSS_END=$2BA6
- pearl-diver-sg6.bin BSS_END=$29B1
- pearl-diver-sg6-basic.bin BSS_END=$2B8F

Fonte unica em `src/pearl-diver.c`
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
pega vazia no fundo, oxigenio
caindo e enchendo, piloto entrega
as 5 perolas e vence, derrota
ficando na rota do tubarao, pausa,
recomecar, vidas 5 e joystick
(baixo, volta a superficie e fogo
entrega perola).
Resultado: 64/64 na CG6, 65/65 na
RG6 mono (checagem extra de preto
sobre branco) e 64/64 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
