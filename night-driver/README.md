# Night Driver — CCE MC-1000

**Troca declarada.** O jogo pedido era *BurgerTime*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: as listas de plataformas do *BurgerTime*
(Data East, 1982) não incluem o ZX81, e no Sinclair
houve clones de ZX Spectrum, como *Mr Wimpy* e
*Barmy Burgers*. No lugar entrou **Night Driver**,
com edição ZX81 listada nas bases de software
Sinclair (*Night Driver*, ZX81 2K, 1982). As regras
recriadas vêm das descrições públicas do clássico:
dirigir à noite em primeira pessoa por uma estrada
invisível marcada só pelos postes refletores das
bordas, volante e acelerador (segurar acelera,
soltar desacelera), marchas com teto de velocidade,
pistas novice/pro/expert com curvas mais fechadas e
frequentes, estrada que estreita e serpenteia com o
progresso, pontos pela distância contra o relógio,
tempo extra ao atingir a meta de pontos e batida
nos postes ou no tráfego parando o carro e custando
tempo. Não havia pasta `night-driver` entre os 160
jogos já convertidos (sequências 01–40) nem entre
os outros da sequência 41 (Galaga, Popeye e Moon
Patrol), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — a
estrada, as curvas e o tráfego são gerados pelo
próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 41 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe a pista (1–3), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

A estrada só aparece pelos **postes refletores**
amarelos e vermelhos das bordas, sob estrelas e lua,
com o capô do carro embaixo. **Segure o fogo**
(espaço/M no teclado, botão no joystick) para
acelerar e solte para desacelerar; **esquerda/direita**
(setas 5/8 ou direções do joystick) guiam o volante
e **cima/baixo** (7/6 ou cima/baixo do joystick)
sobem e descem a **marcha** (1–4, tetos de 35, 65,
95 e 125). A **curva empurra o carro para fora** —
corrija no volante ou saia da estrada e bata nos
postes. O **tráfego** à frente se aproxima quando
você vai mais rápido: ultrapassar vale **25 pontos**,
bater nele (ou nos postes) para o carro, volta à
primeira marcha, recentra e **custa 5 segundos**.
Os pontos vêm da **distância** contra o relógio
(90, 75 ou 60 segundos conforme a pista); a cada
**350 pontos** entram **30 segundos extras**. A
pista 2 e a 3 têm curvas mais fortes, estrada mais
estreita e menos tempo, e a estrada estreita um
pouco conforme os pontos sobem. Quando o tempo
acaba, a corrida termina com pontos, pista e número
de batidas. **P** pausa no teclado, o **toque duplo
do fogo** pausa no joystick, **A** encerra a corrida
e **X** volta ao título (só no teclado). Os pontos
são espelhados nas variáveis de placar do modo de
jogo e o motor ronca no AY conforme a velocidade.

Adaptações declaradas desta conversão: o volante
analógico e o câmbio do fliperama viram setas e
marcha por cima/baixo com tetos fixos; há **um carro
de tráfego por vez** (o original tinha tráfego mais
variado e casas/árvores nas versões coloridas); os
tempos por pista, a meta de 350 pontos com 30
segundos extras e a penalidade de 5 segundos por
batida são valores próprios desta conversão, no
espírito das descrições públicas; não há modo sem
relógio nem dois jogadores.

## Versões e fitas

Três versões do mesmo fonte (`src/night-driver.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `night-driver` — 10.655 bytes, BSS `$2A9F` | `night-driver-basic` — 10.408 bytes, BSS `$2C7D` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `night-driver-mono` — 10.692 bytes, BSS `$2AC4` | `night-driver-mono-basic` — 10.445 bytes, BSS `$2CA2` |
| blocos | SG6 64×48 (`$80=$60`) | `night-driver-sg6` — 11.142 bytes, BSS `$2C86` | `night-driver-sg6-basic` — 10.895 bytes, BSS `$2E64` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida a noite é azul, os postes amarelos e
vermelhos, o capô vermelho e o tráfego verde; na fiel
tudo é preto sobre branco. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos, então os
textos vão em letras de bloco e o placar é encurtado;
como a cor SG6 é por bloco de 2×3 elementos, um poste
pode tingir os elementos vizinhos do mesmo bloco. O
EMU1000 não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play na
fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com a
estrada de postes, ajuda, **D** mudando e voltando a
pista, início pelo teclado, fogo segurado acelerando
com o teto da primeira marcha, marchas por cima e
baixo, volante para os dois lados, soltar o fogo
desacelerando, curva empurrando o carro, sair da
estrada batendo e parando, ultrapassagem valendo 25,
batida no tráfego, meta de pontos dando tempo extra,
tempo esgotado encerrando e **M** correndo de novo,
pausa com **P** congelando e retomando, **A**
encerrando, **X** para o título e, em seguida, o modo
joystick (fogo começa e acelera, toque duplo pausa e
retoma, volante com Y e 1, marchas com I e Q).
Resultado: **35/35 verificações nas três versões**,
sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões) foram
gerados pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
