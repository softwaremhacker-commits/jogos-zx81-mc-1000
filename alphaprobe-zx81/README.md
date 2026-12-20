# Alphaprobe — CCE MC-1000

**Troca declarada.** O jogo pedido era *Battlezone*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: as listas de plataformas de *Battlezone*
(Atari, 1980) trazem arcade, Atari 2600, Apple II,
VIC-20, Commodore 64, ZX Spectrum (Quicksilva, 1984),
IBM PC, Atari 8-bit e Atari ST, sem ZX81; e o clone
de tanques em 3D já foi convertido neste conjunto
(*3D Combat Zone*). No lugar entrou **Alphaprobe**,
da Artic Computing (ZX81, 1982). As resenhas da época
o descrevem assim: como comandante da sonda NSS
Alphaprobe, você é solto pela nave-mãe nos céus de
planetas estranhos e precisa guiar a descida e pousar
com segurança, alcançar depósitos de combustível para
reabastecer e plataformas de lançamento para ser
levado a novos planetas; o jogo acaba se o
combustível acabar ou se você bater, há cinco graus
de dificuldade — no mais difícil, esporos perigosos
no ar — e uma superfície nova é gerada a cada
partida. Não havia pasta `alphaprobe-zx81` entre os
176 jogos já convertidos (sequências 01–44) nem entre
os outros da sequência 45 (Asteroids Deluxe, Black
Widow, Gravitar), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — a
sonda, o solo e as bases são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 45 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–5), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

A sonda cai sob gravidade sobre um planeta de
superfície irregular, gerada a cada planeta. Guie a
descida com as setas **5/8** (empuxo lateral),
**7** ou **fogo** (empuxo principal, para cima) e
**6** (empurrão para baixo) — ou as direções e o
botão do joystick. Todo empuxo gasta combustível, e
sem combustível não há empuxo: a sonda cai. Pouse
**devagar e sem deriva lateral** na base amarela de
**combustível** (com tanque) para reabastecer até
encher (+100 pontos) e decolar de novo com o empuxo
principal; pouse na base vermelha de **lançamento**
(com torre) para ser levado ao planeta seguinte
(+500 pontos mais o dobro do combustível restante).
Bater no solo fora das bases, pousar rápido demais ou
tocar um **esporo** destrói a sonda. Você tem **três
sondas**; os pontos vão espelhados nas variáveis de
placar do modo de jogo. Nos níveis mais altos o
tanque inicial é menor, a gravidade aperta, a
tolerância de pouso diminui e, do nível 3 em diante,
esporos derivam pelo céu. **P** pausa no teclado,
**fogo+baixo** pausa no joystick, **A** encerra e
**X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: as três
sondas, os controles de empuxo (inclusive o empurrão
para baixo), só as duas bases aceitarem pouso, a
pontuação, os tamanhos de tanque por nível, os
esporos a partir do nível 3 (as descrições os citam
no nível mais difícil) e as velocidades são valores
próprios desta conversão, pois as descrições
públicas fixam a descida guiada, o pouso seguro, os
depósitos de combustível, as plataformas de
lançamento, os cinco níveis, os esporos e a
superfície nova a cada partida, mas não as tabelas
numéricas.

## Versões e fitas

Três versões do mesmo fonte
(`src/alphaprobe-zx81.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo AY
com o registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita principal
de modo de jogo (**TLOAD**) e a alternativa BASIC
(**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real, regrave
sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `alphaprobe-zx81` — 11.275 bytes, BSS `$2D0B` | `alphaprobe-zx81-basic` — 11.028 bytes, BSS `$2EE9` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `alphaprobe-zx81-mono` — 11.310 bytes, BSS `$2D2E` | `alphaprobe-zx81-mono-basic` — 11.063 bytes, BSS `$2F0C` |
| blocos | SG6 64×48 (`$80=$60`) | `alphaprobe-zx81-sg6` — 11.750 bytes, BSS `$2EE6` | `alphaprobe-zx81-sg6-basic` — 11.503 bytes, BSS `$30C4` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo `build.sh`.
Na versão colorida a sonda é amarela com chama
vermelha, o solo verde sobre o céu azul, a base de
combustível amarela e a de lançamento vermelha; na
fiel tudo é preto sobre branco. Na versão SG6 o pino
A/S é global — não há mistura de texto com blocos,
então os textos vão em letras de bloco e o placar é
encurtado; como a cor SG6 é por bloco de 2×3
elementos, a sonda pode tingir os elementos vizinhos
do mesmo bloco. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida, rebobine,
digite `TLOAD` (ou `LOAD` e depois `RUN`, na fita
BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com a
sonda e o solo, ajuda, **D** girando os níveis 1–5 e
voltando, início pelo teclado com três sondas,
planeta 1 e tanque cheio, a gravidade fazendo descer,
o fogo e o **7** empurrando para cima e gastando
combustível, o **6** empurrando para baixo, os
empuxos laterais **5/8**, o pouso devagar na base de
combustível pontuando e reabastecendo até encher, a
decolagem, o pouso na base de lançamento levando ao
planeta 2 com bônus, o esporo destruindo a sonda, a
batida no solo perdendo sonda, a perda da última
sonda encerrando, **M** jogando de novo, pausa com
**P** congelando e retomando, **X** para o título,
**A** encerrando e, em seguida, o modo joystick
(fogo começa e empuxa gastando combustível, I/Q/Y/1
empurram nas quatro direções, fogo+baixo pausa e
retoma). Resultado: **38/38 verificações nas três
versões**, sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no
aparelho confirma.
