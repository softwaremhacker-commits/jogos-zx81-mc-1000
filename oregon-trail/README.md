# Oregon Trail — CCE MC-1000

**Troca declarada.** O jogo pedido era *Summer
Games*, mas não se confirmou edição ZX81 dele nas
descrições públicas: *Summer Games* (Epyx, 1984)
lista Commodore 64, Amiga, Apple II, Atari
2600/7800/8-bit/ST, Master System e ZX Spectrum
(48K, 1988, em compilação), sem ZX81. No lugar
entrou **Oregon Trail** (ZX81, Quicksilva, 1982),
descrito publicamente assim: prática de tiro no
alvo, equipagem inicial com **$700** em cinco
itens (bois, comida, balas, roupas e
suprimentos), partida em **29 de março de 1847**
e rodadas de **duas semanas** escolhendo comprar
no forte, caçar ou seguir viagem, com **rações de
1 a 10**, encontros hostis e eventos ao acaso
(frio, doença, boi manco) afetando velocidade e
inventário rumo a Oregon. Não havia pasta
`oregon-trail` entre os 196 jogos já convertidos
(sequências 01–49) nem entre os outros pedidos da
sequência 50 (Winter Games, World Games,
California Games), conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 50 antes de codar — a pasta
`oregon-trail` foi reservada de imediato (na mesma
sequência já havia `castle-colditz`,
`man-eating-budgies` e `slalom`, de outros
pedidos).

Conversão homebrew em implementação original a
partir dessas descrições públicas. Nenhuma ROM
foi baixada e nenhum código ou desenho original
foi copiado — a pradaria, as montanhas, a carroça
com bois e o cervo são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 50 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

No título, **D** escolhe o ritmo da viagem
(1–3: mais rápido anda mais milhas, mas come
mais e cansa), **H** abre a ajuda, **M**/espaço/
ENTER começam pelo teclado e o **fogo** do
joystick começa no modo joystick — quem começa
escolhe o controle, sem misturar no meio (o **Q**
é o baixo do joystick 1). Nos menus, cima/baixo
(**7/6** no teclado) escolhem, esquerda/direita
(**5/8**) ajustam quantidades e **M**/espaço (ou
o fogo) confirma.

A partida abre com a **prática de tiro**: um
cervo atravessa a pradaria e o tiro (**M**/fogo)
acerta quando ele passa pela mira central — três
tiros ou três cervos. Depois vem a **equipagem
com $700**: bois ($40), comida (50 por $25),
balas (20 por $10), roupas ($10) e suprimentos
($15), comprando e vendendo de volta com
esquerda/direita; sem bois e comida não se parte.
Cada **rodada são duas semanas**: no menu,
**SEGUIR** avança as milhas conforme bois, ritmo
e ração, consome comida e sorteia um evento;
**CAÇAR** (uma vez por rodada, 10 balas por tiro,
três tiros) traz 70 de comida por acerto;
**FORTE** vende os mesmos itens 50% mais caros; e
**RAÇÃO 1–10** regula consumo e saúde (ração
baixa adoece, alta recupera). Os eventos incluem
tempestade, boi manco, doença (suprimentos
ajudam), frio forte (roupas protegem), carroça
quebrada, comida achada, **hostis** (lutar no
tiroteio, fugir perdendo carga ou negociar por
$30) e **rio** (fordar com risco, balsa por $25
ou esperar perdendo comida e tempo). Vence quem
completa as **2.000 milhas** antes do inverno
(17 rodadas); saúde zero ou ficar sem bois
encerra a viagem. Os pontos são as milhas mais
25 por acerto, com bônus de dinheiro, saúde e
comida na chegada, espelhados nas variáveis de
placar do modo de jogo. **P** pausa no teclado
(fogo+baixo no joystick), **A** abandona e **X**
volta ao título (só no teclado).

Adaptações declaradas desta conversão: os preços
e lotes da equipagem, o ritmo 1–3 com **D**, as
milhas por rodada, o consumo por ração, os
efeitos numéricos dos eventos, a caça como tiro
ao cervo na mira central (três tiros), o forte
50% mais caro, o limite de 17 rodadas até o
inverno e a pontuação são valores próprios desta
conversão, pois as descrições públicas fixam os
$700, os cinco itens, a prática de tiro, as
rodadas de duas semanas com comprar/caçar/seguir,
as rações de 1 a 10 e os tipos de evento, mas não
as tabelas numéricas completas.

## Versões e fitas

Três versões do mesmo fonte
(`src/oregon-trail.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo
AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS gerados com `-Cz--fast` (para emulador; em
hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `oregon-trail` — 15.138 bytes, BSS `$3C22` | `oregon-trail-basic` — 14.891 bytes, BSS `$3E00` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `oregon-trail-mono` — 15.199 bytes, BSS `$3C5F` | `oregon-trail-mono-basic` — 14.952 bytes, BSS `$3E3D` |
| blocos | SG6 64×48 (`$80=$60`) | `oregon-trail-sg6` — 15.586 bytes, BSS `$3DE2` | `oregon-trail-sg6-basic` — 15.339 bytes, BSS `$3FC0` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o céu e o painel
são azuis, a pradaria verde, as montanhas e a
carroça vermelhas e o toldo, os bois e os textos
amarelos; na fiel tudo é preto sobre branco. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco, o HUD e os menus são encurtados
e a equipagem vai em duas colunas; como a cor
SG6 é por bloco de 2×3 elementos, a carroça e os
bois podem tingir os elementos vizinhos do mesmo
bloco. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com carroça e $700, ajuda, **D** girando
os ritmos 1–3 e voltando, início pelo teclado na
prática de tiro, alvo se movendo e tiro acertando
na mira, equipagem comprando e vendendo bois e
completando os cinco itens com os $700, partida
para o menu de viagem, ração subindo e descendo,
caça acertando, gastando balas e trazendo comida
(segunda caça na rodada barrada), seguir
avançando milhas e rodada com evento, forte
vendendo boi a $60 e voltando, hostis com fuga e
com tiroteio, rio com balsa de $25, pausa com
**P** congelando e retomando, chegada às 2.000
milhas vencendo, **M** jogando de novo, **A**
encerrando, **X** para o título, saúde zero
encerrando sem vencer e, em seguida, o modo
joystick (fogo começa, atira na prática, compra
com direita e fogo, desce com **Q** até PARTIR,
parte e pausa com fogo+baixo). Resultado:
**53/53 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
