# Dragon Crunch — ZX 81 para MC-1000 (sequência 195)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Clever
Elsie**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Dragon Crunch**, de DG Hockey,
type-in para o ZX81 em *Sinclair Programs*,
julho/agosto de 1982, p. 9 (The Type Fantastic
também o registra com autor, edição e página). O
slug `dragon-crunch` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `clever-elsie/` foi
renomeada para `dragon-crunch/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(dragão que mastiga), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o dragão no pasto cercado de pedras. Coma as
ovelhas que aparecem uma de cada vez: cada uma vale
+10 e devolve energia. A energia drena com o tempo
(a fome aperta) e, se zerar, você perde uma vida
(3 no total). Os cavaleiros perseguem o dragão; se
a lança encostar, perde uma vida também. O fogo
sai na direção em que o dragão olha, alcança 3
casas e atordoa o cavaleiro atingido (+25), com
uma espera entre um fogo e outro. A cada 5
ovelhas surge uma maçã dourada temporária (+50 e
energia extra).

- Cota de 12 ou 20 ovelhas; bônus de 200, mais 100
  por vida restante e 2 por ponto de energia que
  sobrar.
- Título: **A** muda o nível (ritmo do dragão e
  dos cavaleiros, dreno da fome e um terceiro
  cavaleiro no difícil: fácil/normal/difícil),
  **B** muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** solta fogo. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o dragão, fogo solta
  fogo.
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
| CG6 colorida (pasto verde, dragão e chama vermelhos, cavaleiros azuis, ovelha amarela) | `dragon-crunch.wav/.cas` | `dragon-crunch-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dragon-crunch-mono.wav/.cas` | `dragon-crunch-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `dragon-crunch-sg6.wav/.cas` | `dragon-crunch-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $34A3, CG6-BASIC $3681, RG6
$34CA, RG6-BASIC $36A8, SG6 $3336, SG6-BASIC $3514.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então blocos vizinhos podem tingir
uns aos outros.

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
teclado, movimento nas quatro direções, fogo
soltado com espera, piloto que come as ovelhas até
fechar a cota de 12 no fácil, derrota parado no
difícil (três cavaleiros zeram as vidas),
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q movendo o dragão, e o
piloto comendo uma ovelha pelo joystick). Tudo
verde: CG6 61/61, RG6 62/62 (checagem extra de
preto sobre branco), SG6 61/61. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/dragon-crunch.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
