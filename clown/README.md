# Clown — ZX 81 para MC-1000 (sequência 206)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Old
Man and His Grandson**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Clown** (The Clown), de David Read,
type-in para o ZX81 16K em *Sinclair Programs*,
junho de 1984, p. 5. O slug `clown` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever; Cedric
the Clown, da sequência 165, é outro título); a pasta
reservada `the-old-man-and-his-grandson/` foi
renomeada para `clown/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública (20 perguntas de soma ou
subtração; acerto desenha o palhaço sorrindo, erro o
palhaço triste), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

No picadeiro, o palhaço mostra uma conta de soma ou
subtração e quatro balões com respostas. Mova o
cursor até o balão certo e escolha: acerto vale +50
e o palhaço sorri; erro ou tempo esgotado custa uma
vida (3 no total) e o palhaço fica triste. Três
acertos seguidos valem +30 extras.

- Cota de 10 ou 20 acertos (20 é o total de
  perguntas do original); bônus de 100 por vida
  restante e 100 se terminar sem erros.
- Título: **A** muda o nível (faixa dos números e
  tempo por pergunta: fácil até 20 e 30 s, normal
  até 50 e 20 s, difícil até 99 e 15 s), **B** muda
  a cota (10/20), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** escolhe o balão. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo escolhe
  o balão.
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
| CG6 colorida (picadeiro verde, cortinas e nariz vermelhos, balões azuis, rosto amarelo) | `clown.wav/.cas` | `clown-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `clown-mono.wav/.cas` | `clown-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, números em interior preto) | `clown-sg6.wav/.cas` | `clown-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3167, CG6-BASIC $3345, RG6
$31E8, RG6-BASIC $33C6, SG6 $3264, SG6-BASIC $3442.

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
versões: opções de nível/cota, ajuda, balão certo
presente e balões distintos, Q inerte no teclado,
cursor nas quatro direções, acerto +50 com o palhaço
sorrindo, bônus de sequência, piloto respondendo
certo até fechar a cota de 10, erro custando vida
com o palhaço triste, derrota gastando as vidas no
difícil, pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 73/73, RG6 74/74 (checagem extra de preto
sobre branco), SG6 73/73. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/clown.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
