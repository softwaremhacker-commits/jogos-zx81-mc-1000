# Road Runner — ZX 81 para MC-1000 (sequência 210)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Valiant Little Tailor**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Road Runner**, de Tim Hartnell,
type-in para o ZX81 em *ZX Computing*, dezembro de
1982/janeiro de 1983, p. 13 (índice ZX80/81 da
revista; a listagem também servia ao Spectrum). O
slug `road-runner` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada
`the-valiant-little-tailor/` foi renomeada para
`road-runner/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

A estrada rola de cima para baixo e curva para os
lados; o carro fica na fileira de baixo e o jogador
esterca para não sair da pista nem bater nos cones
de trânsito. Cada rolagem vale 5 pontos (10 m no
placar) e cada cone desviado vale 10. O galão de
combustível vale 50 pontos e 3 segundos a mais. Sair
da pista, bater no cone ou zerar o tempo custa uma
vida (3 no total) e o carro volta ao meio da pista,
com um instante de invulnerabilidade; no tempo
zerado, o trecho recomeça. Cada trecho tem 60
rolagens (600 m) e vale 100 mais o tempo restante.

- Cota de 3 ou 6 trechos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (largura da pista,
  período da rolagem, frequência de cones e tempo:
  fácil 7/14/45s, normal 6/11/35s, difícil 5/8/25s),
  **B** muda a cota (3/6), **H** mostra a ajuda.
- Teclado: **O/P** esterca para os lados, **A**
  acelera, **Z** freia, **M** é o turbo (acelera por
  uns segundos). A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita esterca, cima acelera,
  baixo freia, fogo é o turbo.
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
| CG6 colorida (grama verde, pista azul, faixa e cones amarelos, carro e galão vermelhos) | `road-runner.wav/.cas` | `road-runner-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, pista preta e carro branco) | `road-runner-mono.wav/.cas` | `road-runner-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, pista azul sobre fundo preto) | `road-runner-sg6.wav/.cas` | `road-runner-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FAF, CG6-BASIC $318D, RG6
$2FE8, RG6-BASIC $31C6, SG6 $2CAB, SG6-BASIC $2E89.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, cone, galão e carro viram
blocos sólidos sobre a pista azul.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, piloto que pega
o galão inicial, Q inerte no teclado, esterco para os
dois lados, acelerar/frear, turbo, piloto que fecha a
cota de 3 trechos desviando dos cones, derrota no
difícil segurando a direita até zerar as vidas,
pausa/recomeçar/título, cota 6 e joystick (inclusive
o "baixo" em Q freando e um trecho fechado pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (estrada
azul curvando na grama verde com cones e galão na
CG6, pista preta sobre branco na RG6, pista azul em
blocos sobre fundo preto na SG6).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/road-runner.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker (só a pista rola; o carro redesenha só
  ao estercar).
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
