# Tombola — ZX 81 para MC-1000 (sequência 213)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Lazy
Spinner**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Tombola**, type-in para o ZX81 em
*Sinclair Programs*, setembro/outubro de 1982, p. 36
(seção ZX-81 da revista; autor não localizado nas
fontes consultadas). Título afim ao cogitado: o
tambor giratório do sorteio faz as vezes da roca da
fiandeira. O slug `tombola` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar, incluindo variantes com e sem
hífen); a pasta reservada `the-lazy-spinner/` foi
renomeada para `tombola/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

O tambor é uma arena 16×9 com 20 bolas numeradas
(de 1 a 20) e 8 pinos que bloqueiam a passagem. O
sorteio anuncia a bola da vez (vermelha na CG6, anel
verde na SG6): o apanhador tem de alcançá-la antes
de o tempo acabar. Bola pega vale +50 mais 2 por
segundo que sobrar; pisar numa bola errada custa 1
segundo. O tambor gira sozinho de tempos em tempos
e embaralha as bolas de lugar, com aviso piscando
antes do giro. Tempo esgotado custa uma vida (3 no
total) e sorteia outra bola.

- Cota de 8 ou 12 bolas pegas; bônus de 100 por
  vida restante e 25 por girada que sobrar.
- Título: **A** muda o nível (tempo por bola e
  ritmo do giro do tambor: fácil 20 s, normal 15 s,
  difícil 10 s), **B** muda a cota (8/12), **H**
  mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** gira o tambor na
  hora e embaralha as bolas (3 giradas, +1 a cada
  bola pega, teto de 3). A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo gira o tambor.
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
| CG6 colorida (tambor verde, bolas azuis com número amarelo, bola da vez vermelha, pinos amarelos) | `tombola.wav/.cas` | `tombola-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tombola-mono.wav/.cas` | `tombola-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; bola da vez é o anel verde, sem número) | `tombola-sg6.wav/.cas` | `tombola-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2DA1, CG6-BASIC $2F7F, RG6
$2DCB, RG6-BASIC $2FA9, SG6 $2D41, SG6-BASIC
$2F1F.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, as
bolas viram blocos amarelos sem número (a da vez é
o anel verde) e a cor é por byte, então o apanhador
aparece em vermelho sobre o tambor preto.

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
teclado, mover nas quatro direções, girar o tambor
com M, piloto que busca a bola da vez por BFS e
pega a cota de 8 bolas até vencer, tempo esgotado
tirando vida até zerar as vidas no difícil,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 72/72, RG6 73/73
(checagem extra de preto sobre branco), SG6 72/72.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/tombola.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
