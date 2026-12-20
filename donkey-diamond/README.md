# Donkey Diamond - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Beetle nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e
conto/cantiga infantil, sem edicao
presumida. A pasta reservada foi
renomeada de `the-beetle/` para
`donkey-diamond/`, slug conferido
livre no catalogo, no repo e na
sequencia 173 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Donkey Diamond, type-in
ZX81 16K de Charles Sandison em
Sinclair Programs, novembro de
1983, p. 10 (sumario da edicao e
descricao publica no archive.org:
subir as escadas ate o diamante no
topo, pulando os barris no primeiro
andar, o alien no segundo e o
guardiao e os fantasmas de
aventureiros passados no terceiro;
cair num buraco ou tocar em algo
mata; com o diamante, voltar ao
terreo pela escada da direita para
ficar com os pontos; no original,
5/8 move, 1/0 pula para os lados e
7 sobe escada).

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: a
grade 16x11 tem andares nas
fileiras 9, 7, 5 e 3 e escadas nas
colunas 2, 13 e 2; buracos nos
andares (colunas 8, 7 e 10) so se
atravessam pulando; dois barris
rolam no terreo, o alien patrulha
o 2o andar e o guardiao e dois
fantasmas patrulham o 3o; o
diamante na coluna 8 do topo vale
+200 ao pegar; descer pela escada
da direita (coluna 14, so descendo
e so com o diamante) entrega +100
e comeca uma nova subida com os
inimigos mais rapidos; tocar em
inimigo, pousar nele ou cair em
buraco custa uma vida (3 vidas) e
o diamante volta ao topo; cota de
2 ou 4 diamantes, com bonus de 100
por vida restante; niveis A mudam o
ritmo dos inimigos (FACIL, NORMAL,
DIFICIL) e cada entrega acelera um
pouco; B cota 2 ou 4; ESPACO pausa
(na pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, A sobe escada,
  Z desce, M pula. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  a cota, H ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move,
  cima/baixo escada, fogo pula.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `donkey-diamond` e
  `donkey-diamond-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `donkey-diamond-mono` e
  `donkey-diamond-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `donkey-diamond-sg6` e
  `donkey-diamond-sg6-basic`.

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

- donkey-diamond.bin BSS_END=$3362
- donkey-diamond-basic.bin
  BSS_END=$3540
- donkey-diamond-mono.bin
  BSS_END=$337F
- donkey-diamond-mono-basic.bin
  BSS_END=$355D
- donkey-diamond-sg6.bin
  BSS_END=$30FF
- donkey-diamond-sg6-basic.bin
  BSS_END=$32DD

Fonte unica em `src/donkey-diamond.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
pulo e pouso, subir e descer escada,
piloto que sobe os andares pulando
buracos e inimigos, pega o diamante
e desce pela escada da direita ate
completar a cota de 2 vencendo,
derrota por barril no terreo (3
vidas), pausa, recomecar, cota 4 e
joystick (baixo no terreo, entrega
diamante). Resultado: 66/66 na CG6,
67/67 na RG6 mono (checagem extra de
preto sobre branco, conferida tambem
no preview-mono) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
