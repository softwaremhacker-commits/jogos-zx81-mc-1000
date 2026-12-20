# Troopship — ZX 81 para MC-1000 (sequência 202)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Seven
at One Blow**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm (o alfaiate valente), sem jogo
ZX81 localizado com esse nome.

Substituto: **Troopship** (Alien Troopship), de
Barry Bayley, type-in para o 1K ZX81 em *Sinclair
Programs*, setembro de 1984, p. 17 (seção ZX-81
da revista; The Type Fantastic registra edição e
página e a revista traz autor e descrição). O
slug `troopship` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `seven-at-one-blow/` foi renomeada para
`troopship/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do
título e da descrição pública (naves-transporte
alienígenas descem uma a uma para pousar e
desembarcar guerreiros; lance um míssil e guie-o
até a nave), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Uma nave-transporte por vez cruza o céu descendo
em direção ao solo. Lance o míssil da base e
guie-o durante o voo até acertar a nave: abatida
vale +100 e a cada 5ª nave, dourada, vale +250.
Se a nave pousar, desembarca guerreiros no chão
e você perde uma vida (3 no total).

- Cota de 8 ou 14 naves abatidas; bônus de 100
  por vida restante ao fechar a cota.
- Título: **A** muda o nível (velocidade e ritmo
  de descida da nave: fácil/normal/difícil), **B**
  muda a cota (8/14), **H** mostra a ajuda.
- Teclado: **M** lança o míssil, **O/P** guia
  para a esquerda/direita durante o voo. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita guiam o míssil,
  fogo lança.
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
| CG6 colorida (céu azul, nave vermelha, míssil amarelo, base azul) | `troopship.wav/.cas` | `troopship-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `troopship-mono.wav/.cas` | `troopship-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `troopship-sg6.wav/.cas` | `troopship-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2ADF, CG6-BASIC $2CBD, RG6
$2B02, RG6-BASIC $2CE0, SG6 $2B4E, SG6-BASIC $2D2C.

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
teclado, lançar o míssil, guiar com O/P, piloto que
guia o míssil até abater as naves e fechar a cota
de 8 (5ª dourada valendo +250 e bônus conferidos),
pouso custando vida com guerreiros desembarcados,
derrota com três pousos no difícil, pausa/
recomeçar/título, cota 14 e joystick (inclusive o
"baixo" em Q). Tudo verde: CG6 65/65, RG6 66/66
(checagem extra de preto sobre branco), SG6 65/65.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/troopship.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
