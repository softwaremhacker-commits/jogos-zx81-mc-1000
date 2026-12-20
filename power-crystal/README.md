# Power Crystal — ZX 81 para MC-1000 (sequência 226)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Bundle of Sticks**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Power Crystal**, de G. Dahl
(Noruega), type-in para o ZX81 1K em *Sinclair
Programs*, julho de 1984, p. 42. Pela descrição
da revista, o objetivo é visitar lugares
diferentes — rio, floresta, lago, colinas e
caverna — para achar o cristal de poder que
permite voltar ao seu próprio tempo, com
comandos N, S, E e W. O slug `power-crystal`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante `powercrystal`, slug com/sem hífen e
a fonte revista + edição + página); a pasta
reservada `the-bundle-of-sticks/` foi renomeada
para `power-crystal/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o explorador anda pelo
vale 16x8 entre rio, lago, floresta, colinas e
caverna (obstáculos que barram o passo).
Passar sobre o fragmento do cristal vale 50
pontos e cumpre a cota, reunindo o cristal
para voltar ao seu tempo; passar sobre a fonte
mágica dá +35 de energia e 10 pontos. A
energia drena com o tempo (o nível manda no
ritmo) e zerar custa uma das 3 vidas, como
bater na barreira mágica, que surge de tempos
em tempos numa coluna com uma só abertura, se
forma piscando antes de ficar letal e some
sozinha. Na metade da cota as barreiras vêm
mais seguido. **M**/fogo liga o pulso por 5 de
energia: atravessar a barreira com ele rompe a
barreira e vale 25 pontos. Bônus de 100 por
vida restante e 2 por energia que sobrar.

- Cota de 6 ou 10 fragmentos; bônus de 100 por
  vida restante e 2 por energia restante.
- Título: **A** muda o nível (ritmo do dreno:
  fácil, normal, difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** liga o pulso. A tecla **Q**
  é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo liga o
  pulso.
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
| CG6 colorida (vale verde, explorador e fonte amarelos, fragmento e barreira vermelhos, rio/lago azuis) | `power-crystal.wav/.cas` | `power-crystal-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `power-crystal-mono.wav/.cas` | `power-crystal-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; vale azul e obstáculos verdes pela cor por byte) | `power-crystal-sg6.wav/.cas` | `power-crystal-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2ED2, CG6-BASIC
$30B0, RG6 $2EF5, RG6-BASIC $30D3, SG6 $2E84,
SG6-BASIC $3062.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor do explorador
ou de um obstáculo pode tingir a casa vizinha).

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
pulso custando energia, piloto em busca em
largura que coleta fragmentos e fontes
desviando de obstáculos e da barreira mágica
pela abertura até cumprir a cota de 6 e vencer,
barreiras acelerando na metade da cota, ficar
sem energia até zerar as vidas, pausa/
recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 69/69, RG6 70/70 (checagem extra
de preto sobre branco), SG6 69/69. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/power-crystal.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
