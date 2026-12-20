# ZOR — Batalha dos Robôs — CCE MC-1000

**Troca declarada.** O jogo pedido era *Robotron
2084*, mas não se confirmou edição ZX81 dele nas
descrições públicas: as listas de plataformas do
*Robotron 2084* (Williams, 1982) trazem arcade, Atari
8-bit/5200/7800, VIC-20, Commodore 64, Apple II, IBM
PC, BBC Micro, Atari 7800/ST/Lynx e outras, sem ZX81
— a conversão ZX Spectrum da Atarisoft foi cancelada
antes do lançamento, e no ZX81 há apenas um clone
recente (*Robotack 2024*), que exige 32K e hardware
extra e não é o clássico da época. No lugar entrou
**ZOR — Battle of the Robots** (Pixel Productions,
ZX81 16K, 1982, vendido pela Quicksilva na mesma
fita do *Subspace Striker*), o duelo de robôs
clássico do ZX81. As regras recriadas vêm das
descrições públicas da época: num planeta remoto e
estéril, o robô da Terra enfrenta o campeão de Zor
pela honra e supremacia da Terra; os dois começam
igualmente armados com **2.500 MJ** de energia, que
pode ser usada como arma ou como escudo; ao ser
atacado, o jogador levanta o **escudo (0 a 9)**;
além do alcance visual só há **duas armas**, entre
elas os **seis mísseis** de longo alcance; dentro
do alcance visual são **três armas**, incluindo os
raios de plasma; os robôs vão se aproximando até
parar a **100 m** um do outro. Não havia pasta
`zor-battle-of-the-robots` entre os 168 jogos já
convertidos (sequências 01–42) nem entre os outros
da sequência 43 (Sinistar, Star Wars e Tron),
conferido em `jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — os
dois robôs de combate são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 43 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–3), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

O duelo é por rodadas, com os dois robôs frente a
frente no planeta estéril e as barras de energia no
topo. A cada rodada **Zor ataca primeiro**: ajuste o
**escudo de 0 a 9** com cima/baixo (setas **7/6** no
teclado, direções no joystick) e confirme com o
**fogo** (espaço/M ou botão). O escudo custa
**12 MJ por ponto** e reduz o dano em **30 MJ por
ponto** — escudo 9 quase anula o tiro, mas a energia
gasta faz falta se Zor errar. Depois escolha a arma
com cima/baixo e atire com o fogo: longe (acima de
300 m) só há **míssil** (seis no total, dano alto,
acerto mais difícil) e **laser** (barato e certeiro);
a 300 m ou menos entra o **plasma**, forte e muito
certeiro. Cada arma também custa energia (80/50/100
MJ), e o campeão de Zor levanta o próprio escudo a
cada tiro seu. A distância fecha de **900 m até
100 m**, 100 m por rodada, e de perto os tiros dos
dois lados acertam mais. Vence quem zerar a energia
do outro: na vitória, os pontos são a energia que
sobrou mais 100 por míssil não usado, espelhados nas
variáveis de placar do modo de jogo. Nos níveis 2 e
3, Zor acerta mais e bate mais forte. **P** pausa no
teclado, **fogo+baixo** pausa no joystick, **A**
encerra e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: os valores de
custo, dano e chance de acerto de cada arma e do
escudo, a distância inicial de 900 m fechando 100 m
por rodada, o alcance visual em 300 m, os três
níveis de dificuldade e a pontuação final são
valores próprios desta conversão, pois as descrições
públicas fixam os 2.500 MJ, o escudo 0–9, os seis
mísseis, as duas/três armas e a parada a 100 m, mas
não as tabelas numéricas; o laser é o nome dado aqui
à segunda arma de longo alcance.

## Versões e fitas

Três versões do mesmo fonte
(`src/zor-battle-of-the-robots.c`, z88dk `+mc1000`,
modo de jogo, IRQ própria, matriz de teclado direta
pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a alternativa
BASIC (**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `zor-battle-of-the-robots` — 11.536 bytes, BSS `$2E10` | `zor-battle-of-the-robots-basic` — 11.289 bytes, BSS `$2FEE` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `zor-battle-of-the-robots-mono` — 11.556 bytes, BSS `$2E24` | `zor-battle-of-the-robots-mono-basic` — 11.309 bytes, BSS `$3002` |
| blocos | SG6 64×48 (`$80=$60`) | `zor-battle-of-the-robots-sg6` — 11.897 bytes, BSS `$2F79` | `zor-battle-of-the-robots-sg6-basic` — 11.650 bytes, BSS `$3157` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida o robô da Terra é amarelo, o campeão de Zor
vermelho e o escudo verde sobre o céu azul; na fiel
tudo é preto sobre branco. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos, então os
textos vão em letras de bloco e o placar é encurtado,
sem as barras de energia; como a cor SG6 é por bloco
de 2×3 elementos, um robô pode tingir os elementos
vizinhos do mesmo bloco. O EMU1000 não renderiza SG6.
Para carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois `RUN`, na
fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com os
dois robôs, ajuda, **D** mudando e voltando o nível,
início pelo teclado com 2.500 MJ dos dois lados,
900 m e seis mísseis, escudo subindo e descendo com
cima/baixo, escudo 9 custando energia e Zor atacando,
menu longe só com míssil e laser alternando, míssil
consumido e distância fechando para 800 m, plasma
como terceira arma a 300 m, distância parando nos
100 m, míssil sem estoque não disparando e laser
disparando no lugar, vitória derrubando o campeão,
**M** jogando de novo, pausa com **P** congelando e
retomando, derrota ficando sem energia, **X** para o
título, **A** encerrando e, em seguida, o modo
joystick (fogo começa, I/Q ajustam o escudo, fogo
levanta o escudo e depois atira fechando a distância,
fogo+baixo pausa e retoma). Resultado: **35/35
verificações nas três versões**, sem violação de
direção do AY. Os previews (`preview*.png`, título e
jogo das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.
