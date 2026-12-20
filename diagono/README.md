# Diagono — ZX 81 para MC-1000 (sequência 190)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Giant's Toy**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Diagono**, de Andrew Key, type-in para
o ZX81 em *Sinclair Programs*, maio de 1983, p. 21
(índice The Type Fantastic e sumário da revista). O
slug `diagono` estava livre no catálogo, no
repositório e na sequência 190 (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-giants-toy/` foi renomeada para
`diagono/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(diagonal), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

A peça anda **sempre na diagonal** pelo tabuleiro e
ricocheteia nas paredes; você só escolhe o sentido
de cada eixo. Apanhe as gemas (+10) até fechar a
cota. Três espinhos também andam na diagonal: se um
deles cair na sua casa, custa uma vida (3 no total).
De tempos em tempos aparece uma estrela: apanhá-la
vale +50 e congela os espinhos por alguns segundos.

- Cota de 10 ou 16 gemas; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (ritmo da peça e dos
  espinhos: fácil/normal/difícil), **B** muda a cota
  (10/16), **H** mostra a ajuda.
- Teclado: **O/P** escolhe o sentido do eixo x,
  **A/Z** o do eixo y, **M** inverte o eixo y. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: as direções escolhem os sentidos dos
  eixos e o fogo inverte o eixo y.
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
| CG6 colorida (fundo verde, peça amarela, gemas vermelhas, espinhos azuis) | `diagono.wav/.cas` | `diagono-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `diagono-mono.wav/.cas` | `diagono-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `diagono-sg6.wav/.cas` | `diagono-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B67, CG6-BASIC $2D45, RG6 $2B8A,
RG6-BASIC $2D68, SG6 $2B83, SG6-BASIC $2D61.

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
teclado, eixos e inversão do eixo y, piloto que mira
nas gemas até fechar a cota de 10, derrota
perseguindo os espinhos no nível difícil,
pausa/recomeçar/título, cota 16 e joystick
(inclusive o "baixo" em Q). Tudo verde:
CG6 60/60, RG6 61/61 (checagem extra de preto sobre
branco), SG6 60/60. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/diagono.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
