# Air-Sea Lander — ZX 81 para MC-1000 (sequência 175)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Bell**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, The Type Fantastic): nenhum jogo
ZX81 com esse título foi localizado.

Substituto: **Air-Sea Lander**, de Michael McRoberts, type-in ZX81 em
*Sinclair Programs*, novembro de 1983, p. 16 (índice The Type Fantastic).
O slug `air-sea-lander` estava livre no catálogo, no repositório
(`air-sea-rescue` é outro título, já convertido) e na sequência 175
(conferido antes de fixar e de novo antes de escrever); a pasta reservada
`the-bell/` foi renomeada para `air-sea-lander/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a mecânica foi
recriada a partir do título, com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

Grade 16x11. O avião larga na coluna 2, fileira 1, e pousa descendo no
convés do navio (fileira 9, 4 colunas de largura). O navio navega devagar
de um lado para o outro e muda de lugar a cada pouso. Cada pouso vale
+100 mais bônus do combustível restante. Descer ao mar (fileira 10) ou
bater de lado no navio custa uma vida (3 no total). Três pássaros patrulham
as fileiras 3, 5 e 7: tocar num pássaro também custa vida. O sinalizador
espanta por alguns segundos o pássaro que estiver na mesma fileira, a até
4 colunas. O combustível gasta enquanto voa e enche a cada pouso; acabar
o combustível também custa vida.

- Cota de 6 ou 10 pousos; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo dos pássaros: fácil/normal/difícil),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** solta o sinalizador. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo solta o sinalizador.
- Quem começa a partida escolhe o controle (ENTER/M = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, mar verde, navio vermelho) | `air-sea-lander.wav/.cas` | `air-sea-lander-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `air-sea-lander-mono.wav/.cas` | `air-sea-lander-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `air-sea-lander-sg6.wav/.cas` | `air-sea-lander-sg6-basic.wav/.cas` |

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
nível/cota, ajuda, Q inerte no teclado, movimento nas quatro direções,
sinalizador, piloto que pousa no convés até fechar a cota de 6, derrota
mergulhando no mar, pausa/recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q). Tudo verde: CG6 64/64, RG6 65/65 (checagem extra de
preto sobre branco), SG6 64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título) saem desse smoke; o
preview mono foi conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores exatas, ritmo e
leitura do teclado/joystick no MAME4droid real são teste de Marcelo. A
versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/air-sea-lander.c` — fonte C original (z88dk +mc1000), modo de jogo,
  IRQ própria, teclado direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
