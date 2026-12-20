# Gunfight — CCE MC-1000

**Troca declarada.** O jogo pedido era *Stargate*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: *Stargate* (Williams/Vid Kidz, 1981), a
continuação de *Defender*, saiu para arcade, IBM PC,
Apple II, Commodore 64, Atari 2600, NES, Amiga e
Atari ST — em vários casos renomeado *Defender II* —,
sem ZX81 nas listas de plataformas; e o *Defender*
do ZX81 já foi convertido neste conjunto (QS Defenda
e 3D Defender). No lugar entrou **Gunfight**, da
*Cassette Four* de Michael Orwin (ZX81 16K, 1982,
oito jogos, sete em código de máquina). As resenhas
da época o descrevem como o melhor gráfico da fita:
um duelo contra um pistoleiro que é preciso matar
num tiroteio, com dois cactos e uma carroça que sobe
e desce continuamente pela tela como obstáculos, o
computador rápido no saque e opção de um ou dois
jogadores. Não havia pasta `gunfight-zx81` entre os
172 jogos já convertidos (sequências 01–43) nem
entre os outros da sequência 44, conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — os
dois cowboys, os cactos e a carroça são desenhados
pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 44 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–3), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

Você é o cowboy da esquerda e o rival, controlado
pelo computador, fica à direita. Mova-se com as setas
**5/6/7/8** (esquerda, baixo, cima, direita) ou com
as direções do joystick e atire com o **fogo**
(espaço/M ou botão). Entre os dois ficam **dois
cactos** fixos e a **carroça**, que sobe e desce sem
parar pelo meio da tela: os três param as balas dos
dois lados, então o duelo é de posição e de tempo —
alinhe-se com o rival numa linha livre e atire antes
que ele se alinhe com você, porque ele persegue a sua
altura e saca rápido quando fica na sua linha. O
revólver tem **seis tiros**; ao esvaziar, a recarga é
automática e leva um tempo em que você fica exposto.
Cada acerto vale 100 pontos, reposiciona os dois e
abre nova rodada; **vence quem acertar o outro cinco
vezes** (bônus de 500 na vitória), e os pontos vão
espelhados nas variáveis de placar do modo de jogo.
Nos níveis 2 e 3 o rival se move mais rápido, atira
com menos intervalo e desvia das suas balas. **P**
pausa no teclado, **fogo+baixo** pausa no joystick,
**A** encerra e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: só um jogador
contra o computador (o original também tinha dois
jogadores), o rival fixo na horizontal movendo-se só
na vertical, os cinco acertos para vencer, os seis
tiros com recarga automática, a pontuação, os três
níveis e as velocidades são valores próprios desta
conversão, pois as descrições públicas fixam o duelo,
os dois cactos, a carroça móvel e o saque rápido do
computador, mas não as tabelas numéricas.

## Versões e fitas

Três versões do mesmo fonte
(`src/gunfight-zx81.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo AY
com o registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita principal
de modo de jogo (**TLOAD**) e a alternativa BASIC
(**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `gunfight-zx81` — 10.305 bytes, BSS `$2941` | `gunfight-zx81-basic` — 10.058 bytes, BSS `$2B1F` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `gunfight-zx81-mono` — 10.334 bytes, BSS `$295E` | `gunfight-zx81-mono-basic` — 10.087 bytes, BSS `$2B3C` |
| blocos | SG6 64×48 (`$80=$60`) | `gunfight-zx81-sg6` — 10.788 bytes, BSS `$2B24` | `gunfight-zx81-sg6-basic` — 10.541 bytes, BSS `$2D02` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo `build.sh`.
Na versão colorida você é amarelo, o rival vermelho,
os cactos verdes e a carroça amarela e vermelha
sobre o céu azul; na fiel tudo é preto sobre branco.
Na versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em letras
de bloco e o placar é encurtado; como a cor SG6 é
por bloco de 2×3 elementos, um cowboy pode tingir
os elementos vizinhos do mesmo bloco. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e
depois `RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com os
dois cowboys, ajuda, **D** mudando e voltando o
nível, início pelo teclado com seis tiros e placar
zerado, movimento nas quatro direções, a carroça
subindo e descendo, o fogo consumindo tiro, o cacto
e a carroça parando a bala, a bala alinhada
acertando o rival, o último tiro iniciando a recarga
e a recarga devolvendo os seis tiros, vitória com
cinco acertos, **M** jogando de novo, pausa com **P**
congelando e retomando, derrota levando cinco tiros,
**X** para o título, **A** encerrando e, em seguida,
o modo joystick (fogo começa, I/Q/Y/1 movem nas
quatro direções, fogo atira, fogo+baixo pausa e
retoma). Resultado: **36/36 verificações nas três
versões**, sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no
aparelho confirma.
