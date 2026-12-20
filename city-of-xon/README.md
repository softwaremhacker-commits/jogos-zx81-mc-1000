# City of Xon — CCE MC-1000

**Troca declarada.** O jogo pedido era *Zaxxon*,
mas não se confirmou edição ZX81 clássica dele
nas descrições públicas: as conversões de
*Zaxxon* (Sega, 1981/82) listam ZX Spectrum e
outras máquinas, sem ZX81. No lugar entrou
**City of Xon** (ZX81/TS1000, PleasanTrees
Programming, 16K), descrito publicamente como o
"Zaxxon do ZX81/TS1000": tiro isométrico sobre
uma crista fortificada que cerca um vale, nave
subindo e descendo, duas armas (disruptor, mais
potente, e phaser), armadura liga/desliga,
combustível gasto ao mover, atirar e manter a
armadura, reposto com o gancho ou convertendo
pontos; bater ou ficar sem combustível encerra
o jogo; com 300000 pontos (ou duas horas) surge
a chance de agarrar Xon com o gancho. Obstáculos
descritos: baterias de fótons, silos de mísseis,
fábricas de robôs, castelo e campos de radiação,
com janelas de combustível, tempo, pontos e
status nas bordas. Não havia pasta `city-of-xon`
entre os 188 jogos já convertidos (sequências
01–47) nem entre os outros pedidos da sequência
48 (Congo Bongo, Tapper, Spy Hunter), conferido
em `jogos-zx81-mc1000-github/repo/` e na pasta
da sequência 48 antes de codar.

Conversão homebrew em implementação original a
partir dessas descrições públicas. Nenhuma ROM
foi baixada e nenhum código ou desenho original
foi copiado — a nave, a crista e os alvos são
desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 48 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

No título, **D** escolhe o nível (1–5), **H**
abre a ajuda, **M**/espaço/ENTER começam pelo
teclado e o **fogo** do joystick começa no modo
joystick — quem começa escolhe o controle, sem
misturar no meio (o **Q** é o baixo do joystick
1).

Você voa sobre a crista fortificada, que rola
sem parar. **5/8** mudam a profundidade (sair/
entrar na tela) e **7/6** a altitude — a
**sombra no chão** e o altímetro (**ALT** no
topo) mostram a altura. Destrua os armamentos
de Xon: tanques de combustível, baterias de
fótons, silos, fábricas e o castelo; baterias e
silos atiram mísseis de volta, e os campos de
radiação não podem ser destruídos nem
atravessados baixo. **M**/espaço dispara o
**phaser** (fraco e barato) e **N** o
**disruptor** (três vezes a força e três vezes
o combustível). **S** liga/desliga a **armadura**
(escudo): ligada, ela segura míssil e abre
caminho na colisão, mas drena combustível.
**G** lança o **gancho**: sobre um tanque de
combustível, ele repõe o tanque; **C** converte
500 pontos em combustível. Mover, atirar, manter
a armadura e o próprio voo gastam combustível —
**bater ou ficar sem combustível encerra o
jogo**, como nas descrições. Aos **3000 pontos**
Xon aparece na crista: chegue perto, na
profundidade e altitude certas, e agarre-o com
o gancho (**G**) para vencer. No joystick,
direções voam, fogo dispara o phaser,
fogo+cima liga/desliga a armadura, fogo+esquerda
lança o gancho, fogo+direita converte pontos e
fogo+baixo pausa. **P** pausa no teclado, **A**
encerra e **X** volta ao título (só no teclado).
Os pontos vão espelhados nas variáveis de placar
do modo de jogo.

Adaptações declaradas desta conversão: a meta
de 300000 pontos (ou duas horas) virou **3000
pontos** nesta escala; os cinco níveis de
dificuldade, os valores de pontos (combustível
50, bateria 100, silo 150, fábrica 250, castelo
300, gancho de combustível 100, Xon 1000), os
custos de combustível (phaser 1, disruptor 3,
conversão 500→20, gancho +35), as alturas e
resistências dos alvos, os mísseis que perseguem
a altitude e as velocidades são valores próprios
desta conversão, pois as descrições públicas
fixam o voo isométrico sobre a crista, as duas
armas, a armadura liga/desliga, a economia de
combustível com gancho e conversão, o fim ao
bater ou sem combustível e o gancho em Xon no
fim, mas não as tabelas numéricas completas.

## Versões e fitas

Três versões do mesmo fonte (`src/city-of-xon.c`,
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
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `city-of-xon` — 15.085 bytes, BSS `$3BED` | `city-of-xon-basic` — 14.838 bytes, BSS `$3DCB` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `city-of-xon-mono` — 15.120 bytes, BSS `$3C10` | `city-of-xon-mono-basic` — 14.873 bytes, BSS `$3DEE` |
| blocos | SG6 64×48 (`$80=$60`) | `city-of-xon-sg6` — 15.570 bytes, BSS `$3DD2` | `city-of-xon-sg6-basic` — 15.323 bytes, BSS `$3FB0` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o céu é azul, a
crista verde, a nave e os tanques amarelos e os
armamentos vermelhos; na fiel tudo é preto sobre
branco. Na versão SG6 o pino A/S é global — não
há mistura de texto com blocos, então os textos
vão em letras de bloco e o placar é encurtado;
como a cor SG6 é por bloco de 2×3 elementos, a
nave e os alvos podem tingir os elementos
vizinhos do mesmo bloco. O EMU1000 não renderiza
SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e
depois `RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com a crista e os alvos, ajuda, **D**
girando os níveis 1–5 e voltando, início pelo
teclado com combustível cheio e altitude 24,
altitude e profundidade nas quatro direções,
phaser destruindo bateria e pontuando, disruptor
derrubando fábrica de uma vez, fortaleza rolando
e novos alvos surgindo, combustível diminuindo,
gancho pegando combustível, **C** convertendo
pontos, **S** ligando/desligando a armadura,
armadura abrindo caminho na colisão, 3000 pontos
fazendo Xon aparecer, gancho em Xon vencendo,
**M** jogando de novo, pausa com **P** congelando
e retomando, **X** para o título, **A**
encerrando, bater na fortaleza encerrando,
míssil inimigo encerrando sem armadura, ficar
sem combustível encerrando e, em seguida, o modo
joystick (fogo começa, I/Q/Y/1 voam nas quatro
direções, fogo dispara o phaser e destrói a
bateria, fogo+baixo pausa e retoma). Resultado:
**43/43 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
