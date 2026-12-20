# Fast Display — ZX 81 para MC-1000 (sequência 225)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Goose That Laid the Golden Eggs**. Não
foi confirmada edição ZX81/TS1000 desse título
nas buscas: é a fábula de Esopo, sem jogo ZX81
localizado com esse nome.

Substituto: **Fast Display**, de Daniel Freeman,
type-in para o ZX81 16K em *Sinclair Programs*,
maio de 1983, p. 20. Pela descrição da revista,
é uma rotina em código de máquina que guarda o
conteúdo da tela para reexibir na hora; a
demonstração desenha dez círculos concêntricos
bem devagar, salvando a tela a cada círculo, e
depois reexibe as imagens em velocidade de
código de máquina. O slug `fast-display` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante `fastdisplay`, slug com/sem hífen e
a fonte revista + edição + página); a pasta
reservada `the-goose-that-laid-the-golden-eggs/`
foi renomeada para `fast-display/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o utilitário vira jogo. Um
anel concêntrico amarelo cresce passo a passo a
partir do centro verde, que o jogador move pela
tela emoldurada; o anel-alvo é o vermelho.
Apertar **M** (ou fogo) "salva a tela": se o
anel estiver exatamente sobre o alvo, vale 50
pontos mais bônus de velocidade e cumpre a
cota; a um passo do alvo, vale 20. Salvar longe
demais, ou deixar o anel passar do alvo, custa
uma vida (3 no total). Na metade da cota o
replay acelera e o anel cresce mais rápido.

- Cota de 8 ou 12 telas salvas; bônus de 100
  por vida restante.
- Título: **A** muda o nível (velocidade do
  anel: fácil, normal, difícil), **B** muda a
  cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce o centro, **M** salva a tela. A
  tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: direções movem o centro, fogo
  salva a tela.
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
| CG6 colorida (fundo azul, anel amarelo, alvo e moldura vermelhos, centro verde) | `fast-display.wav/.cas` | `fast-display-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fast-display-mono.wav/.cas` | `fast-display-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; anéis concêntricos em blocos) | `fast-display-sg6.wav/.cas` | `fast-display-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2867, CG6-BASIC
$2A45, RG6 $288A, RG6-BASIC $2A68, SG6 $2963,
SG6-BASIC $2B41.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um anel pode
tingir a casa vizinha).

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
inerte no teclado, salvar longe do alvo custando
vida, mover o centro nas quatro direções, piloto
que espera o anel coincidir com o alvo e salva
até cumprir a cota de 8 e vencer, replay rápido
na metade da cota, deixar o anel passar até
zerar as vidas, pausa/recomeçar/título, cota 12
e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 68/68,
RG6 69/69 (checagem extra de preto sobre
branco), SG6 68/68. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/fast-display.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
