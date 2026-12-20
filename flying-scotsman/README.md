# Flying Scotsman — ZX 81 para MC-1000 (sequência 202)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Donkey Cabbages**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm (KHM 122), sem jogo ZX81 localizado
com esse nome.

Substituto: **Flying Scotsman**, de Ian Kemp,
type-in para o ZX81 16K em *Sinclair Programs*,
setembro de 1983, p. 7 (seção ZX-81 da revista). O
slug `flying-scotsman` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-donkey-cabbages/` foi renomeada para
`flying-scotsman/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do programa (conduzir o Flying
Scotsman de Londres a Edimburgo no horário,
regulando o vapor a cada trecho, com pressão acima
de 150, velocidade até 100, freio nas folgas e na
estação e atenção ao declive), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o maquinista: regule o vapor para manter o
ritmo sem estourar a caldeira. Regulador alto
acelera, mas consome pressão; regulador baixo
recupera a pressão. A placa à esquerda mostra o
declive do trecho (+ subida, − descida, = plano) e
a placa à direita avisa dois trechos antes: **F**
folga na linha (passe devagar), **E** estação
(pare, +100 e pressão reposta) e **C** chegada
(pare na plataforma). Excesso de velocidade, folga
rápida, passar direto da estação, pressão baixa
demais ou parar na linha custam uma vida (3 no
total).

- Cota de 200 ou 400 milhas (20 ou 40 trechos de
  10 milhas, com estação na metade); bônus por
  trecho no ritmo, folga bem passada (+50), vidas
  e pressão restantes e chegada adiantada.
- Título: **A** muda o nível (limite da folga e
  consumo de vapor: fácil/normal/difícil), **B**
  muda a cota (200/400), **H** mostra a ajuda.
- Teclado: **A/Z** sobe e desce o regulador, **M**
  freia. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: cima/baixo mexem no regulador, fogo
  freia.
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
| CG6 colorida (céu azul, colinas verdes, trem vermelho) | `flying-scotsman.wav/.cas` | `flying-scotsman-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flying-scotsman-mono.wav/.cas` | `flying-scotsman-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `flying-scotsman-sg6.wav/.cas` | `flying-scotsman-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3151, CG6-BASIC $332F, RG6
$320C, RG6-BASIC $33EA, SG6 $31DF, SG6-BASIC $33BD.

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
teclado, regulador sobe/desce, freio, piloto que
regula vapor e pressão até passar a folga devagar,
parar na estação da metade, fechar a cota de 200
milhas, derrota por infrações com o regulador no
máximo no difícil, pausa/recomeçar/título, cota 400
e joystick (inclusive o "baixo" em Q descendo o
regulador). Tudo verde: CG6 67/67, RG6 68/68
(checagem extra de preto sobre branco), SG6 67/67.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/flying-scotsman.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
