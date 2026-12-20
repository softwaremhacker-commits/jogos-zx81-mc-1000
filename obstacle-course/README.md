# Obstacle Course - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Snowman nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); o jogo
conhecido e o da Quicksilva para
Spectrum 48K (Sinclair Programs,
abril de 1984, p. 9; Sinclair
Library) e Timex/Sinclair 2068. A
pasta reservada foi renomeada de
`the-snowman/` para
`obstacle-course/`, slug conferido
livre no catalogo, no repo e na
sequencia 173 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Obstacle Course,
type-in da secao ZX-81 de Sinclair
Programs, abril de 1984, p. 54
(sumario da edicao).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: o atleta
larga na coluna 2 da grade 16x11;
a medalha pendurada no arco da
coluna 4 cai se ele ficar embaixo
e e aparada (+50); levar a medalha
a bandeira de chegada na coluna 14
fecha a volta (+100) e ele volta a
largada com medalha nova no arco;
a barreira na coluna 6 e o fosso
dagua na coluna 10 so se atravessam
pulando; as bolas rolantes vem da
direita pelo chao, caem no fosso ou
batem na barreira e renascem a
direita (a terceira bola entra apos
3 voltas); bola no chao ou fosso
custa uma vida (3 vidas) e a
medalha volta ao arco; pousar sobre
a bola faz quicar (+10); cota de 6
ou 10 voltas, com bonus de 100 por
vida restante; niveis A mudam o
ritmo das bolas (FACIL, NORMAL,
DIFICIL) e cada volta acelera um
pouco; B cota 6 ou 10; ESPACO
pausa (na pausa, R recomeca e T
volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, M ou A pula.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima ou fogo pula.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `obstacle-course` e
  `obstacle-course-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `obstacle-course-mono` e
  `obstacle-course-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `obstacle-course-sg6` e
  `obstacle-course-sg6-basic`.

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

- obstacle-course.bin BSS_END=$2FF8
- obstacle-course-basic.bin
  BSS_END=$31D6
- obstacle-course-mono.bin
  BSS_END=$3018
- obstacle-course-mono-basic.bin
  BSS_END=$31F6
- obstacle-course-sg6.bin
  BSS_END=$2ECE
- obstacle-course-sg6-basic.bin
  BSS_END=$30AC

Fonte unica em
`src/obstacle-course.c` (C original,
modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
pulo e pouso, barreira bloqueando no
chao, piloto que apara a medalha sob
o arco, pula barreira/fosso/bolas e
fecha voltas na bandeira ate completar
a cota de 6 vencendo, derrota caindo
no fosso (3 vidas), pausa, recomecar,
cota 10 e joystick (baixo no chao,
fecha volta). Resultado: 67/67 na CG6,
68/68 na RG6 mono (checagem extra de
preto sobre branco, conferida tambem
no preview-mono) e 67/67 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
