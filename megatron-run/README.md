# Megatron Run — ZX 81 para MC-1000 (sequência 214)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Thief
and His Master**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Megatron Run**, type-in para o ZX81 16K em
*Sinclair Programs*, setembro de 1984, p. 17 (autor não
localizado nas fontes consultadas; a descrição pública
fala da nave vista em perspectiva). Título afim ao
cogitado: a fuga do ladrão vira a corrida da nave. O
slug `megatron-run` estava livre no catálogo, no
repositório e nas sequências (conferido antes de fixar,
incluindo variantes com e sem hífen); a pasta reservada
`the-thief-and-his-master/` foi renomeada para
`megatron-run/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e
da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Corredor em perspectiva 16×9: a nave fica nas fileiras
de baixo e atira nos inimigos que descem do fundo
derivando rumo à coluna dela. Nave destruída vale +50
mais 5 por fileira (quanto mais perto, mais pontos).
Inimigo que passa pelo fundo ou colide com a nave
gasta o escudo (começa com 1, +1 a cada 6 naves
destruídas, teto de 3) ou, sem escudo, uma das 3
vidas.

- Cota de 12 ou 20 naves destruídas; bônus de 100 por
  vida restante e 25 por escudo que sobrar.
- Título: **A** muda o nível (ritmo de nascimento e de
  descida dos inimigos: fácil, normal, difícil), **B**
  muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** atira. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo atira.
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
| CG6 colorida (espaço azul, nave e textos amarelos, inimigos vermelhos, paredes verdes) | `megatron-run.wav/.cas` | `megatron-run-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `megatron-run-mono.wav/.cas` | `megatron-run-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; inimigo é o bloco verde, nave amarela) | `megatron-run-sg6.wav/.cas` | `megatron-run-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D18, CG6-BASIC $2EF6, RG6
$2D41, RG6-BASIC $2F1F, SG6 $2D36, SG6-BASIC
$2F14.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos e a
cor é por byte, então a nave aparece em amarelo sobre
o fundo preto e o inimigo em verde.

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
teclado, mover nas quatro direções, atirar com M,
piloto que alinha a nave com o inimigo mais próximo e
destrói a cota de 12 naves até vencer, escudo
segurando o primeiro impacto no difícil, impactos
tirando as vidas até zerar, pausa/recomeçar/título,
cota 20 e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 70/70, RG6
71/71 (checagem extra de preto sobre branco), SG6
70/70. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/megatron-run.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
