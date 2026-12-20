# Boulder Logic — CCE MC-1000

**Troca declarada.** O jogo pedido para esta sequência,
*Boulder Dash*, não se confirmou como edição ZX81 em
descrições públicas: o original da First Star (1984) é
do ZX Spectrum 48K (Front Runner), e as bases que o
listam como "ZX81/Spectrum" descrevem a versão
Spectrum. A edição ZX81 confirmada do mesmo gênero é
*Boulder Logic* (Bob Smith, Cronosoft, 2011, ZX80/81
16K): 32 minas com cota de diamantes, ar limitado,
saída que abre ao cumprir a cota, rochas e diamantes
que caem, e bichos errantes ("roamers") a partir da
segunda mina, mortos por rocha ou diamante que cai
sobre eles. Não havia pasta `boulder-logic` nem
`boulder-dash` entre os 152 jogos já convertidos
(sequências 01–38), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou fase original foi copiado —
as minas são próprias, geradas por padrões de parede
e semente por mina.

Preparado por Marcelo Coelho Silva.

Sequência 39 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe a mina inicial (1–8), **H**
abre a ajuda, **M**/espaço/ENTER começam pelo teclado
e o **fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no meio
(o **Q** é o baixo do joystick 1).

Cada mina é uma tela de 24×24 casas cheia de terra.
Cave a terra andando com as **setas** (5 esquerda,
6 baixo, 7 cima, 8 direita) ou as direções do
joystick, junte a **cota de diamantes** indicada no
placar antes de o **ar** acabar e entre na **saída**
(no canto inferior direito), que só abre — piscando —
com a cota cumprida. Rochas e diamantes **caem** se
ficarem sem apoio e **rolam** de pilhas e paredes;
apoiado na cabeça, não mata, mas o que já vem caindo
esmaga. Rocha se **empurra** para o lado, se houver
espaço. Segurar o **fogo** (espaço/M no teclado) e
apertar uma direção **pega** a terra ou o diamante
vizinho sem andar. Da mina 2 em diante há **vagalumes
e borboletas** errantes em salinhas fechadas: encostar
neles mata, mas esmagar um vagalume limpa o entorno
e esmagar uma borboleta transforma o entorno em
diamantes. Diamante vale **10 pontos** (25 depois da
cota), sair rende **2 pontos por segundo de ar**
restante e a cada **500 pontos** ganha-se uma vida.
São **3 vidas**; morrer reinicia a mesma mina com os
pontos de quando ela começou. **P** pausa no teclado,
o **toque duplo do fogo** (sem direção) pausa no
joystick, e **X** volta ao título (só no teclado). Os
pontos são espelhados nas variáveis de placar do modo
de jogo.

Adaptações declaradas desta conversão: em vez das 32
minas com rolagem do original, são **8 minas de tela
única** geradas por padrões próprios (barras verticais,
barras horizontais, blocos nos cantos e cruz, em
ciclo), repetidas em ciclos com cota maior e menos ar;
não há códigos de acesso nem modo de treino. Cota,
tempo, pontuação, vidas e os dois tipos de bicho são
desta conversão, no espírito das descrições públicas.
Como a terra é cavável em quase toda a mina, sempre há
caminho para os diamantes e para a saída; o risco é o
que desaba atrás de você.

## Versões e fitas

Três versões do mesmo fonte (`src/boulder-logic.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `boulder-logic` — 14.673 bytes, BSS `$3A51` | `boulder-logic-basic` — 14.426 bytes, BSS `$3C2F` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `boulder-logic-mono` — 14.706 bytes, BSS `$3A72` | `boulder-logic-mono-basic` — 14.459 bytes, BSS `$3C50` |
| blocos | SG6 64×48 (`$80=$60`) | `boulder-logic-sg6` — 15.234 bytes, BSS `$3C82` | `boulder-logic-sg6-basic` — 14.987 bytes, BSS `$3E60` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida a terra é vermelha pontilhada, as paredes são
verdes, rochas e diamantes amarelos e o fundo azul; na
fiel tudo é preto sobre branco, com padrões distintos
para terra, parede, rocha, diamante, saída, bichos e
mineiro. Na versão SG6 o pino A/S é global — não há
mistura de texto com blocos, então os textos vão em
letras de bloco e o placar é encurtado; como a cor SG6
é por bloco de 2×3 elementos, uma casa pode tingir os
elementos vizinhos do mesmo bloco. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com a
mina gerada (cota, diamantes, rochas e saída), ajuda,
**D** mudando e voltando a mina inicial, início pelo
teclado, cavar a terra andando, diamante valendo 10,
fogo+seta pegando sem andar, empurrar rocha, rocha
caindo até o chão, rocha rolando da pilha, borboleta
esmagada virando diamantes, cota abrindo a saída, sair
abrindo a mina 2 com bichos, pausa com **P** congelando
e retomando, rocha que cai esmagando e custando vida,
ar acabando custando vida, **X** para o título e, em
seguida, o modo joystick (fogo começa, toque duplo
pausa e retoma, direções andam com Q descendo,
fogo+direção pega sem andar). Resultado: **32/32
verificações nas três versões**, sem violação de
direção do AY. Os previews (`preview*.png`, título e
jogo das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
