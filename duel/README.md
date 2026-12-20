# Duel — ZX 81 para MC-1000 (sequência 224)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Town Mouse and the Country Mouse**. Não
foi confirmada edição ZX81/TS1000 desse título
nas buscas: é a fábula de Esopo, sem jogo ZX81
localizado com esse nome.

Substituto: **Duel**, de Pascual Nicholson,
type-in para o ZX81 1K em *Sinclair Programs*,
maio de 1984, p. 48. Pela descrição da revista,
a luta é entre o cowboy do jogador e o cowboy
do computador: esperar o "FIRE" piscar na tela
e apertar uma tecla para atirar; quem não for
rápido o bastante leva o tiro do rival e fica
sabendo quantas rodadas sobreviveu. O slug
`duel` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar,
incluindo as variantes `duell`/`the-duel`, slug
com/sem hífen e a fonte revista + edição +
página); a pasta reservada
`the-town-mouse-and-the-country-mouse/` foi
renomeada para `duel/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: na rua do saloon, o cowboy
anda e alinha a fileira com a do rival, que muda
de fileira enquanto os dois esperam o sinal
**FOGO**. Atirar depois do sinal e acertar vale
50 pontos mais bônus pelo tempo de reação que
sobrar, e cumpre a cota; atirar antes do sinal
custa uma vida (3 no total). Errar o tiro ou
demorar faz o rival atirar de volta — desviar da
bala dele vale 10 pontos e o duelo recomeça. Na
metade da cota o rival finta uma fileira no
instante do sinal, e a reação dele encurta a
cada duelo vencido. Cactos barram o passo.

- Cota de 6 ou 10 duelos vencidos; bônus de 100
  por vida restante.
- Título: **A** muda o nível (reação do rival:
  fácil, normal, difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** atira. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo atira.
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
| CG6 colorida (areia amarela, céu azul, cowboy azul de chapéu vermelho, rival vermelho, cactos verdes, saloon vermelho) | `duel.wav/.cas` | `duel-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `duel-mono.wav/.cas` | `duel-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; areia amarela e cactos verdes pela cor por byte) | `duel-sg6.wav/.cas` | `duel-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2EDA, CG6-BASIC
$30B8, RG6 $2EFD, RG6-BASIC $30DB, SG6 $2E82,
SG6-BASIC $3060.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um cowboy ou
de um cacto pode tingir a casa vizinha).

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
tiro antes do sinal custando vida, piloto que
alinha a fileira, espera o sinal FOGO e atira
até cumprir a cota de 6 e vencer (desviando da
bala do rival quando ele atira), finta na metade
da cota, demorar e levar o tiro até zerar as
vidas, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota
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

- `src/duel.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
