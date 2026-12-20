# Cash Accumulator — ZX 81 para MC-1000 (sequência 198)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Pink**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm (O Cravo), sem jogo ZX81 localizado com
esse nome.

Substituto: **Cash Accumulator**, de Maurice
Gibbs, type-in para o ZX81 em *Sinclair Programs*,
julho de 1984, p. 20 (seção ZX-81 da revista; The
Type Fantastic também o registra com autor, edição
e página). O slug `cash-accumulator` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-pink/` foi
renomeada para `cash-accumulator/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(acumulador de dinheiro), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Some moedas até fechar o alvo exato: as pilhas são
de 1, 2, 5, 10, 20 e 50, cada uma com estoque
limitado por rodada (o número embaixo da moeda; na
SG6, os pontinhos). Fechar exato vale +50 mais os
segundos que sobrarem no relógio da rodada.
Passar do alvo ou zerar o relógio custa uma vida
(3 no total) e recomeça a soma. A pilha **X**
limpa a soma e devolve as moedas ao estoque,
custando 5 segundos; a pilha **?** aponta a maior
moeda que ainda cabe, custando 3 segundos.

- Cota de 8 ou 14 alvos fechados; bônus de 100
  por vida restante ao fechar a cota.
- Título: **A** muda o nível (fácil: alvo menor,
  estoque 9, 60 s; normal: estoque 6, 45 s;
  difícil: alvo maior, estoque 6, 30 s), **B**
  muda a cota (8/14), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** põe a moeda (ou usa
  a pilha X/?). A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo põe a
  moeda.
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
| CG6 colorida (balcão verde, pilhas azuis, moedas vermelhas com valor em amarelo) | `cash-accumulator.wav/.cas` | `cash-accumulator-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco; cursor e dica pela grossura da moldura) | `cash-accumulator-mono.wav/.cas` | `cash-accumulator-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, valor em interior preto, estoque em pontinhos) | `cash-accumulator-sg6.wav/.cas` | `cash-accumulator-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3133, CG6-BASIC $3311, RG6
$315F, RG6-BASIC $333D, SG6 $3198, SG6-BASIC $3376.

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
teclado, cursor nas quatro direções, moeda na soma
baixando o estoque, dica apontando a pilha e
custando tempo, limpa zerando a soma e devolvendo o
estoque, piloto fechando alvos exatos até a cota de
8, estouro perdendo vidas até a derrota no difícil,
pausa/recomeçar/título, cota 14 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 75/75, RG6 76/76 (checagem extra de
preto sobre branco), SG6 75/75. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (na SG6 o valor fica em
interior preto para não sumir na cor por byte dos
blocos, e o snapshot espera o HUD terminar de
desenhar).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/cash-accumulator.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker (cursor e dica só redesenham a moldura
  da pilha).
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
