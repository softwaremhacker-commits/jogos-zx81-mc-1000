# Checka Puzzle — ZX 81 para MC-1000 (sequência 199)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
White Bride and the Black One**. Não foi confirmada
edição ZX81/TS1000 distinta desse título nas
buscas: é conto dos Grimm, sem jogo ZX81 localizado
com esse nome.

Substituto: **Checka Puzzle**, de Robert Street,
type-in para o ZX81 em *Sinclair Programs*, abril
de 1985, p. 38 (The Type Fantastic também o
registra com autor, edição e página). O slug
`checka-puzzle` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-white-bride-and-the-black-one/` foi
renomeada para `checka-puzzle/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(damas/puzzle), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Dama solitária em tabuleiro 8×8: você move o
cursor até a casa de destino e joga. Passo diagonal
de 1 casa anda sem capturar; salto diagonal de 2
casas por cima de uma peça inimiga, pousando na
casa vazia atrás dela, captura a peça (+50). A peça
dourada vale +100 a mais e capturas seguidas sem
passo no meio somam combo (+10 por elo além do
primeiro). Cada lance jogado gasta 1 dos lances do
nível; lance inválido só conta erro. Sem lances,
perde uma vida (3 no total), o tabuleiro recomeça
e os pontos da tentativa se perdem.

- Cota de 6 ou 9 capturas; bônus de 100 por vida
  restante e 10 por lance que sobrar.
- Título: **A** muda o nível (lances extras além da
  cota: fácil +8, normal +5, difícil +2), **B** muda
  a cota (6/9), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** joga na casa do
  cursor. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo joga.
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
| CG6 colorida (fundo verde, casas amarelas/azuis, peças inimigas vermelhas, dourada de centro amarelo, dama verde de coroa amarela) | `checka-puzzle.wav/.cas` | `checka-puzzle-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `checka-puzzle-mono.wav/.cas` | `checka-puzzle-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, casas azuis/pretas, peças sólidas: inimiga vermelha, dourada amarela, dama verde) | `checka-puzzle-sg6.wav/.cas` | `checka-puzzle-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B61, CG6-BASIC $2D3F, RG6
$2BDC, RG6-BASIC $2DBA, SG6 $2BA2, SG6-BASIC $2D80.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, as peças são sólidas (sem
centro de outra cor) e a casa escura é preta para o
xadrez continuar legível.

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
teclado, cursor nas quatro direções, lance inválido
contando erro sem gastar lance, piloto que captura
pela cadeia (combo e peça dourada) até fechar a cota
de 6, passo quebrando o combo, derrota gastando os
lances até zerar as vidas no difícil, pausa/
recomeçar/título, cota 9 com captura completa e
joystick (inclusive o "baixo" em Q movendo o
cursor). Tudo verde: CG6 79/79, RG6 80/80 (checagem
extra de preto sobre branco), SG6 79/79. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente (na SG6 as peças são
sólidas e a casa escura é preta, para não sumirem na
cor por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/checka-puzzle.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
