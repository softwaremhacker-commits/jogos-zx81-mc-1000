# Atlantic Lander — ZX 81 para MC-1000 (sequência 175)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Rose Elf**. Não foi
confirmada edição ZX81/TS1000 desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The Type Fantastic): é
conto de Andersen, sem jogo ZX81 localizado.

Substituto: **Atlantic Lander**, de A Powell e T Goodhand, type-in ZX81
1K em *Sinclair Programs*, agosto de 1983, p. 38 (índice The Type
Fantastic; a Sinclair Library registra "Atlantic Lander — ZX81"). O slug
`atlantic-lander` estava livre no catálogo, no repositório e na sequência
175 (conferido antes de fixar e de novo antes de escrever); a pasta
reservada `the-rose-elf/` foi renomeada para `atlantic-lander/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a mecânica foi
recriada a partir da descrição pública (pousar um avião pequeno num
porta-aviões em movimento no Atlântico, com o combustível acabando e a
velocidade subindo com o nível e com os pousos), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O avião larga em (1,2) e o porta-aviões navega na fileira 9,
com convés de 3 células e torre na fileira 8. Pouse descendo à fileira 9
sobre o convés **com o gancho baixado** (+100 e bônus do combustível
restante); sem gancho, o avião rebate no convés. Cair no mar, bater na
torre ou numa das 3 gaivotas em patrulha (fileiras 3, 5 e 7) custa uma
vida (3 no total). O combustível gasta o tempo todo e enche a cada pouso;
acabar também custa vida. O ritmo do navio e das gaivotas acelera a cada
pouso.

- Cota de 6 ou 10 pousos; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo do navio/gaivotas:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** baixa/levanta o gancho. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo baixa/levanta o gancho.
- Quem começa a partida escolhe o controle (ENTER/M = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, mar verde, navio vermelho) | `atlantic-lander.wav/.cas` | `atlantic-lander-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `atlantic-lander-mono.wav/.cas` | `atlantic-lander-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `atlantic-lander-sg6.wav/.cas` | `atlantic-lander-sg6-basic.wav/.cas` |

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
gancho, piloto que pousa no porta-aviões em movimento até fechar a cota
de 6, derrota nas gaivotas, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 65/65, RG6 66/66 (checagem
extra de preto sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de título) saem desse
smoke; o preview mono foi conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores exatas, ritmo e
leitura do teclado/joystick no MAME4droid real são teste de Marcelo. A
versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/atlantic-lander.c` — fonte C original (z88dk +mc1000), modo de
  jogo, IRQ própria, teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
