# Quick Draw — ZX 81 para MC-1000 (sequência 228)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Frog and the Mice**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Quick Draw**, de Barry Nicholson,
type-in para o ZX81 16K em *Sinclair Programs*,
julho de 1984, p. 56 — uma rotina de desenho
rápido, com demonstrações de castelo, borrão de
tinta e taça. O utilitário vira jogo, adaptação
declarada. O slug `quick-draw` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante
`quickdraw`, slug com/sem hífen e a fonte
revista + edição + página); a pasta reservada
`the-frog-and-the-mice/` foi renomeada para
`quick-draw/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a caneta anda pelo papel
16x8 traçando o contorno pontilhado do desenho
da vez — castelo, casa, navio e taça, na ordem
das demonstrações citadas na revista. Traço
sobre o contorno vale 10 pontos e cumpre a
cota; borrão fora dele custa 5 pontos, e 5
borrões num desenho custam uma das 3 vidas,
como a tinta zerar. Desenho completo vale 100
pontos e repõe tinta. A tinta drena com o
tempo (o nível manda no ritmo) e acelera na
metade da cota. Bônus de 100 por vida restante
e 2 por tinta que sobrar.

- Cota de 45 ou 75 traços; bônus de 100 por
  vida restante e 2 por tinta restante.
- Título: **A** muda o nível (ritmo do dreno da
  tinta: fácil, normal, difícil), **B** muda a
  cota (45/75), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** levanta/abaixa a caneta. A
  tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: direções movem, fogo levanta e
  abaixa a caneta.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (papel amarelo, traço azul, guia verde, borrão e caneta vermelhos) | `quick-draw.wav/.cas` | `quick-draw-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quick-draw-mono.wav/.cas` | `quick-draw-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `quick-draw-sg6.wav/.cas` | `quick-draw-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2CEA, CG6-BASIC
$2EC8, RG6 $2D0E, RG6-BASIC $2EEC, SG6 $2D2A,
SG6-BASIC $2F08.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um traço ou
da caneta pode tingir a casa vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, mover nas quatro direções,
caneta levantada sem traçar, M abaixando e
levantando a caneta, borrão fora do guia,
piloto BFS que traça o contorno levantando a
caneta para atravessar o papel até cumprir a
cota de 45 e vencer, desenho completo, tinta
acelerando na metade da cota, ficar parado até
a tinta zerar as vidas, pausa/recomeçar/título,
cota 75 e joystick (inclusive o "baixo" em Q e
cota completa pelo joystick). Tudo verde: CG6
72/72, RG6 73/73 (checagem extra de preto sobre
branco), SG6 72/72. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/quick-draw.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
