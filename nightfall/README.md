# Nightfall — ZX 81 para MC-1000 (sequência 199)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Fundevogel**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Nightfall**, de Tim Rogers, type-in
para o ZX81 em *Sinclair Programs*, maio/junho de
1982, p. 14 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `nightfall` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `fundevogel/` foi
renomeada para `nightfall/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(o cair da noite), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A noite cai sobre a vila e você é o acendedor de
lampióes: percorra as ruas entre as casas e acenda
os lampióes apagados antes de o óleo da sua
lanterna acabar. Cada passo gasta 1 de óleo;
acender um lampião vale +50 e repõe +8 de óleo, e
as latas de óleo espalhadas repõem +20 (+25
pontos). Três morcegos perseguem você pelas ruas —
o toque custa uma vida (3 no total) e você volta
ao início da rua. Sem óleo, também perde uma vida.

- Cota de 6 ou 10 lampióes; bônus de 100 por vida
  restante e 5 por ponto de óleo que sobrar.
- Título: **A** muda o nível (óleo inicial
  110/90/70 e ritmo dos morcegos:
  fácil/normal/difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** acende o lampião (ou solta um
  sinalizador, 3 por partida, que atordoa os
  morcegos próximos por alguns passos, +10 por
  morcego). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem, fogo acende/sinaliza.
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
| CG6 colorida (noite azul, lampióes e lua amarelos, morcegos e telhados vermelhos, casas verdes) | `nightfall.wav/.cas` | `nightfall-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `nightfall-mono.wav/.cas` | `nightfall-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `nightfall-sg6.wav/.cas` | `nightfall-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $319E, CG6-BASIC $337C, RG6
$31C1, RG6-BASIC $339F, SG6 $314B, SG6-BASIC $3329.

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
teclado, movimento nas quatro direções gastando
óleo, sinalizador, piloto BFS que acende os
lampióes até fechar a cota de 6, derrota no difícil
perdendo as vidas, pausa/recomeçar/título, cota 10
e joystick (inclusive o "baixo" em Q movendo o
acendedor). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/nightfall.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
