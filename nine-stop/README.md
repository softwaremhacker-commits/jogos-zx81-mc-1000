# Nine Stop — ZX 81 para MC-1000 (sequência 208)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Louse and the Flea**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é o
conto n. 30 dos Grimm, sem jogo ZX81 localizado
com esse nome.

Substituto: **Nine Stop**, de Brian Forsyth,
type-in para o ZX81 1K em *Sinclair Programs*,
setembro de 1984, p. 18. A descrição pública da
revista diz que o cursor corre rapidamente por uma
série de números e o jogador testa os reflexos
apertando "S" para pará-lo no número nove. O slug
`nine-stop` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada
`the-louse-and-the-flea/` foi renomeada para
`nine-stop/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

O cursor corre sozinho por três trilhas de
dígitos (0 a 9, repetidos, com defasagem entre as
trilhas). Pare o cursor bem em cima do **9**:
vale +100, mais 10 por nove seguido na sequência.
Parar no 8 ou no 0 é "quase": +25. Qualquer outra
parada é erro e zera a sequência. Cada parada
gasta uma ficha; sem fichas antes de fechar a
cota, perde. A velocidade do cursor aumenta um
pouco a cada acerto.

- Cota de 6 ou 10 acertos no nove; bônus de 10
  por ficha restante ao fechar a cota.
- Título: **A** muda o nível (velocidade do cursor
  e fichas: fácil/normal/difícil), **B** muda a
  cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** inverte o sentido do cursor,
  **A/Z** troca de trilha, **M** ou **S** para o
  cursor (S é a tecla do original). A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita inverte o sentido,
  cima/baixo troca de trilha, fogo para o cursor.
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
| CG6 colorida (fundo verde, trilhas amarelas com dígitos azuis, nove e cursor vermelhos) | `nine-stop.wav/.cas` | `nine-stop-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `nine-stop-mono.wav/.cas` | `nine-stop-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, dígito amarelo em interior preto e nove vermelho) | `nine-stop-sg6.wav/.cas` | `nine-stop-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2982, CG6-BASIC $2B60, RG6
$29A1, RG6-BASIC $2B7F, SG6 $2B3B, SG6-BASIC $2D19.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e os
dígitos das trilhas usam glifos 3×3 próprios (a
fonte 3×5 comprimida virava bloco sólido).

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
teclado, inversão de sentido e troca de trilha,
piloto que para no 8 (quase, +25, ficha gasta) e
depois no nove até fechar a cota de 6 com bônus,
derrota no difícil gastando as fichas parando no
5, tecla S do original, pausa/recomeçar/título,
cota 10 e joystick (inclusive o "baixo" em Q
trocando de trilha e o fogo acertando o nove).
Tudo verde: CG6 69/69, RG6 70/70 (checagem extra de
preto sobre branco), SG6 69/69. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/nine-stop.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
