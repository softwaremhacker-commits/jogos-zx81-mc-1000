# Windfall — ZX 81 para MC-1000 (sequência 219)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Duration of Life**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Windfall**, de Nicky Thorpe
(Ashford, Kent), type-in para o ZX81 de 16K em
*Sinclair Programs*, janeiro de 1984, p. 62
(seção ZX-81). Pela descrição da revista,
apanham-se no cesto as maçãs que caem das
árvores do pomar, fugindo do fazendeiro Haynes,
que está à espreita; no original, deixar cair
uma maçã encerra o jogo (o fazendeiro pega o
apanhador) e cada maçã apanhada vale 5 pontos.
O slug `windfall` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página); a pasta reservada
`the-duration-of-life/` foi renomeada para
`windfall/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o pomar é uma tela de
16×9 casas, com cinco macieiras no topo. As
maçãs caem das copas (até 3 no ar no nível
normal, 2 no fácil e 4 no difícil) e o apanhador
anda nas três fileiras do chão com o cesto:
maçã apanhada vale +50, a dourada (cada quinta
que cai) vale +150, a podre apanhada tira 50 e
atordoa por um instante, e maçã que chega ao
chão tira 30 — em vez de encerrar o jogo como no
original. O fazendeiro Haynes persegue o
apanhador pelo chão (acelera conforme o cesto
enche) e encostar nele custa uma vida (3 no
total); os caixotes de colheita barram os dois.
O botão de ação sacode a árvore e faz cair uma
maçã na coluna do apanhador (com espera entre
sacudidas) ou, com Haynes perto, é um grito que
o atordoa por 4 segundos. A colheita dura
90/75/60 segundos conforme o nível; o tempo
esgotado também custa uma vida.

- Cota de 12 ou 20 maçãs; bônus de 100 por vida
  restante e até 50 pelo tempo que sobrar.
- Título: **A** muda o nível (queda das maçãs e
  ritmo do fazendeiro: fácil, normal, difícil),
  **B** muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move o apanhador, **M**
  sacode a árvore ou grita. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direção move, fogo sacode/grita.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, copas e chão verdes, maçãs, cesto e Haynes vermelhos, textos e douradas amarelos) | `windfall.wav/.cas` | `windfall-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `windfall-mono.wav/.cas` | `windfall-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; copas e chão verdes, caixotes e cesto vermelhos, Haynes azul pela cor por byte) | `windfall-sg6.wav/.cas` | `windfall-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $34AE, CG6-BASIC $368C, RG6
$34D5, RG6-BASIC $36B3, SG6 $33AE, SG6-BASIC
$358C.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o apanhador pode
tingir-se da cor do caixote ou do fazendeiro
vizinho).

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
inerte no teclado, mover para a direita e para
cima, sacudir/gritar com M, piloto que apanha as
maçãs fugindo do fazendeiro e das podres
(Dijkstra nas fileiras do chão, gritando quando
Haynes encosta) até cumprir a cota de 12 e
vencer, fazendeiro pegando o apanhador parado
até zerar as vidas no difícil, pausa/recomeçar/
título, cota 20 e joystick (inclusive o "baixo"
em Q e cota completa pelo joystick). Tudo verde:
CG6 65/65, RG6 66/66 (checagem extra de preto
sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/windfall.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
