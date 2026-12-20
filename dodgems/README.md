# Dodgems — CCE MC-1000

**Troca declarada.** O jogo pedido era *Beach
Head*, mas não se confirmou edição ZX81 dele nas
descrições públicas: *Beach-Head* (U.S. Gold,
1984) lista ZX Spectrum 48K, Commodore 64, BBC
Micro, Acorn Electron, Amstrad CPC, MSX e outras
máquinas, sem ZX81. No lugar entrou **Dodgems**
(ZX81 16K, CDS Microsystems, 1982, pacote com
*Connect 4*; também na *Cassette Five* de Michael
Orwin, 1983), descrito publicamente como um
Pac-Man de pistas: o carro anda sempre para a
frente por pistas concêntricas comendo pontos,
troca de pista pelos lados (esquerda, direita,
cima ou baixo) e desvia do carro do computador
que vem em sentido contrário; bater custa uma
das três vidas e a velocidade é escolhida no
início (1–9 nas descrições). Não havia pasta
`dodgems` entre os 192 jogos já convertidos
(sequências 01–48) nem entre os outros pedidos
da sequência 49 (Raid over Moscow, Ghostbusters,
Impossible Mission), conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 49 antes de codar — a pasta `dodgems`
foi reservada de imediato (na mesma sequência já
havia `airline`, `alien-intruder`, `autochef` e
`ghostbusters`, de outros pedidos).

Conversão homebrew em implementação original a
partir dessas descrições públicas. Nenhuma ROM
foi baixada e nenhum código ou desenho original
foi copiado — as pistas, os carros e os pontos
são desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 49 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

No título, **D** escolhe o nível/velocidade
(1–5), **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick
começa no modo joystick — quem começa escolhe o
controle, sem misturar no meio (o **Q** é o baixo
do joystick 1).

Seu carro (amarelo) anda **sempre para a frente**
em sentido horário por **quatro pistas
retangulares concêntricas**, comendo os **72
pontos** (10 pontos cada). As setas (**5/6/7/8**
no teclado, direções no joystick) trocam de
pista: a seta **em direção ao centro** entra para
a pista de dentro e a seta **para fora** sai para
a de fora, conforme o lado em que o carro está —
no topo, baixo entra e cima sai; embaixo é o
contrário; no lado direito, esquerda entra; no
esquerdo, direita entra. O **carro adversário**
(vermelho) vem em **sentido contrário** e troca
de pista periodicamente à procura da sua.
**Bater nele custa uma das três vidas** e
reposiciona os carros, com um breve período de
invulnerabilidade piscante. Comer todos os
pontos completa o nível (**bônus de 500**), repõe
os pontos e sobe a velocidade dos dois carros.
**M**/espaço (ou o fogo) **acelera** enquanto
segurado. **P** pausa no teclado (fogo+baixo no
joystick), **A** encerra e **X** volta ao título
(só no teclado). Os pontos vão espelhados nas
variáveis de placar do modo de jogo.

Adaptações declaradas desta conversão: a
velocidade 1–9 das descrições virou o nível 1–5
com **D** (e sobe a cada nível completo); as
quatro pistas, os 72 pontos, os 10 pontos por
ponto, o bônus de 500, o boost com **M**/fogo, a
troca de pista do adversário em direção à pista
do jogador e as velocidades são valores próprios
desta conversão, pois as descrições públicas
fixam as pistas concêntricas com troca pelos
lados, os pontos para comer, o adversário em
sentido contrário, as três vidas e a escolha de
velocidade, mas não as tabelas numéricas
completas.

## Versões e fitas

Três versões do mesmo fonte (`src/dodgems.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura, desenho
incremental), cada uma com a fita principal de
modo de jogo (**TLOAD**) e a alternativa BASIC
(**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real,
regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `dodgems` — 11.339 bytes, BSS `$2D4B` | `dodgems-basic` — 11.092 bytes, BSS `$2F29` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `dodgems-mono` — 11.364 bytes, BSS `$2D64` | `dodgems-mono-basic` — 11.117 bytes, BSS `$2F42` |
| blocos | SG6 64×48 (`$80=$60`) | `dodgems-sg6` — 11.822 bytes, BSS `$2F2E` | `dodgems-sg6-basic` — 11.575 bytes, BSS `$310C` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida a pista é azul,
as bordas verdes, seu carro e os pontos amarelos
e o adversário vermelho; na fiel tudo é preto
sobre branco. Na versão SG6 o pino A/S é global
— não há mistura de texto com blocos, então os
textos vão em letras de bloco e o placar é
encurtado; como a cor SG6 é por bloco de 2×3
elementos, os carros e pontos podem tingir os
elementos vizinhos do mesmo bloco. O EMU1000
não renderiza SG6. Para carregar: monte o WAV da
versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play
na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com pistas e pontos, ajuda, **D** girando
os níveis 1–5 e voltando, início pelo teclado
com 3 vidas, carro sempre andando, troca de
pista para dentro e para fora nos quatro lados
(topo, baixo, esquerda e direita), comer ponto
pontuando, boost com **M**, adversário em
sentido contrário e trocando de pista à procura
do jogador, batida custando uma vida, último
ponto completando o nível com bônus e pontos
repostos, pausa com **P** congelando e retomando,
**X** para o título, **A** encerrando, **M**
jogando de novo, última batida encerrando o jogo
e, em seguida, o modo joystick (fogo começa,
I/Q/Y/1 trocam de pista, fogo acelera e
fogo+baixo pausa e retoma). Resultado: **41/41
verificações nas três versões**, sem violação de
direção do AY. Os previews (`preview*.png`,
título e jogo das três versões) foram gerados
pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
