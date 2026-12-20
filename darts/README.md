# Darts — ZX 81 para MC-1000 (sequência 195)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Master
Thief**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Darts**, de Gary Braunton, type-in para o
ZX81 em *Sinclair Programs*, fevereiro de 1985, p. 62
(The Type Fantastic também o registra com autor, edição
e página). O slug `darts` estava livre no catálogo, no
repositório e na sequência 195 (conferido antes de fixar
e de novo antes de escrever); a pasta reservada
`the-master-thief/` foi renomeada para `darts/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(dardos no alvo), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Você mira no alvo quadrado de anéis do pub e arremessa
os dardos: o bull vale +50 e os anéis valem +25, +10,
+5 e +2 (a borda). Fora do alvo perde uma vida (3 no
total). A mão treme no arremesso conforme o nível:
fácil sem tremor, normal desvia uma casa na horizontal,
difícil desvia nos dois eixos. Sem dardos, perde uma
vida e ganha 6 dardos novos.

- Cota de 150 ou 250 pontos; bônus de 100 por vida
  restante e 10 por dardo que sobrar.
- Título: **A** muda o nível (dardos iniciais e tremor:
  fácil 16, normal 12, difícil 9), **B** muda a cota
  (150/250), **H** mostra a ajuda.
- Teclado: **O/P** move a mira para os lados, **A/Z**
  sobe e desce, **M** arremessa. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a mira, fogo arremessa.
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
| CG6 colorida (parede verde do pub, alvo azul/amarelo, bull e mira vermelhos) | `darts.wav/.cas` | `darts-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `darts-mono.wav/.cas` | `darts-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, bull preto) | `darts-sg6.wav/.cas` | `darts-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29F6, CG6-BASIC $2BD4, RG6 $2A1D,
RG6-BASIC $2BFB, SG6 $2A2F, SG6-BASIC $2C0D.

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
teclado, mira nas quatro direções, primeiro arremesso
no centro com dardo gasto, piloto que arremessa no
centro até fechar a cota de 150, fora do alvo perdendo
vida e zerando as vidas no fácil (sem tremor),
pausa/recomeçar/título, cota 250 com grade da mira
11×9 e joystick (inclusive o "baixo" em Q movendo a
mira). Tudo verde: CG6 69/69, RG6 70/70 (checagem
extra de preto sobre branco), SG6 69/69. Os 6
previews PNG (`preview`, `preview-mono`, `preview-sg6`
e os três de título) saem desse smoke e foram
conferidos visualmente (na SG6 o bull fica preto para
não sumir na cor por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/darts.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
