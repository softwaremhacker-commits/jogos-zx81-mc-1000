# Fall Through — ZX 81 para MC-1000 (sequência 175)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Garden of Paradise**. Não
foi confirmada edição ZX81/TS1000 desse título nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff, The Type
Fantastic): é conto de Hans Christian Andersen, sem jogo ZX81 localizado.

Substituto: **Fall Through**, type-in da seção ZX-81 de *Sinclair
Programs*, agosto de 1983, p. 39 (sumário da edição). O slug
`fall-through` estava livre no catálogo, no repositório e na sequência
175 (conferido antes de fixar e de novo antes de escrever); a pasta
reservada `the-garden-of-paradise/` foi renomeada para `fall-through/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. Quatro plataformas com um vão de 2 células sobem sem parar;
o boneco anda sobre elas, cai pelos vãos (+50 por vão, uma vez por
plataforma) e pula 2 células para se reposicionar. Quem ficar em cima da
plataforma sobe junto com ela: ser empurrado até o teto de espinhos custa
uma vida (3 no total). O chão é seguro, mas as plataformas que nascem
nele empurram o boneco para cima de novo. A subida acelera a cada vão.

- Cota de 8 ou 12 vãos atravessados; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo da subida: fácil/normal/difícil),
  **B** muda a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** anda, **A** ou **M** pula, **Z** cai rápido. A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: lados andam, cima ou fogo pula, baixo cai rápido.
- Quem começa a partida escolhe o controle (ENTER/M = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, plataformas verdes) | `fall-through.wav/.cas` | `fall-through-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fall-through-mono.wav/.cas` | `fall-through-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `fall-through-sg6.wav/.cas` | `fall-through-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`).

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a tela toda é
de blocos, sem mistura de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de `mc1000.zip`,
inicie a máquina até o prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões: opções de
nível/cota, ajuda, Q inerte no teclado, andar para os lados, pulo,
piloto que cai pelos vãos até fechar a cota de 8, derrota empurrado ao
teto, pausa/recomeçar/título, cota 12 e joystick (inclusive o "baixo"
em Q e o pulo no fogo). Tudo verde: CG6 61/61, RG6 62/62 (checagem
extra de preto sobre branco), SG6 61/61. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de título) saem desse
smoke; o preview mono foi conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores exatas, ritmo e
leitura do teclado/joystick no MAME4droid real são teste de Marcelo. A
versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/fall-through.c` — fonte C original (z88dk +mc1000), modo de jogo,
  IRQ própria, teclado direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
