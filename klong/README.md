# Klong — ZX 81 para MC-1000 (sequência 189)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Old
Beggar Woman**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Klong**, de W. Lewis, type-in para o
ZX81 de 16K em *Sinclair Programs*, setembro de
1983, p. 34 (sumário da revista; a Sinclair Library
também o registra como ZX81 16K). O slug `klong`
estava livre no catálogo, no repositório e na
sequência 189 (conferido antes de fixar e de novo
antes de escrever); a pasta reservada
`the-old-beggar-woman/` foi renomeada para `klong/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do original — limpar um barril
marca pontos, mover-se para a direita ao saltar
marca mais, e há um limite de saltos (20 no
original) — com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Os barris rolam da direita para a esquerda pela viga
inferior, lançados pelo Klong no alto. Salte por
cima deles: limpar um barril vale +10, ou +20 se
você estiver avançando para a direita durante o
salto. Barril que acerta custa uma vida (3 no
total). De tempos em tempos aparece uma estrela no
chão: apanhá-la vale +50 e +2 saltos.

- Cota de 12 ou 20 barris limpos, com saltos
  limitados (cota + 10); bônus de 100 por vida
  restante e 5 por salto que sobrar. Sem saltos e
  sem barril a caminho, a partida acaba.
- Título: **A** muda o nível (ritmo dos barris:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move, **A** ou **M** salta, **Z**
  desce rápido do salto. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move, cima ou fogo
  salta, baixo desce rápido.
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
| CG6 colorida (fundo verde, vigas azuis, barris vermelhos) | `klong.wav/.cas` | `klong-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `klong-mono.wav/.cas` | `klong-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `klong-sg6.wav/.cas` | `klong-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2AB1, CG6-BASIC $2C8F, RG6 $2AD8,
RG6-BASIC $2CB6, SG6 $2A51, SG6-BASIC $2C2F.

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
teclado, movimento e salto, piloto que salta os
barris avançando até fechar a cota de 12, derrota
parado diante dos barris no nível difícil,
pausa/recomeçar/título, cota 20 (30 saltos) e
joystick (inclusive o "baixo" em Q). Tudo verde:
CG6 64/64, RG6 65/65 (checagem extra de preto sobre
branco), SG6 64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/klong.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
