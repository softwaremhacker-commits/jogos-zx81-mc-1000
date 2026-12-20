# Snake — CCE MC-1000

**Edição ZX81 confirmada, sem troca.** Descrições
públicas registram *Snake Kink* (No Man's Land,
Sinclair ZX81, no catálogo do Centre for Computing
History: uma cobra faminta por maçãs num pomar) e
*Snake* na coletânea ZX81 *Arcade Action* (guiar a
cobra crescente até a comida evitando as paredes e o
próprio corpo). São as regras clássicas do gênero: a
cobra anda sem parar, comer maçã pontua e alonga,
bater em parede ou no corpo encerra a vida. Não havia
pasta `snake` entre os 148 jogos já convertidos
(sequências 01–37), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou texto original foi copiado.

Preparado por Marcelo Coelho Silva.

Sequência 38 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** alterna a velocidade (lento, normal,
rápido), **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick — quem começa escolhe o controle, sem misturar
no meio (o **Q** é o baixo do joystick 1). As maçãs nos
cantos do título são só enfeite do pomar.

A cobra anda sozinha numa arena de 30×34 casas; as
**setas** do teclado (5 esquerda, 6 baixo, 7 cima,
8 direita) ou as direções do joystick só mudam o rumo —
o reverso direto é ignorado, e até duas viradas rápidas
ficam enfileiradas. Comer uma maçã vale **10 pontos** e
alongam a cobra em 3 casas; a cada 5 maçãs surge uma
fruta bônus por tempo limitado (50 passos), que vale
**50 pontos** e alonga 1 casa. Comer **10 maçãs** abre
o próximo pomar, com um desenho novo de obstáculos
(barras verticais, blocos nos cantos, barras
horizontais e cruz com vão central, em ciclo) e um
passo um pouco mais rápido a cada pomar. Bater na
parede, num obstáculo ou no próprio corpo custa uma
das **3 vidas** e a cobra renasce no centro do mesmo
pomar; sem vidas, a tela de fim mostra pontos, maçãs e
pomar alcançado, e **M**/fogo jogam de novo. **Espaço**
ou **M** pausam no teclado, o **fogo** pausa no
joystick, e **X** volta ao título (só no teclado). Os
pontos são espelhados nas variáveis de placar do modo
de jogo.

Adaptações declaradas desta conversão: as descrições
públicas das edições ZX81 só fixam o tema e as regras
do gênero, então vidas, pomares com obstáculos, fruta
bônus, velocidades e a pontuação são desta conversão,
no espírito do clássico. O comprimento máximo da cobra
é 640 casas; a arena não enche por completo na prática
antes disso.

## Versões e fitas

Três versões do mesmo fonte (`src/snake.c`, z88dk
`+mc1000`, modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a alternativa
BASIC (**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `snake` — 13.198 bytes, BSS `$348E` | `snake-basic` — 12.951 bytes, BSS `$366C` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `snake-mono` — 13.231 bytes, BSS `$34AF` | `snake-mono-basic` — 12.984 bytes, BSS `$368D` |
| blocos | SG6 64×48 (`$80=$60`) | `snake-sg6` — 13.179 bytes, BSS `$347B` | `snake-sg6-basic` — 12.932 bytes, BSS `$3659` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida a cobra é verde de cabeça amarela, a maçã é
vermelha e o bônus amarelo sobre o pomar azul; na fiel
tudo é preto sobre branco, com padrões distintos para
corpo, cabeça, maçã, bônus e obstáculos. Na versão SG6
o pino A/S é global — não há mistura de texto com
blocos, então os textos vão em letras de bloco e o HUD
é encurtado; como a cor SG6 é por bloco de 2×3
elementos, uma maçã ou bônus encostado na cobra pode
tingir os elementos vizinhos do mesmo bloco. O EMU1000
não renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com
cobra e maçã, ajuda, **D** alternando a velocidade,
início pelo teclado, cobra andando sozinha, reverso
ignorado, setas 5/6/7/8 virando a cobra, pausa com
espaço congelando e retomando, comer maçã pontuando
10 e crescendo, bônus surgindo na 5ª maçã e valendo
50, 10 maçãs abrindo o pomar 2 com obstáculos, morte
na parede encerrando o jogo, **M** recomeçando, **X**
para o título e, em seguida, o modo joystick (fogo
começa e pausa, direções viram a cobra com Q descendo,
comer maçã). Resultado: **34/34 verificações nas três
versões**, sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões) foram
gerados pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
