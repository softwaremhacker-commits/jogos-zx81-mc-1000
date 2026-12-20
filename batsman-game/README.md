# Batsman Game — ZX 81 para MC-1000 (sequência 228)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Bat and the Weasels**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Batsman Game** (também grafado
"Bats Man Game"), de Takahiro Ishiyama, type-in
para o ZX81 16K em *Micom BASIC*, agosto de 1982,
publicado junto de *Helmet* (página não
localizada nas buscas). O slug `batsman-game`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
as variantes `batsman` e `bats-man-game`, slug
com/sem hífen e a fonte revista + edição); a
pasta reservada `the-bat-and-the-weasels/` foi
renomeada para `batsman-game/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

O computador arremessa sempre strike, em altura
alta, média ou baixa, e você rebate. No original
as teclas 1/2/3 escolhiam a altura do swing;
adaptação declarada: aqui **A/Z** (ou cima/baixo
do joystick) posiciona o taco e **M**/fogo
rebate. Rebater com o centro do taco é home run
(+100); na borda, rebatida (+25). Swing errado
ou deixar a bola passar é strike; 3 strikes é
out e 3 outs acabam o jogo. De vez em quando o
arremesso faz curva e muda de altura no meio do
lance. Na metade da cota o arremesso acelera.
Bônus de 100 por out restante e 25 por strike
que sobrar (até 2).

- Cota de 8 ou 12 rebatidas.
- Título: **A** muda o nível (velocidade do
  arremesso: fácil, normal, difícil), **B** muda
  a cota (8/12), **H** mostra a ajuda.
- Teclado: **A/Z** altura do taco, **M** rebate.
  A tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: cima/baixo posicionam o taco,
  fogo rebate.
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
| CG6 colorida (campo verde, rebatedor e bola amarelos, arremessador vermelho, cerca azul) | `batsman-game.wav/.cas` | `batsman-game-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `batsman-game-mono.wav/.cas` | `batsman-game-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `batsman-game-sg6.wav/.cas` | `batsman-game-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2991, CG6-BASIC
$2B6F, RG6 $29B6, RG6-BASIC $2B94, SG6 $2A2F,
SG6-BASIC $2C0D.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor da bola ou do
rebatedor pode tingir a casa vizinha e deixar o
desenho mais apagado que nas outras versões).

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
inerte no teclado, taco nas alturas alta e
baixa, swing, piloto que posiciona o taco na
altura da bola e rebate no centro até cumprir a
cota de 8 e vencer, arremesso acelerando na
metade da cota, ficar parado até os 3 outs,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 65/65, RG6 66/66
(checagem extra de preto sobre branco), SG6
65/65. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/batsman-game.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
