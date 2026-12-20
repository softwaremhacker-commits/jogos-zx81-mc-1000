# Gunsight — ZX 81 para MC-1000 (sequência 188)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Drummer**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, e o único
"Drummer" ZX81 localizado é o software do acessório
musical MUZIX 81, não um jogo.

Substituto: **Gunsight**, type-in ZX81 em *Sinclair
Programs*, maio de 1983, p. 33 (seção ZX-81 do
sumário da edição). O slug `gunsight` estava livre
no catálogo, no repositório e na sequência 188
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-drummer/` foi
renomeada para `gunsight/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada: a mecânica foi recriada a partir do título
(mira de arma), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Mira móvel numa grade de 16x11 e 5 alvos deslizando
na horizontal, cada um na sua fileira. Acerte o alvo
com a mira sobre ele ou encostada nele (tolerância
de 1 célula ao lado): alvo comum vale +100 e o
dourado, que aparece de vez em quando, +250. De vez
em quando cruza uma ave azul protegida: atingi-la
custa -150. A munição e o tempo (120 segundos) são
limitados; acabar qualquer um antes da cota encerra
a partida.

- Cota de 10 alvos com 24 tiros ou 16 alvos com 36
  tiros; bônus de 20 por tiro restante e 5 por
  segundo restante.
- Título: **A** muda o nível (ritmo dos alvos:
  fácil/normal/difícil), **B** muda a cota (10/16),
  **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move a mira, **M** atira. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem a mira, fogo atira.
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
| CG6 colorida (campo verde, alvos vermelhos, ave azul) | `gunsight.wav/.cas` | `gunsight-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gunsight-mono.wav/.cas` | `gunsight-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `gunsight-sg6.wav/.cas` | `gunsight-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2AC8, CG6-BASIC $2CA6, RG6 $2AEB,
RG6-BASIC $2CC9, SG6 $2B8E, SG6-BASIC $2D6C.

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
teclado, movimento da mira nas quatro direções,
tiro, piloto que persegue os alvos até fechar a cota
de 10, derrota sem munição, pausa/recomeçar/título,
cota 16 e joystick (inclusive o "baixo" em Q). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de preto
sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; o preview mono foi
conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/gunsight.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
