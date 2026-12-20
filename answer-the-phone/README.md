# Answer the Phone - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Fir Tree nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen. A pasta reservada
foi renomeada de `the-fir-tree/` para
`answer-the-phone/`, slug conferido
livre no catalogo, no repo e na
sequencia 170 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Answer the Phone, de
C Shingles, type-in ZX81 em Sinclair
Programs, marco de 1985, p. 57,
conforme o indice The Type Fantastic
dos type-ins ZX80/81 da revista. Nao
foi localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo (atender
o telefone), sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: na
central (grade 14x9) 3 telefones
tocam ao mesmo tempo; atender
pisando na celula vale +100 (urgente
vermelho +250) mais bonus da
paciencia restante, e outro telefone
comeca a tocar longe. Cada telefone
tem paciencia (normal 40 s, facil
50 s, dificil 30 s; urgente metade,
com barra e piscada no fim); se ela
acaba, a ligacao cai, conta erro e
outro telefone toca em outro lugar.
Completar a cota antes do tempo, com
bonus do tempo restante e das vidas.
5 mensageiros descem os corredores e
renascem no topo em coluna sorteada;
sair sem esbarrar vale +10, esbarrar
custa uma vida (3 vidas) e devolve a
telefonista ao ponto de partida
embaixo, invencivel por uns segundos.
O grito congela o mensageiro vizinho
por uns segundos e vale +50. Fios no
chao custam 25 e contam erro; 3 erros
(fio ou ligacao caida) custam uma
vida. Os mensageiros aceleram a cada
ligacao atendida. Niveis A (FACIL
150 s, NORMAL 130 s, DIFICIL 90 s,
com paciencia e ritmo proprios); B
cota 10 ou 15; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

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

- CG6 colorida: `answer-the-phone` e
  `answer-the-phone-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `answer-the-phone-mono` e
  `answer-the-phone-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `answer-the-phone-sg6` e
  `answer-the-phone-sg6-basic`.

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

- answer-the-phone.bin BSS_END=$3323
- answer-the-phone-basic.bin
  BSS_END=$3501
- answer-the-phone-mono.bin
  BSS_END=$3349
- answer-the-phone-mono-basic.bin
  BSS_END=$3527
- answer-the-phone-sg6.bin
  BSS_END=$3266
- answer-the-phone-sg6-basic.bin
  BSS_END=$3444

Fonte unica em
`src/answer-the-phone.c` (C original,
modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
paciencia dos telefones (urgente
menor), piloto que atende os
telefones (busca de caminho desviando
dos fios e dos mensageiros), parede
bloqueando, grito, cota completa
vencendo, derrota por 9 fios (3 erros
por vida), ligacao caida sem atender,
pausa, recomecar, cota 15 e joystick
(baixo no chao, sobe e atende
telefone).
Resultado: 69/69 na CG6, 70/70 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 69/69 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
