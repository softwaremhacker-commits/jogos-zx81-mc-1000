# Satellite Collector — ZX 81 para MC-1000 (sequência 225)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Fox and the Crow**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Satellite Collector**, de Ian
Dando, type-in para o ZX81 16K em *Sinclair
Programs*, julho de 1984, p. 12 (no sumário,
"Satellite Collection"). Pela descrição da
revista, viaja-se pelo espaço na nave coletando
satélites ao passar sobre eles; combustível
extra ao atingir os depósitos; campos de força
surgem de tempos em tempos com uma só abertura
para passar; sem combustível ou batendo no
campo de força, o jogo acaba. O slug
`satellite-collector` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, incluindo a variante
`satellite-collection`, slug com/sem hífen e a
fonte revista + edição + página); a pasta
reservada `the-fox-and-the-crow/` foi renomeada
para `satellite-collector/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a nave voa pelo espaço
16x8 com asteroides que barram o passo. Passar
sobre o satélite vale 50 pontos e cumpre a
cota; passar sobre o depósito dá +35 de
combustível e 10 pontos. O combustível drena
com o tempo (o nível manda no ritmo) e zerar
custa uma das 3 vidas, como bater no campo de
força, que surge de tempos em tempos numa
coluna com uma só abertura, se forma piscando
antes de ficar letal e some sozinho. Na metade
da cota os campos vêm mais seguido. **M**/fogo
liga o escudo por 5 de combustível: atravessar
o campo com ele rompe o campo e vale 25
pontos. Bônus de 100 por vida restante e 2 por
combustível que sobrar.

- Cota de 8 ou 12 satélites; bônus de 100 por
  vida restante e 2 por combustível restante.
- Título: **A** muda o nível (ritmo do dreno:
  fácil, normal, difícil), **B** muda a cota
  (8/12), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** liga o escudo. A tecla **Q**
  é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo liga o
  escudo.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (espaço azul, nave amarela, satélite e campo vermelhos, depósitos e asteroides verdes) | `satellite-collector.wav/.cas` | `satellite-collector-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `satellite-collector-mono.wav/.cas` | `satellite-collector-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; espaço azul e asteroides verdes pela cor por byte) | `satellite-collector-sg6.wav/.cas` | `satellite-collector-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2E63, CG6-BASIC
$3041, RG6 $2E86, RG6-BASIC $3064, SG6 $2E49,
SG6-BASIC $3027.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor da nave ou de
um asteroide pode tingir a casa vizinha).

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
inerte no teclado, mover nas quatro direções,
escudo custando combustível, piloto em busca em
largura que coleta satélites e depósitos
desviando de asteroides e do campo de força
pela abertura até cumprir a cota de 8 e vencer,
campos acelerando na metade da cota, ficar sem
combustível até zerar as vidas, pausa/
recomeçar/título, cota 12 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 69/69, RG6 70/70 (checagem extra
de preto sobre branco), SG6 69/69. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/satellite-collector.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
