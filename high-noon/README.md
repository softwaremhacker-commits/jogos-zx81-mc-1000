# High Noon — ZX 81 para MC-1000 (sequência 205)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Mother
Hulda**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **High Noon**, de Tim Derby, type-in
para o ZX81 1K em *Sinclair Programs*, agosto de
1983, p. 20 (seção ZX-81 da revista; a descrição
pública diz que o cowboy anda depressa na sua
direção e, quando as armas aparecem nas mãos dele,
é preciso atirar apertando uma tecla antes que ele
atire). O slug `high-noon` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `mother-hulda/` foi
renomeada para `high-noon/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Duelo de reação em rua de faroeste: o cowboy avança
crescendo na tela e saca as armas num passo
sorteado. Atire dentro da janela (a barra vermelha
no alto) para vencer o duelo: +100 e bônus de 5 por
instante que sobrar da janela. Atirar antes do
saque é falta e custa uma vida (3 no total);
demorar de pé leva o tiro e também custa uma vida,
mas abaixado o tiro passa e o duelo recomeça sem
ponto. É preciso estar alinhado ao cowboy para
acertar; tiro desalinhado erra e a janela continua
correndo.

- Cota de 6 ou 10 duelos vencidos; bônus de 100 por
  vida restante ao fechar a cota. A janela aperta um
  pouco a cada duelo vencido.
- Título: **A** muda o nível (janela de reação e
  passo do cowboy: fácil/normal/difícil), **B** muda
  a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** desloca a sua posição, **A**
  levanta, **Z** abaixa, **M** atira. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita desloca, cima
  levanta, baixo abaixa, fogo atira.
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
| CG6 colorida (céu azul, areia e texto amarelos, prédios verdes, cowboy vermelho) | `high-noon.wav/.cas` | `high-noon-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `high-noon-mono.wav/.cas` | `high-noon-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `high-noon-sg6.wav/.cas` | `high-noon-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30D5, CG6-BASIC $32B3, RG6
$3102, RG6-BASIC $32E0, SG6 $31B6, SG6-BASIC $3394.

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
teclado, posição O/P, abaixar/levantar Z/A, alinhar
no cowboy, saque com armas fora, duelo vencido com
bônus, piloto que vence até fechar a cota de 6,
derrota por três faltas de tiro cedo no difícil,
abaixado escapando do tiro, demorar de pé levando o
tiro, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q abaixando). Tudo verde:
CG6 71/71, RG6 72/72 (checagem extra de preto sobre
branco), SG6 71/71. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/high-noon.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
