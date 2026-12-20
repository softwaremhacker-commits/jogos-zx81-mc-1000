# Grovey Bug — ZX 81 para MC-1000 (sequência 226)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Dog in the Manger**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Grovey Bug**, de Paul Ralphs,
type-in para o ZX81 em *ZX Computing*,
outubro/novembro de 1983, p. 135 (no sumário,
"a super little listing for your ZX81"). O slug
`grovey-bug` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante `groveybug`, slug
com/sem hífen e a fonte revista + edição +
página); a pasta reservada
`the-dog-in-the-manger/` foi renomeada para
`grovey-bug/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título, com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o besouro desce o jardim
16x8 em zigue-zague, virando e descendo uma
fileira nas bordas e nos cogumelos. O jogador
fica no canteiro de baixo (duas fileiras) e
atira para cima: acertar qualquer segmento do
besouro vale 50 pontos e cumpre a cota; tiro no
cogumelo o destrói e vale 5; encostar na flor
de néctar dá +30 de spray e 20 pontos. O spray
drena com o tempo (o nível manda no ritmo),
cada tiro custa 1 e zerar custa uma das 3
vidas, como o besouro encostar no jogador ou
chegar ao canteiro de baixo. Na metade da cota
o besouro acelera. Bônus de 100 por vida
restante e 2 por spray que sobrar.

- Cota de 8 ou 12 besouros; bônus de 100 por
  vida restante e 2 por spray restante.
- Título: **A** muda o nível (ritmo do dreno e
  do besouro: fácil, normal, difícil), **B**
  muda a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce no canteiro, **M** atira. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo atira.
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
| CG6 colorida (jardim verde, jogador e cogumelos amarelos, besouro e flor vermelhos) | `grovey-bug.wav/.cas` | `grovey-bug-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grovey-bug-mono.wav/.cas` | `grovey-bug-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `grovey-bug-sg6.wav/.cas` | `grovey-bug-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2EFD, CG6-BASIC
$30DB, RG6 $2F24, RG6-BASIC $3102, SG6 $2F78,
SG6-BASIC $3156.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor do besouro ou
de um cogumelo pode tingir a casa vizinha).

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
tiro custando spray, piloto que mira na coluna
do besouro e atira (fugindo quando ele desce
perto e pegando a flor com spray baixo) até
cumprir a cota de 8 e vencer, besouro
acelerando na metade da cota, ficar parado até
zerar as vidas, pausa/recomeçar/título, cota 12
e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 69/69,
RG6 70/70 (checagem extra de preto sobre
branco), SG6 69/69. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/grovey-bug.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
