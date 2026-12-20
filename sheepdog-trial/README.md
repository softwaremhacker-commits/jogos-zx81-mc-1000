# Sheepdog Trial — ZX 81 para MC-1000 (sequência 220)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Sole**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Sheepdog Trial**, de Guy Morgan
(Mid-Glamorgan), type-in para o ZX81 em
*ZX Computing*, abril/maio de 1983, pp. 36-37.
Pela descrição da revista, o jogador reúne as
ovelhas com o cão pastor. O slug
`sheepdog-trial` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página; distinto de Sheepdog
e de Sheep Roundup, já convertidos); a pasta
reservada `the-sole/` foi renomeada para
`sheepdog-trial/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o cão pastor anda por um
pasto de 16×9 casas e empurra 5 ovelhas, que
fogem dele e pastam ao acaso, pelo portão de
3 fileiras do curral na borda direita — cada
ovelha recolhida vale +100 e o rebanho completo
+200 e bônus do tempo restante (até 50). O latido
(3 cargas no início) empurra as ovelhas próximas
e espanta o lobo que surge no pasto depois de
alguns segundos e caça as ovelhas soltas
(espantá-lo vale +50); se o lobo pega uma ovelha
ou o tempo acaba (80/67/55 segundos conforme o
nível), perde-se uma vida (3 no total) e o
rebanho recomeça. Fardos de feno (3 por rebanho)
valem +25 e recarregam um latido; poças de lama
atrasam o cão e as ovelhas não entram nelas;
cercas espalhadas pelo pasto bloqueiam a passagem.

- Cota de 3 ou 5 provas (rebanhos completos);
  bônus de 100 por vida restante e 10 por carga
  de latido que sobrar.
- Título: **A** muda o nível (velocidade das
  ovelhas e do lobo e tempo do rebanho: fácil,
  normal, difícil), **B** muda a cota (3/5),
  **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce o cão, **M** late. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o cão, fogo late.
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
| CG6 colorida (pasto verde, ovelhas e textos amarelos, cão e feno vermelhos, lobo e lama azuis) | `sheepdog-trial.wav/.cas` | `sheepdog-trial-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sheepdog-trial-mono.wav/.cas` | `sheepdog-trial-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; ovelhas amarelas, cão vermelho e lobo azul pela cor por byte) | `sheepdog-trial-sg6.wav/.cas` | `sheepdog-trial-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3DC0, CG6-BASIC $3F9E, RG6
$3DE4, RG6-BASIC $3FC2, SG6 $3C74, SG6-BASIC
$3E52.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cerca pode tingir a
casa vizinha do curral).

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
inerte no teclado, mover o cão nas quatro
direções, latido com M, piloto que se põe do lado
oposto ao portão, empurra as 5 ovelhas de cada
rebanho (latindo se o lobo chega perto) até
cumprir a cota de 3 provas e vencer, tempo curto
no difícil, lobo pegando ovelha até zerar as
vidas, pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 68/68, RG6 69/69
(checagem extra de preto sobre branco), SG6
68/68. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/sheepdog-trial.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
