# Sniper-Fire — ZX 81 para MC-1000 (sequência 219)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Messengers of Death**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Sniper-Fire**, de James Knowles
(Aldershot, Hampshire), type-in para o ZX81 de
16K em *Sinclair Programs*, janeiro de 1984, p. 17
(seção ZX-81). Pela descrição da revista, o
objetivo é destruir o alvo à direita o maior
número de vezes possível; escolhe-se o alcance
(de 3 a 30) e controla-se a mira com A (sobe), Z
(desce) e NEWLINE (atira); o placar mostra
erros, acertos, alcance e recorde, e a partida
encerra aos 4 erros. O slug `sniper-fire` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante sem hífen e a fonte revista + edição +
página; é distinto do Sniper da Sinclair Research
já convertido); a pasta reservada
`the-messengers-of-death/` foi renomeada para
`sniper-fire/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o atirador fica à esquerda
do campo e o alvo, à direita, deriva na vertical
entre 9 fileiras, andando ao acaso no ritmo do
nível. Como no original, **A/Z** sobem e descem a
mira (a linha pontilhada da luneta); **O/P**
ajustam o alcance entre 8 e 15 colunas a qualquer
hora (no original o alcance era escolhido no
início, de 3 a 30) e **M** atira. Acerto vale
100 mais 20 por coluna de alcance além de 8, com
bônus de sequência de 25 por acerto seguido sem
errar; errar por uma fileira é raspão e vale 25,
mas conta como erro. Como no original, **4 erros
encerram a série**: aqui custam uma de 3 vidas e
a série recomeça. Árvores são só cenário.

- Cota de 6 ou 10 acertos; bônus de 100 por vida
  restante e 50 por erro que sobrar na série.
- Título: **A** muda o nível (ritmo do alvo:
  fácil, normal, difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **A/Z** mira, **O/P** alcance, **M**
  atira. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: cima/baixo mira, esquerda/direita
  alcance, fogo atira.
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
| CG6 colorida (campo verde, textos amarelos, alvo e árvores azuis, atirador vermelho) | `sniper-fire.wav/.cas` | `sniper-fire-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sniper-fire-mono.wav/.cas` | `sniper-fire-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; atirador vermelho, árvores verdes, cor por byte) | `sniper-fire-sg6.wav/.cas` | `sniper-fire-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2AF9, CG6-BASIC $2CD7, RG6
$2B20, RG6-BASIC $2CFE, SG6 $2AF4, SG6-BASIC
$2CD2.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o alvo pode tingir-se
da cor do clarão ou da árvore vizinha).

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
inerte no teclado, alcance para mais e para
menos até 13, mira para cima e para baixo,
primeiro acerto longe valendo 200, piloto que
alinha a mira com o alvo que deriva e atira até
cumprir a cota de 6 e vencer, erros de propósito
(4 erros tiram uma vida, até zerar as 3 no
difícil), pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 68/68,
RG6 69/69 (checagem extra de preto sobre branco),
SG6 68/68. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/sniper-fire.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
