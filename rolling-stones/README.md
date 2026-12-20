# Rolling Stones — ZX 81 para MC-1000 (sequência 207)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Tailor in Heaven**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Rolling Stones**, de Richard Turner,
type-in para o ZX81 de 16K em *Sinclair Programs*,
junho de 1984, pp. 13–14 (seção ZX-81 da revista;
o homem fica no pé da colina e apara no saco as
pedras que rolam, com as teclas 5 e 8). O slug
`rolling-stones` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-tailor-in-heaven/`
foi renomeada para `rolling-stones/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

As pedras rolam do topo da colina e caem em
colunas sorteadas; corra para baixo delas e apare
cada uma no saco. Pedra aparada vale +25, a
dourada (rara) vale +50; pedra que bate no chão
tira uma vida (3 no total). Adaptações declaradas:
várias pedras ao mesmo tempo, pedra dourada, 3
vidas (no original uma pedra perdida encerra a
partida), cota e o saco largo do fogo.

- Cota de 12 ou 20 pedras aparadas; bônus de 100
  por vida restante ao fechar a cota.
- Título: **A** muda o nível (velocidade de queda
  e intervalo das pedras: fácil/normal/difícil),
  **B** muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move o homem, **M** abre o
  saco largo por um tempo (com espera para repetir).
  A tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: esquerda/direita move, fogo abre o
  saco largo.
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
| CG6 colorida (colina verde, homem azul, pedras vermelhas, saco e dourada amarelos) | `rolling-stones.wav/.cas` | `rolling-stones-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rolling-stones-mono.wav/.cas` | `rolling-stones-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `rolling-stones-sg6.wav/.cas` | `rolling-stones-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $28A0, CG6-BASIC $2A7E, RG6
$28C3, RG6-BASIC $2AA1, SG6 $289E, SG6-BASIC $2A7C.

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
versões: opções de nível/cota, ajuda, prepare, Q
inerte no teclado, homem para os dois lados, saco
largo, piloto que apara as pedras até fechar a cota
de 12, derrota fugindo das pedras no difícil até
zerar as vidas, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q). Tudo verde:
CG6 65/65, RG6 66/66 (checagem extra de preto sobre
branco), SG6 65/65. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/rolling-stones.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
