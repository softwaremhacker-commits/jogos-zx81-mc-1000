# Bullfight - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Queen of Hearts nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); a
conhecida e a parte de Adventure
Playground do ZX Spectrum (a
rainha, as tortas roubadas e o
palacio). A pasta reservada foi
renomeada de `the-queen-of-hearts/`
para `bullfight/`, slug conferido
livre no catalogo, no repo e na
sequencia 163 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Bullfight, de Philip
Andersen, type-in ZX81 em Sinclair
User, novembro de 1983, p. 86,
conforme a lista The Type Fantastic
dos type-ins da revista (programa
de jogo, BASIC, ZX81).

Mecanica recriada do tema, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: arena 8x6
cercada; o touro persegue o
toureiro passo a passo; M/fogo
agita a capa, que fica pronta por
uma janela curta e depois tem
espera; se o touro entra na casa
do toureiro com a capa pronta, ele
passa e conta uma passagem (OLE),
com combo e tempo renovado; sem
capa pronta, custa uma vida; o
tempo cai sempre e zerar tambem
custa vida; niveis A (FACIL 4,
NORMAL 6, DIFICIL 8 passagens, com
touro mais rapido e menos tempo);
B vidas 3 ou 5; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o
  toureiro, M agita a capa. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda as vidas, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem,
  fogo agita a capa.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `bullfight` e
  `bullfight-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `bullfight-mono` e
  `bullfight-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `bullfight-sg6` e
  `bullfight-sg6-basic`.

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

- bullfight.bin BSS_END=$284C
- bullfight-basic.bin BSS_END=$2A2A
- bullfight-mono.bin BSS_END=$2876
- bullfight-mono-basic.bin BSS_END=$2A54
- bullfight-sg6.bin BSS_END=$28CB
- bullfight-sg6-basic.bin BSS_END=$2AA9

Fonte unica em `src/bullfight.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e vidas, ajuda,
capa longe contada, Q inerte no
teclado, movimentos, tempo caindo,
piloto agita a capa quando o touro
encosta e faz as 6 passagens ate
vencer, derrota ficando parado na
arena, pausa, recomecar, vidas 5 e
joystick (baixo e passagem com
fogo).
Resultado: 63/63 na CG6, 64/64 na
RG6 mono (checagem extra de preto
sobre branco) e 63/63 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
