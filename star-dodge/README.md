# Star Dodge — ZX 81 para MC-1000 (sequência 215)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Table, the Ass, and the Stick**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm (KHM 36, a mesa, o burro e o porrete), sem
jogo ZX81 localizado com esse nome.

Substituto: **Star Dodge**, de Paul O'Kane
(Belfast), type-in para o ZX81 de 16K em *Sinclair
Programs*, junho de 1985, seção Beginners (página não
localizada no texto digitalizado). Pela descrição da
revista, uma parede de estrelas avança rumo à nave;
se atingirem, danificam a nave e a tiram do rumo. O
slug `star-dodge` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo as variantes `stardodge` e "star
dodge"; "Shoot Out", da mesma edição de setembro de
1983 cogitada, foi descartado pela vizinhança com o
Alien Shootout já convertido); a pasta reservada
`the-table-the-ass-and-the-stick/` foi renomeada para
`star-dodge/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A nave desliza nas 3 fileiras da base de uma arena
16×9 e a parede de estrelas desce fileira a fileira,
uma estrela nova a cada descida. Toda terceira
estrela nasce na coluna da nave — a mira vermelha no
topo anuncia a coluna — e a cada sete nasce uma
dourada. Estrela que passa pela base vale +10 e
conta na cota; dourada vale +30. Impacto custa uma
vida (3 no total), limpa as estrelas baixas e dá uma
graça breve. A parede acelera um pouco a cada 6
desvios.

- Cota de 12 ou 20 desvios; bônus de 100 por vida
  restante e 25 por pulso que sobrar.
- Título: **A** muda o nível (velocidade da parede:
  fácil, normal, difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** dispara o pulso,
  que destrói a estrela mais baixa da coluna da nave
  (+15, conta na cota; 3 pulsos, +1 a cada 4 desvios,
  teto de 3). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem, fogo dispara o pulso.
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
| CG6 colorida (céu azul, estrelas vermelhas, douradas amarelas, nave verde e amarela) | `star-dodge.wav/.cas` | `star-dodge-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-dodge-mono.wav/.cas` | `star-dodge-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; estrelas vermelhas, douradas e nave amarelas pela cor por byte) | `star-dodge-sg6.wav/.cas` | `star-dodge-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BBA, CG6-BASIC $2D98, RG6
$2BE3, RG6-BASIC $2DC1, SG6 $2C5D, SG6-BASIC
$2E3B.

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
teclado, mover nas quatro direções, pulso com M
destruindo a estrela da coluna, piloto que desvia da
parede escolhendo a coluna mais segura até cumprir a
cota de 12 desvios e vencer, estrela acertando a nave
parada até zerar as vidas no difícil, pausa/
recomeçar/título, cota 20 e joystick (inclusive o
"baixo" em Q e cota completa pelo joystick). Tudo
verde: CG6 68/68, RG6 69/69 (checagem extra de preto
sobre branco), SG6 68/68. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/star-dodge.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
