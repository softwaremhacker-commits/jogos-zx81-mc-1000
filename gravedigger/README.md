# Gravedigger — ZX 81 para MC-1000 (sequência 190)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Grave Mound**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Gravedigger**, de Alan Ramsey, type-in
com listagem ZX81 BASIC em *Creepy Computer Games*
(Usborne, 1983, p. 10). O slug `gravedigger` estava
livre no catálogo, no repositório e na sequência 190
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-grave-mound/` foi
renomeada para `gravedigger/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do original — cemitério murado com
lápides que bloqueiam o caminho, 3 esqueletos que
perseguem o jogador, até 5 buracos cavados para
prendê-los, fuga pela abertura do muro antes da
meia-noite e cuidado para não cair nos próprios
buracos — com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Você é o coveiro preso no cemitério. Fuja pela
abertura no muro da direita (fileira de baixo) antes
que o relógio chegue à meia-noite (120 segundos por
rodada). Os 3 esqueletos perseguem você; se um
alcançar você, custa uma vida (3 no total).

- **M** (ou fogo) arma a pá: o próximo passo deixa um
  buraco na célula que você deixou. São 5 buracos por
  rodada. Esqueleto que cai num buraco fica preso
  (+100) e renasce depois de um tempo à direita.
  Cair no próprio buraco custa uma vida.
- Fuga vale +200 mais 2 por segundo restante. Cota de
  2 ou 4 fugas; bônus de 100 por vida restante.
  Lápides em padrão fixo que gira a cada rodada, sem
  fechar a saída.
- Título: **A** muda o nível (ritmo dos esqueletos:
  fácil/normal/difícil), **B** muda a cota (2/4
  fugas), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** arma a pá. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo arma a pá.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (grama verde, muros e lápides azuis, coveiro vermelho, esqueletos amarelos) | `gravedigger.wav/.cas` | `gravedigger-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gravedigger-mono.wav/.cas` | `gravedigger-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `gravedigger-sg6.wav/.cas` | `gravedigger-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F29, CG6-BASIC $3107, RG6
$2F4E, RG6-BASIC $312C, SG6 $2E87, SG6-BASIC $3065.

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
teclado, movimento nas 4 direções, armar a pá e
cavar andando, piloto com busca de caminho que foge
duas vezes até fechar a cota de 2, derrota parado
diante dos esqueletos no nível difícil,
pausa/recomeçar/título, cota 4 e joystick (inclusive
o "baixo" em Q e cavar com o fogo). Tudo verde: CG6
68/68, RG6 69/69 (checagem extra de preto sobre
branco), SG6 68/68. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/gravedigger.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
