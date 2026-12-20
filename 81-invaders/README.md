# 81 Invaders — ZX 81 para MC-1000 (sequência 213)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Cunning Little Tailor**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 114), sem jogo ZX81 localizado com esse
nome.

Substituto: **81 Invaders**, type-in para o ZX81 na
seção ZX-81 de *Sinclair Programs*, setembro de
1983, p. 21 (o autor não consta no sumário nem no
texto consultado da revista). O slug `81-invaders`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, inclusive
variantes sem hífen); a pasta reservada
`the-cunning-little-tailor/` foi renomeada para
`81-invaders/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e do gênero, com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Uma formação de 24 invasores (6×4) marcha de lado
pelo céu, inverte o sentido e desce um degrau a
cada borda. O canhão na base se move e atira (um
tiro de cada vez): as fileiras valem 30 (topo), 20
e 10 pontos. Os invasores soltam bombas que caem
em linha reta — interceptar a bomba com o tiro
vale +5; bomba no canhão ou formação pousando na
fileira do canhão custa uma vida (3 no total, com
invencibilidade breve ao renascer). Abater os 24
fecha a onda (+100) e abre outra, com a formação um
pouco mais rápida e as bombas mais frequentes.

- Cota de 2 ou 3 ondas; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (ritmo da formação e
  das bombas: fácil, normal, difícil), **B** muda a
  cota (2/3), **H** mostra a ajuda.
- Teclado: **O/P** move o canhão, **M** atira. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move, fogo atira.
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
| CG6 colorida (céu azul, invasores amarelos/vermelhos/verdes, canhão e tiro amarelos, bomba vermelha) | `81-invaders.wav/.cas` | `81-invaders-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `81-invaders-mono.wav/.cas` | `81-invaders-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `81-invaders-sg6.wav/.cas` | `81-invaders-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2CA3, CG6-BASIC $2E81, RG6
$2CC8, RG6-BASIC $2EA6, SG6 $2CF7, SG6-BASIC
$2ED5.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então as fileiras da formação
aparecem em vermelho e verde sobre o céu preto.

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
teclado, mover o canhão e atirar, piloto que mira
na coluna do invasor mais baixo desviando das
bombas e fecha as duas ondas da cota, bomba/pouso
tirando vida até zerar as vidas no difícil,
pausa/recomeçar/título, cota 3 e joystick
(inclusive o "baixo" em Q e onda completa pelo
joystick). Tudo verde: CG6 70/70, RG6 71/71
(checagem extra de preto sobre branco), SG6 70/70.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/81-invaders.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
