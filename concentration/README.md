# Concentration — CCE MC-1000

**Troca declarada.** O jogo pedido era *Super
Mario 64*, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Nintendo,
lançado em 1996 para o Nintendo 64, sem
nenhuma edição Sinclair. No lugar entrou
**Concentration**, clássico com edição ZX81
confirmada (International Publishing &
Software, 1982; o catálogo do World of
Spectrum o lista como "Concentration. Memory
game. ZX81"): o jogo da memória — cartas
viradas para baixo, virar duas por vez, par
igual fica e joga de novo, par diferente
desvira e passa a vez, e quem junta mais
pares vence. Não havia pasta `concentration`
entre os 256 jogos já convertidos (sequências
01–64) nem entre os outros da sequência 65 no
momento da reserva, conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 65 antes de codar — a pasta foi
reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado; os desenhos dos
18 símbolos são próprios.

Preparado por Marcelo Coelho Silva.

Sequência 65 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

O tabuleiro embaralha os pares de símbolos
virados para baixo. Na sua vez, mova o cursor
e **vire duas cartas**: se forem o mesmo
símbolo, o par fica virado (verde), vale
**100 pontos** e você **joga de novo**; se
forem diferentes, elas desviram depois de um
instante e a **vez passa**. Quem fechar o
tabuleiro com **mais pares** vence e leva o
**bônus de tempo** restante. **M** no fim do
tabuleiro começa o próximo nível, com
tabuleiro maior.

São **4 dificuldades** (**D** no título):
tabuleiros **4×3** (6 pares), **4×4** (8),
**6×4** (12) e **6×6** (18), crescendo a cada
nível até o maior. O adversário padrão é a
**CPU**, com memória imperfeita — lembra parte
do que foi virado e fica mais forte nas
dificuldades e níveis altos; **T** no título
troca para **2 jogadores** no mesmo controle,
alternando a vez. A **espiada** (tecla **B**,
só no teclado, só na vez do P1 e antes de
virar a primeira) mostra todas as cartas por
instantes e custa **50 pontos**. Placar
espelhado nas variáveis de placar do modo de
jogo.

Controles: **5/6/7/8** movem o cursor,
**M**/espaço vira a carta, **B** espia,
**P** pausa, **H** ajuda no título, **X**
volta ao título. No título, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick
começa no modo joystick — quem começa escolhe
o controle, sem misturar no meio (o **Q** é o
baixo do joystick 1). No joystick, as
direções movem o cursor, **fogo** vira a carta
e **fogo+baixo** pausa (sem espiada no
joystick).

Adaptações declaradas desta conversão: os
tamanhos de tabuleiro e o crescimento por
nível, a CPU de memória imperfeita, o modo de
2 jogadores, os 100 pontos por par, o bônus
de tempo e a espiada de 50 são próprios;
virar duas cartas, par que fica e repete a
vez, erro que desvira e passa a vez e mais
pares vencendo são do original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/concentration.c`, z88dk `+mc1000`, modo
de jogo, IRQ própria, matriz de teclado direta
pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental — só a carta, o
cursor e o placar que mudam), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV
e CAS gerados com `-Cz--fast` (para emulador;
em hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `concentration` — 11.663 bytes, BSS `$2E8F` | `concentration-basic` — 11.416 bytes, BSS `$306D` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `concentration-mono` — 11.886 bytes, BSS `$2F6E` | `concentration-mono-basic` — 11.639 bytes, BSS `$314C` |
| blocos | SG6 64×48 (`$80=$60`) | `concentration-sg6` — 11.270 bytes, BSS `$2D06` | `concentration-sg6-basic` — 11.023 bytes, BSS `$2EE4` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida as cartas são
azuis de verso, amarelas viradas com o símbolo
colorido e verdes quando o par fecha; na fiel
tudo é preto sobre branco, no espírito do
ZX81, com o par fechado em preto. Na versão
SG6 o pino A/S é global — não há mistura de
texto com blocos, então os textos vão em
letras de bloco e os símbolos viram blocos
grossos (a cor no SG6 é por byte de 6
elementos, então o desenho do símbolo é
simplificado, mas os dois do par ficam
idênticos), com a cena azul/amarela/verde/
vermelha sobre preto. O EMU1000 não renderiza
SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com tabuleiro 4×3 e par de
amostra virado, ajuda, **D** girando as
dificuldades 1–4 com o tabuleiro mudando,
**T** ligando e desligando os 2 jogadores,
início pelo teclado, bônus decrescendo, cursor
**5/6/7/8**, primeira carta virando, erro
desvirando e passando a vez, a CPU virando
cartas sozinha e devolvendo a vez, espiada
**B**, par ficando e repetindo a vez com
pontos, **P** pausa/retoma, último par
fechando o tabuleiro com vitória, **M**
começando o nível seguinte maior, **X** ao
título e, em seguida, o modo joystick (fogo
começa e vira o par, direções I/Q/Y/1 movem o
cursor, fogo+baixo pausa/retoma). Resultado:
**38/38 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três
versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
