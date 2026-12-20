# 16 Pin Bowling - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Nightingale nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen, sem jogo ZX81
localizado. A pasta reservada foi
renomeada de `the-nightingale/` para
`16-pin-bowling/`, slug conferido
livre no catalogo, no repo e na
sequencia 169 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: 16 Pin Bowling, type-in
TS1000 de Timex Sinclair User n. 2,
julho de 1983, conforme o acervo
Timex/Sinclair Computers: dezesseis
pinos no topo da tela, bola embaixo,
teclas 5 e 8 alinham os dois, tecla
0 joga, e a bola e desviada pelo
impacto com os pinos.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: os
16 pinos ficam em losango
1-2-3-4-3-2-1 na pista, com
canaletas nas laterais e guia
pontilhado de mira; a bola desvia ao
bater num pino e o pino caido pode
derrubar vizinhos em cadeia; pino
+10, todos os 16 (strike) +100, 12
ou mais +30; niveis A (FACIL, NORMAL
e DIFICIL mudam a velocidade da bola
e a chance da cadeia; no DIFICIL o
desvio as vezes e dobrado); B bolas
5 ou 10; meta de media de 8 pinos
por bola; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P ou 5/8 mira (5 e 8
  sao as teclas do original), M ou 0
  lanca (0 e a tecla do original). Q
  e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda as bolas, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita mira,
  fogo lanca.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `16-pin-bowling` e
  `16-pin-bowling-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `16-pin-bowling-mono` e
  `16-pin-bowling-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `16-pin-bowling-sg6` e
  `16-pin-bowling-sg6-basic`.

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

- 16-pin-bowling.bin BSS_END=$2A15
- 16-pin-bowling-basic.bin
  BSS_END=$2BF3
- 16-pin-bowling-mono.bin
  BSS_END=$2A36
- 16-pin-bowling-mono-basic.bin
  BSS_END=$2C14
- 16-pin-bowling-sg6.bin BSS_END=$2A30
- 16-pin-bowling-sg6-basic.bin
  BSS_END=$2C0E

Fonte unica em `src/16-pin-bowling.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e bolas, ajuda, Q inerte no teclado,
mira O/P e 5/8, paredes da pista,
lancamento com 0, bola do centro
derrubando pinos em cadeia, bola
lateral sem pinos, partida completa
de 5 bolas com resultado coerente com
a meta, pausa, recomecar, 10 bolas e
joystick (baixo, mira e fogo
derrubando pinos).
Resultado: 60/60 na CG6, 61/61 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
