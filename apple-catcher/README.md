# Apple Catcher — ZX 81 para MC-1000 (sequência 201)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Bluebeard**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, e o jogo
localizado com esse nome é *Duke Bluebeard's Castle*,
do ZX Spectrum (1985), sem edição ZX81.

Substituto: **Apple Catcher**, de A Murray, type-in
para o ZX81 em *ZX Computing*, abril/maio de 1984,
p. 93 (The Type Fantastic registra autor, edição e
página). O slug `apple-catcher` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar); a pasta reservada `bluebeard/` foi
renomeada para `apple-catcher/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pegar maçãs), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Sob a macieira, mova a cesta para pegar as maçãs que
caem: maçã comum vale +10, dourada +50. Maçã podre
(verde na CG6, azul na SG6, faixa branca na RG6) na
cesta custa uma vida — deixe-a cair no chão e ganhe
+5. Maçã boa no chão também custa uma vida (3 no
total). Rajadas de vento empurram as maçãs de lado.

- Cota de 12 ou 20 maçãs pegas; bônus de 100 por
  vida restante.
- Título: **A** muda o nível (fácil: 3 maçãs caindo;
  normal: 4; difícil: 5 e queda mais rápida), **B**
  muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move a cesta, **M** abre a rede
  larga por instantes (depois entra em recarga, o
  HUD mostra REDEOK quando pronta). A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move a cesta, fogo
  abre a rede.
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
| CG6 colorida (céu azul, copa e chão verdes, maçãs vermelhas, dourada amarela, podre verde) | `apple-catcher.wav/.cas` | `apple-catcher-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco; dourada com miolo branco, podre com faixa branca) | `apple-catcher-mono.wav/.cas` | `apple-catcher-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `apple-catcher-sg6.wav/.cas` | `apple-catcher-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2965, CG6-BASIC $2B43, RG6
$29F6, RG6-BASIC $2BD4, SG6 $2A7F, SG6-BASIC $2C5D.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte (a copa sai listrada e letras vizinhas
podem herdar a cor da linha de baixo).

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
teclado, cesta O/P, rede abre/fecha com recarga,
piloto que pega as maçãs boas fugindo das podres até
fechar a cota de 12, derrota parado no difícil até
zerar as vidas, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q sem mover a
cesta). Tudo verde: CG6 66/66, RG6 67/67 (checagem
extra de preto sobre branco), SG6 66/66. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/apple-catcher.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
