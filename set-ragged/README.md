# Set Ragged — ZX 81 para MC-1000 (sequência 215)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Little Donkey**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto dos
Grimm, sem jogo ZX81 localizado com esse nome.
(Space Graze, de *Sinclair Programs*, agosto de
1983, p. 32, foi descartado como substituto: é o
mesmo type-in já convertido na sequência 211 como
Space Craze — o índice da revista grafa "SPACE
GRAZE" e o texto da página diz Space Craze.)

Substituto: **Set Ragged**, de Peter Beeftink
(Calgary, Canadá), type-in para o ZX81 de 1K em
*Sinclair Programs*, maio de 1983, p. 47. Pela
descrição da revista, é uma sub-rotina curta que
exibe qualquer texto sem cortar palavras ao meio:
o texto é definido em B$ e a rotina, chamada por
GOSUB, quebra a linha no espaço antes da coluna
32. O slug `set-ragged` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, incluindo as variantes `setragged` e
"set ragged"; "ragged" só aparece no conto The
Raggedy Man, outra fonte); a pasta reservada
`the-little-donkey/` foi renomeada para
`set-ragged/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O utilitário vira jogo (adaptação declarada): a
prensa compõe palavras na linha, letra a letra, e
o jogador quebra a linha com o fogo no espaço
entre palavras — sem cortar palavra ao meio nem
estourar a margem, como a rotina original. Linha
com 10 ou mais colunas conta: colunas × 5 pontos,
+50 se cheia até a margem e +20 se a lupa do
revisor estiver na linha. Linha curta não conta.
Cortar a palavra ou estourar a margem consome uma
folha reserva (3) e, acabadas as folhas, uma vida
(3). Quebrar cedo é seguro e rende menos; esperar
a próxima palavra pode encher a linha ou estourar
a margem.

- Cota de 10 ou 16 linhas; bônus de 100 por vida
  restante e 25 por folha que sobrar.
- Título: **A** muda o nível (velocidade da
  prensa: fácil, normal, difícil), **B** muda a
  cota (10/16), **H** mostra a ajuda.
- Teclado: **O/P** move a margem (12 a 15
  colunas), **A/Z** move a lupa do revisor, **M**
  quebra a linha. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem margem e lupa, fogo
  quebra a linha.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (papel amarelo, letras azuis, margem e espaços vermelhos) | `set-ragged.wav/.cas` | `set-ragged-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `set-ragged-mono.wav/.cas` | `set-ragged-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; letras azuis, margem verde e espaços verdes pela cor por byte) | `set-ragged-sg6.wav/.cas` | `set-ragged-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $289F, CG6-BASIC $2A7D, RG6
$28BF, RG6-BASIC $2A9D, SG6 $29B1, SG6-BASIC
$2B8F.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos e a
cor é por byte.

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
teclado, margem e lupa nas quatro direções, prensa
compondo letras, corte no meio da palavra
consumindo folha, piloto quebrando no espaço até
cumprir a cota de 10 linhas e vencer, estouros de
margem zerando folhas e vidas no difícil,
pausa/recomeçar/título, cota 16 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 62/62, RG6 63/63
(checagem extra de preto sobre branco), SG6 62/62.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/set-ragged.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
