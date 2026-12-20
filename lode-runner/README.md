# Lode Runner — CCE MC-1000

**Edição ZX81 confirmada.** Descrições públicas listam
*Loderunner* (YRS, 2018, ZX81 16K) nas bases de
software Sinclair; o clássico original é de Doug
Smith (Broderbund, 1983). As regras recriadas vêm
dessas descrições: coletar todo o ouro da tela
evitando os guardas, escavar tijolos ao lado (nunca
sob os pés, nunca pedra sólida) para prender guardas
e descer, buracos que se fecham — guarda preso morre
e renasce no topo, o corredor não sobe do buraco e
morre se ele fechar —, guardas que pegam ouro e o
largam ao cair no buraco, escadas, barras de mão em
mão, alçapões, queda de qualquer altura sem dano,
sem pulo, escada de saída no topo após o ouro, 5
vidas e vida extra por fase. Não havia pasta
`lode-runner` entre os 156 jogos já convertidos
(sequências 01–39), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou fase original foi copiado —
as fases são próprias, geradas por padrões de
plataforma e semente por fase.

Preparado por Marcelo Coelho Silva.

Sequência 40 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe a fase inicial (1–8), **H**
abre a ajuda, **M**/espaço/ENTER começam pelo teclado
e o **fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no meio
(o **Q** é o baixo do joystick 1).

Cada fase é uma tela de 24×24 casas com quatro
plataformas de tijolo, escadas, barras de mão em mão
sobre os vãos, trechos de pedra sólida, alçapões e
**ouro** espalhado. Junte **todo o ouro** fugindo dos
**guardas** (2 a 5, conforme a fase e o ciclo): se um
encostar, perde uma vida e a fase recomeça com os
pontos de quando ela começou. Segurar o **fogo**
(espaço/M no teclado) e apertar **esquerda/direita**
(setas 5/6/7/8 ou direções do joystick) **escava** o
tijolo diagonalmente abaixo, daquele lado — nunca sob
os pés e nunca pedra sólida. O buraco se fecha em
poucos segundos: guarda que cai nele fica preso
(vale **75 pontos**), larga o ouro que carregava
sobre o buraco, dá para **andar sobre a cabeça dele**
e, se não sair antes de fechar, morre (mais **75**) e
renasce no topo; o corredor **não sobe do buraco** e
morre se ele fechar com ele dentro. Guarda que passa
sobre ouro **pega** uma peça — é preciso prendê-lo
para recuperá-la. Cair de qualquer altura não
machuca, mas **não há pulo**: só escada, barra e
queda. Ouro vale **250 pontos**; com todo o ouro, a
**escada de saída aparece no topo** — subir por ela
completa a fase (**1500 pontos** e **vida extra**).
São **5 vidas**. **P** pausa no teclado, o **toque
duplo do fogo** (sem direção) pausa no joystick, **A**
desiste da fase custando uma vida (só no teclado) e
**X** volta ao título (só no teclado). Os pontos são
espelhados nas variáveis de placar do modo de jogo.

Adaptações declaradas desta conversão: em vez das
centenas de telas do original, são **8 fases de tela
única** geradas por padrões próprios (plataformas com
dois vãos, barra sobre um vão, trecho de pedra,
alçapão, escadas e ouro por semente), repetidas em
ciclos com mais guardas e mais ouro; não há editor
de fases. O movimento é por casas, a perseguição dos
guardas é uma heurística própria (escada para a
fileira do corredor, com desvio ocasional) e a
pontuação segue os valores das descrições públicas
(ouro 250, prender 75, guarda morto no buraco 75,
fase 1500).

## Versões e fitas

Três versões do mesmo fonte (`src/lode-runner.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `lode-runner` — 14.913 bytes, BSS `$3B41` | `lode-runner-basic` — 14.666 bytes, BSS `$3D1F` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `lode-runner-mono` — 14.946 bytes, BSS `$3B62` | `lode-runner-mono-basic` — 14.699 bytes, BSS `$3D40` |
| blocos | SG6 64×48 (`$80=$60`) | `lode-runner-sg6` — 15.376 bytes, BSS `$3D10` | `lode-runner-sg6-basic` — 15.129 bytes, BSS `$3EEE` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida os tijolos são vermelhos, as escadas e o
ouro amarelos, o corredor verde, os guardas vermelhos
e amarelos e o fundo azul; na fiel tudo é preto sobre
branco, com padrões distintos para tijolo, pedra,
escada, barra, ouro, alçapão, corredor e guarda. Na
versão SG6 o pino A/S é global — não há mistura de
texto com blocos, então os textos vão em letras de
bloco e o placar é encurtado; como a cor SG6 é por
bloco de 2×3 elementos, uma casa pode tingir os
elementos vizinhos do mesmo bloco. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com a
fase gerada (ouro, guardas e escada de saída), ajuda,
**D** mudando e voltando a fase inicial, início pelo
teclado, ouro valendo 250, fogo+seta escavando o
tijolo ao lado, pedra sólida que não escava, cair no
buraco sem conseguir subir, buraco que fecha matando
e custando vida, guarda preso largando o ouro (+75),
guarda morrendo no buraco que fecha e renascendo
(+75), guarda pegando ouro do caminho, subir pela
escada, atravessar pendurado na barra, alçapão caindo
através, último ouro abrindo a escada de saída, sair
pelo topo completando a fase (+1500 e vida extra),
guarda que encosta custando vida, pausa com **P**
congelando e retomando, **A** desistindo, **X** para
o título e, em seguida, o modo joystick (fogo começa,
toque duplo pausa e retoma, direções andam com Q
descendo pela escada e fogo+direção escava sem andar).
Resultado: **36/36 verificações nas três versões**,
sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões) foram
gerados pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
