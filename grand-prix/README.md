# Grand Prix — CCE MC-1000

**Grand Prix** (Personal Software Services) teve edição para
ZX81/Timex Sinclair 1000 de 16K, confirmada em catálogos
públicos da época, que o descrevem assim: dirigir um carro de
corrida por um circuito sinuoso, com velocidade, câmbio e
freio sob o controle do jogador, mas manchas de óleo e outros
perigos fora do seu controle. Esta conversão é uma
implementação original a partir dessa descrição pública.
Nenhuma ROM foi baixada e nenhum código, desenho ou som do
original foi copiado; pista, desenhos e sons foram criados
para o MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 28 do conjunto ZX 81 - MC 1000. Não publicado no
GitHub.

## O jogo

Corrida em perspectiva por um **circuito sinuoso** (curvas para
os dois lados empurram o carro para fora): **3 voltas**,
largando em **18º**. Acelere, freie e **troque de marcha**
(5 marchas, cada uma com teto de velocidade: 45/75/110/145/
185 km/h — sem subir a marcha, o carro não passa do teto).
Desvie das **manchas de óleo** (o carro roda e perde metade
da velocidade), dos **cones de perigo** e dos **carros
rivais**: ultrapassar um rival vale **100 pontos** e ganha
uma posição; bater num rival ou cone, ou sair demais da
pista, faz rodar, perde uma posição e derruba a velocidade.
Andar fora da pista freia forte. Cada volta vale **500
pontos** e terminar rende bônus conforme a posição final.
O painel mostra velocidade, marcha, volta, posição, pontos
e tempo; o som do motor acompanha a velocidade.

Adaptações declaradas: a descrição pública é curta, então
número de voltas, posições, tetos de marcha, pontos, cones
como "outros perigos", pausa, suporte a joystick e os
valores exatos são desta conversão. A redução de marcha é
manual (freio+fogo, ou G no teclado), com redução automática
só em velocidade muito baixa. Adaptação de cor: a paleta
CSS=0 do MC6847 não tem preto nem cinza, então na colorida a
pista é azul, a grama verde, as manchas de óleo são verdes
sobre a pista, o carro é vermelho e os rivais amarelos; na
SG6 o óleo é preto de verdade.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `grand-prix.wav/.cas`, `grand-prix-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `grand-prix-mono.wav/.cas`, `grand-prix-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `grand-prix-sg6.wav/.cas`, `grand-prix-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

A **CG6** é a paralela colorida; a **monocromática RG6** é a
fiel ao ZX81, preto sobre branco; a **SG6** desenha tudo em
blocos semigráficos, inclusive o placar em letras de bloco —
no MC-1000 de fábrica o pino A/S é global, sem mistura de
texto com blocos célula a célula. O EMU1000 não renderiza
SG6; essa versão é para o aparelho/MAME. As três saem do
mesmo fonte (`src/grand-prix.c`), em modo de jogo do MC-1000,
com IRQ própria, desenho incremental e leitura direta da
matriz de teclado pelo AY-3-8910. BSS abaixo de `$4000` nas
seis compilações (limite de 16 KB), conferido no `build.sh`.

## Como carregar

Principal (modo de jogo): monte o `.wav`, digite `TLOAD`,
aperte Play e espere. Alternativa: monte o `-basic.wav`,
digite `LOAD`, Play, depois `RUN`. As fitas foram geradas
com `-Cz--fast` (carga rápida, pensada para emulador).

## Controles

Quem começa escolhe o controle — não misture os dois durante
a corrida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**).

- **Teclado:** comece com **M** ou **Espaço**. Direção **5/8**
  ou **O/P**; **7** ou **I** acelera; **6** ou **Q** freia;
  **Espaço/M** (fogo) sobe a marcha; **freio+fogo** ou **G**
  desce a marcha.
- **Joystick 1:** comece pelo **fogo**. Esquerda/direita
  dirigem, **cima acelera**, **baixo freia**, **fogo** sobe a
  marcha, **baixo+fogo** desce.
- **H** ajuda no título, **Enter** pausa/retoma, **T**
  abandona a corrida e volta ao título.

## Testes e limites

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
num emulador Z80 com a matriz simulada: título, ajuda,
largada pelo teclado, acelerar e teto da marcha, subir e
descer marcha, direção dos dois lados, freio, óleo rodando,
ultrapassagem, batida em rival e cone, fora da pista, fim
das 3 voltas, pausa, abandono e, em máquina fresca, início
pelo fogo com os quatro rumos do joystick. Os previews foram
gerados do framebuffer nesse teste e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a SG6 no
MAME (o EMU1000 não a renderiza).
