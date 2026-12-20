# Mini Adventure II — ZX 81 para MC-1000 (sequência 213)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Frightened Little Hare**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Mini Adventure II**, de Russell
Wooberry, type-in para o ZX81 1K em *Sinclair
Programs*, junho de 1984, p. 51. A descrição pública
da revista: à deriva no espaço, o jogador atraca
numa estação aparentemente deserta e só escapa
achando a nave no hangar; há lutas (robô, alien e
dalek), saltos sobre vãos e coleta de dinheiro, com
escolhas 1/2. O slug `mini-adventure-ii` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo as variantes
`mini-adventure` e `miniadventure`); a pasta
reservada `the-frightened-little-hare/` foi renomeada
para `mini-adventure-ii/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A aventura de escolhas vira uma arena 16×9 da
estação. O astronauta recolhe sacos de dinheiro
(+10; a barra de ouro vale +50) até a cota da
estação: aí a porta do hangar, na direita, abre, e
chegar nela fecha a estação (+100) e abre outra,
com os inimigos um pouco mais rápidos. O robô, o
alien e o dalek perseguem o astronauta pelo caminho
mais curto; o toque de qualquer um custa uma vida
(3 no total), assim como pisar num vão do piso. O
salto pula 2 células na direção olhada, por cima de
vão ou inimigo, se o pouso estiver livre.

- Cota de 2 ou 3 estações; bônus de 100 por vida
  restante ao vencer.
- Título: **A** muda o nível (cota de dinheiro por
  estação e ritmo dos inimigos: fácil 6, normal 9,
  difícil 12), **B** muda a cota (2/3), **H** mostra
  a ajuda.
- Teclado: **O/P/A/Z** move, **M** salta. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo salta.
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
| CG6 colorida (estação azul, consolas verdes, dinheiro e astronauta amarelos, vãos e dalek vermelhos) | `mini-adventure-ii.wav/.cas` | `mini-adventure-ii-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mini-adventure-ii-mono.wav/.cas` | `mini-adventure-ii-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `mini-adventure-ii-sg6.wav/.cas` | `mini-adventure-ii-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $33F0, CG6-BASIC $35CE, RG6
$341F, RG6-BASIC $35FD, SG6 $33D9, SG6-BASIC
$35B7.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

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
teclado, mover nas quatro direções, salto, piloto
que recolhe o dinheiro por BFS fugindo dos inimigos
e dos vãos, abre a porta e fecha as duas estações
da cota, queda no vão tirando vida até zerar as
vidas no difícil, pausa/recomeçar/título, cota 3 e
joystick (inclusive o "baixo" em Q e estação
completa pelo joystick). Tudo verde: CG6 72/72, RG6
73/73 (checagem extra de preto sobre branco), SG6
72/72. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/mini-adventure-ii.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
