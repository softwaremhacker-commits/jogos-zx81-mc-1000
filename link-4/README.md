# Link 4 — ZX 81 para MC-1000 (sequência 220)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Prince Who Feared Nothing**. Não foi
confirmada edição ZX81/TS1000 desse título nas
buscas: é o conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Link 4**, de Celia Sims
(Gt Yarmouth), type-in para o ZX81 de 1K em
*Sinclair Programs*, maio de 1983, p. 29 (seção
ZX-81). Pela descrição da revista, é a versão do
jogo de salão para duas pessoas em que se colocam
quatro fichas em linha antes do adversário; a
armação é representada pelos números 1 a 8 e
digita-se o número da coluna desejada; as fichas
caem na posição e podem alinhar na horizontal,
na vertical ou na diagonal; o preto sempre
começa e a listagem não confere as linhas
vencedoras. O slug `link-4` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo as variantes
`link4` e `connect-4` e a fonte revista + edição
+ página); a pasta reservada
`the-prince-who-feared-nothing/` foi renomeada
para `link-4/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: em vez de dois jogadores, você
joga contra a CPU numa armação de 8 colunas por
6 fileiras, numeradas de 1 a 8 como no original.
Você sempre começa; a ficha cai até o fundo da
pilha da coluna escolhida e quem fechar quatro em
linha — horizontal, vertical ou diagonal — vence a
partida (a linha vencedora é destacada, ao
contrário da listagem original, que não conferia).
Cada ficha sua vale 10 pontos, a partida vencida
vale 150 e bônus do relógio restante (até 25), e o
empate vale 50. Há relógio por vez (30/25/15
segundos conforme o nível): estourar passa a vez
para a CPU. A CPU vencer uma partida custa uma
vida (3 no total).

- Cota de 3 ou 5 partidas vencidas; bônus de 100
  por vida restante.
- Título: **A** muda o nível (a CPU sorteia no
  fácil; fecha e bloqueia no normal; no difícil
  também arma três e evita entregar a vitória, e o
  relógio encurta: fácil, normal, difícil), **B**
  muda a cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor, **M** solta a
  ficha e **1** a **8** solta direto na coluna,
  como no original. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move o cursor, fogo
  solta a ficha.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fundo azul, suas fichas e textos amarelos, armação verde, fichas da CPU vermelhas) | `link-4.wav/.cas` | `link-4-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco; suas fichas cheias, as da CPU vazadas) | `link-4-mono.wav/.cas` | `link-4-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; suas fichas amarelas, armação verde, CPU vermelha pela cor por byte) | `link-4-sg6.wav/.cas` | `link-4-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30E4, CG6-BASIC $32C2, RG6
$3169, RG6-BASIC $3347, SG6 $3190, SG6-BASIC
$336E.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a ficha pode tingir-se
da cor da armação vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, cursor com O/P, dígito soltando
na coluna, resposta da CPU, piloto minimax que
vence a cota de 3 partidas, piloto ruim que perde
as 3 vidas no difícil, pausa/recomeçar/título,
cota 5 e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 64/64,
RG6 65/65 (checagem extra de preto sobre branco),
SG6 64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/link-4.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
