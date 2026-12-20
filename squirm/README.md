# Squirm — ZX 81 para MC-1000 (sequência 229)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Lion and the Boar**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Squirm**, de Andrew Beasley,
type-in ZX81 em *Home Computing Weekly*, 31 de
maio de 1983, pp. 37-38 ("Meet Squirm, the hungry
worm"; roda em 4K num ZX81 16K). A descrição
pública da revista: a minhoca rasteja pela tela e
você a controla para não bater nela mesma nem na
borda; comendo os números de 1 a 10 ela cresce e
pontua; o 10 conta como dois números (um e zero)
e cada número comido faz outro aparecer; controle
pelas teclas do cursor.

O slug `squirm` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, slug com/sem hífen, e a fonte revista +
edição + página; Duck Pond e Cave Flight,
cogitados antes nesta busca, já estavam
convertidos). A pasta reservada
`the-lion-and-the-boar/` foi renomeada para
`squirm/` após reconferir que o destino não
existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: campo murado de 14x8, um
número por vez (1 a 9, e 10 a cada cinco
comidos). Comer vale o valor x10 pontos, cresce
um elo (dois no 10) e repõe a fome; a fome drena
com o tempo (o nível manda no ritmo) e zerar
custa uma vida. Bater no muro ou no próprio
corpo custa uma das 3 vidas e a minhoca renasce
no centro. Na metade da cota ela acelera. Ao
cumprir a cota há bônus de 100 por vida restante
e 2 por fome restante.

- Cota de 8 ou 12 números comidos.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (8/12), **H** mostra
  a ajuda.
- Teclado: **O/P** e **A/Z** dirigem a minhoca,
  **M** é o arranque (anda mais rápido enquanto
  segurado). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções dirigem, fogo é o arranque.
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
| CG6 colorida (minhoca amarela de cabeça vermelha sobre verde, muro azul) | `squirm.wav/.cas` | `squirm-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `squirm-mono.wav/.cas` | `squirm-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `squirm-sg6.wav/.cas` | `squirm-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2AD8, CG6-BASIC
$2CB6, RG6 $2AFE, RG6-BASIC $2CDC, SG6 $2BB7,
SG6-BASIC $2D95.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um elemento
pode tingir o vizinho do mesmo byte; os pontos do
muro e os olhos são apagados para não fundirem).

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
inerte no teclado, dirigir nas quatro direções,
arranque com M, piloto BFS que come os números
até cumprir a cota de 8 (com a aceleração na
metade), bater no muro até zerar as vidas,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 70/70, RG6 71/71
(checagem extra de preto sobre branco), SG6
70/70. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/squirm.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
