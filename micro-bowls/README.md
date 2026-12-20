# Micro Bowls — ZX 81 para MC-1000 (sequência 215)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Knapsack, the Hat, and the Horn**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm (KHM 54), sem jogo ZX81 localizado com esse
nome.

Substituto: **ZX81 Micro Bowls**, de Timothy Lowe,
type-in para o ZX81 em *Home Computing Weekly* nº 6,
12 de abril de 1983, p. 31 (consta do índice de
type-ins ZX81/Spectrum da revista). É a bocha inglesa
(lawn bowls), distinta do Bowling de pinos já
convertido. O slug `micro-bowls` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar, incluindo as variantes `microbowls`,
`bowls` e `zx81-micro-bowls`); a pasta reservada
`the-knapsack-the-hat-and-the-horn/` foi renomeada
para `micro-bowls/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

No gramado 16×9, o bolim (bola-alvo amarela) fica à
direita. O jogador larga a bola do tapete à esquerda:
a mira pontilhada mostra o caminho, já com a curva do
viés da bola — no fácil ela vai reta, no normal curva
1 casa (para cima `^` ou para baixo `V`, sorteado a
cada rodada) e no difícil curva 2 casas. A força
(6 a 14) fixa a coluna onde a bola para. Parar perto
do bolim pontua pela distância: 50 no bolim, 30 a 1
casa, 20 a 2 e 10 a 3; mais longe não pontua. Bola já
parada barra a seguinte, que para antes dela. São 3
bolas por rodada e 4 rodadas, com bolim e curva novos
a cada rodada.

- Cota de 6 ou 9 bolas pontuadas; bônus de 100 por
  rodada restante e 25 por bola que sobrar.
- Título: **A** muda o nível (curva do viés: fácil,
  normal, difícil), **B** muda a cota (6/9), **H**
  mostra a ajuda.
- Teclado: **A/Z** muda a fileira de largada, **O/P**
  muda a força, **M** solta a bola. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: cima/baixo mudam a fileira,
  esquerda/direita a força, fogo solta a bola.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (gramado verde com linhas vermelhas, bolim e mira amarelos, bolas azuis) | `micro-bowls.wav/.cas` | `micro-bowls-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `micro-bowls-mono.wav/.cas` | `micro-bowls-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; gramado verde, bolim amarelo e bolas azuis pela cor por byte) | `micro-bowls-sg6.wav/.cas` | `micro-bowls-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BE8, CG6-BASIC $2DC6, RG6
$2C10, RG6-BASIC $2DEE, SG6 $2C2D, SG6-BASIC
$2E0B.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos e a
cor é por byte.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no
teclado, fileira e força nas quatro direções,
primeiro lance pontuando, piloto que compensa a
curva e ajusta a força até cumprir a cota de 6,
lances ruins no difícil zerando as 4 rodadas sem
pontuar, pausa/recomeçar/título, cota 9 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/micro-bowls.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
