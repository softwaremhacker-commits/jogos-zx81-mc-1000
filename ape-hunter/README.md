# Ape Hunter — ZX 81 para MC-1000 (sequência 203)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Youth Who Could Not Shiver**. Não foi confirmada
edição ZX81/TS1000 distinta desse título nas
buscas: é conto dos Grimm (KHM 4), sem jogo ZX81
localizado com esse nome.

Substituto: **Ape Hunter**, de Martin Booth,
type-in para o ZX81 (16K) em *Sinclair Programs*,
setembro de 1983, p. 20 (seção ZX-81 da revista).
O slug `ape-hunter` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada
`the-youth-who-could-not-shiver/` foi renomeada
para `ape-hunter/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública (mover o caçador para a fileira
do macaco que se aproxima e capturá-lo quando
estiver na mesma posição, com a tecla F no
original; 10 macacos contra o relógio), com as
adaptações declaradas abaixo. Textos em pt-BR sem
acentos.

## Como jogar

O macaco atravessa a selva da esquerda para a
direita numa das 8 fileiras. Mova o caçador para a
mesma fileira (e ajuste a coluna) e jogue a rede
quando o macaco estiver bem perto: captura vale
+50, e +25 a mais se for bem no centro. Todo
quarto macaco é dourado: +150 e +5 segundos. Se o
macaco fugir pela direita, você perde uma das 3
redes e 3 segundos; sem redes ou sem tempo, fim
de jogo.

- Cota de 6 ou 10 macacos dentro do tempo; bônus
  de 100 por rede restante e 10 por segundo que
  sobrar.
- Título: **A** muda o nível (velocidade do
  macaco e tempo: fácil 60s, normal 45s, difícil
  30s), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **O/P** move o caçador para os lados,
  **A/Z** sobe e desce de fileira, **M** joga a
  rede. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem o caçador, fogo joga
  a rede.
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
| CG6 colorida (selva verde, caçador azul de chapéu vermelho, macaco vermelho e dourado amarelo) | `ape-hunter.wav/.cas` | `ape-hunter-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ape-hunter-mono.wav/.cas` | `ape-hunter-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `ape-hunter-sg6.wav/.cas` | `ape-hunter-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B5D, CG6-BASIC $2D3B, RG6
$2B90, RG6-BASIC $2D6E, SG6 $2ADB, SG6-BASIC $2CB9.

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
teclado, caçador nas quatro direções, rede vazia
contando a redada, piloto que alinha na fileira e
pega os macacos até fechar a cota de 6 (com o
dourado no caminho), derrota deixando os macacos
fugirem até zerar as redes no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q movendo o caçador). Tudo
verde: CG6 68/68, RG6 69/69 (checagem extra de
preto sobre branco), SG6 68/68. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (macaco dourado e caçador com a rede na
tela de jogo, sem rastro ao mudar de fileira).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/ape-hunter.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
