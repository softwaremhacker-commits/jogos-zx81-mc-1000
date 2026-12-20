# Hoppit — ZX 81 para MC-1000 (sequência 206)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Sack**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Hoppit**, de Mark McLeod, type-in
para o ZX81 em *Sinclair Programs*, janeiro de
1984, p. 16 (The Type Fantastic o registra com
autor, edição e página, como jogo de ZX81). O slug
`hoppit` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar e de
novo antes de escrever); a pasta reservada
`the-sack/` foi renomeada para `hoppit/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pular), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Corrida de saco em 4 raias: pule para a frente
metro a metro, mude de raia para desviar das
pedras e poças e chegue à cota antes do rival, que
pula sozinho na faixa de cima. Cair numa pedra ou
poça custa uma vida (3 no total) e volta ao início
do trecho; se o rival chegar antes, também custa
uma vida. Estrela vale +50 e devolve fôlego; cada
metro novo vale +10.

- Cota de 28 ou 42 metros (trechos de 14);
  bônus de 100 por vida restante e 10 por fôlego
  que sobrar.
- Título: **A** muda o nível (ritmo do rival,
  fôlego inicial e obstáculos: fácil/normal/
  difícil), **B** muda a cota (28/42), **H** mostra
  a ajuda.
- Teclado: **O/P** pula para trás e para a frente,
  **A/Z** muda de raia, **M** é o salto grande de
  2 metros (gasta 1 de fôlego, passa por cima do
  obstáculo). A tecla **Q** é inerte no teclado (é
  o "baixo" do joystick 1).
- Joystick 1: direções pulam, fogo é o salto
  grande.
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
| CG6 colorida (gramado verde, saco amarelo com camisa azul, pedras e rival vermelhos, poças azuis, estrelas amarelas) | `hoppit.wav/.cas` | `hoppit-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hoppit-mono.wav/.cas` | `hoppit-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `hoppit-sg6.wav/.cas` | `hoppit-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2DD1, CG6-BASIC $2FAF, RG6
$2DF4, RG6-BASIC $2FD2, SG6 $2DE2, SG6-BASIC $2FC0.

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
teclado, pulos nas quatro direções, salto grande
gastando fôlego, piloto BFS desviando de pedra e
poça até fechar a cota de 28 sem cair, queda
custando vida e voltando ao início do trecho,
derrota caindo até zerar as vidas no difícil,
pausa/recomeçar/título, cota 42 e joystick
(inclusive o "baixo" em Q mudando de raia e o fogo
no salto grande). Tudo verde: CG6 71/71, RG6 72/72
(checagem extra de preto sobre branco), SG6 71/71.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/hoppit.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
