# Hopping Stones — ZX 81 para MC-1000 (sequência 207)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Nixie of the Mill Pond**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Hopping Stones**, de Peter Sansom,
type-in para o ZX81 em *Sinclair Programs*, agosto
de 1985, p. 28 (The Type Fantastic também o registra
com autor, edição e página). O slug
`hopping-stones` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-nixie-of-the-mill-pond/` foi
renomeada para `hopping-stones/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pular pedras), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O sapo atravessa o lago pulando de pedra em pedra,
da margem esquerda até a bandeira da outra margem.
Cada travessia vale +50 mais o tempo que sobrar, e
um lago novo se forma. Pedra comum afunda se você
ficar nela; pedra rachada afunda em metade do
tempo; vitória-régia é firme e não afunda. Cair na
água, afundar com a pedra ou ficar sem tempo perde
uma vida (3 no total) e o sapo renasce na margem.
Uma mosca espera numa pedra de cada lago: comê-la
vale +25.

- Cota de 6 ou 10 travessias; bônus de 100 por vida
  restante e 5 por segundo que sobrar na última.
- Título: **A** muda o nível (tempo da pedra e da
  travessia: fácil 45 s, normal 35 s, difícil 25 s),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** pula para os lados, **A/Z** sobe
  e desce, **M** é o pulo longo de duas casas na
  direção olhada (por cima da água). A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções pulam, fogo é o pulo longo.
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
| CG6 colorida (lago azul, pedras amarelas, sapo vermelho, margens verdes) | `hopping-stones.wav/.cas` | `hopping-stones-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco: pedras pretas na água branca) | `hopping-stones-mono.wav/.cas` | `hopping-stones-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `hopping-stones-sg6.wav/.cas` | `hopping-stones-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FE6, CG6-BASIC $31C4, RG6
$3017, RG6-BASIC $31F5, SG6 $2F49, SG6-BASIC $3127.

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
teclado, pulos nas quatro direções, queda na água
perdendo vida, piloto que atravessa o lago comendo
a mosca até fechar a cota de 6, derrota ficando na
pedra até ela afundar e zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 com pulo longo e
joystick (inclusive o "baixo" em Q movendo o sapo e
uma travessia inteira no joystick). Tudo verde: CG6
67/67, RG6 68/68 (checagem extra de preto sobre
branco), SG6 67/67. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/hopping-stones.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
