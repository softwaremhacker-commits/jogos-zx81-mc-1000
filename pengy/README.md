# Pengy — CCE MC-1000

**Troca declarada.** O jogo pedido era *Baldur's
Gate*, mas não se confirmou edição ZX81 dele nas
descrições públicas: *Baldur's Gate* é da BioWare,
lançado em 1998 para Windows, sem nenhuma edição
Sinclair. No lugar entrou **Pengy**, clássico com
edição ZX81 confirmada (Fawkes Computing, 1984,
ZX81 de 16K, nas listas públicas de jogos do ZX81
e no acervo de fitas da máquina): o clone do Pengo
para o ZX81, o pinguim que empurra blocos de gelo
e esmaga as abelhas do campo gelado. Não havia
pasta `pengy` entre os 248 jogos já convertidos
(sequências 01–62) nem entre os outros da
sequência 63 no momento da reserva, conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 63 antes de codar — a pasta foi reservada
de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado.

Preparado por Marcelo Coelho Silva.

Sequência 63 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você é o pinguim no meio de um **campo de blocos
de gelo** (13×11). Ande pelas casas vazias e
**empurre os blocos**: o bloco desliza até bater
na parede ou noutro bloco, **esmagando as
abelhas** que estiverem no caminho. Bloco
encostado, sem espaço para deslizar, **se desfaz**
ao ser empurrado — mas o **bloco de diamante**
não quebra. Alguns blocos guardam **ovos**: quando
uma abelha morre, um ovo **eclode** e nasce outra;
quebrar o bloco do ovo elimina o ovo. São **3
abelhas e 4 ovos** por nível — limpar os 7 passa
de nível. Alinhar os **3 diamantes** lado a lado
dá bônus. As abelhas perseguem o pinguim e também
desfazem blocos de gelo para chegar até ele; ser
picado tira uma vida (são **3 vidas**).

Pontos: esmagar **400 × combo** (duas de uma vez
valem 400 + 800, e assim por diante), desfazer
gelo **30**, quebrar ovo **500**, joias alinhadas
**1000**, nível completo **500 mais o bônus
restante**; o **bônus começa em 500 e cai com o
tempo** — zerado, as abelhas aceleram. Vida extra
aos **10000**. São **4 dificuldades** (**D** no
título; velocidade das abelhas). Placar espelhado
nas variáveis de placar do modo de jogo.

Controles: **5/6/7/8** andam
esquerda/baixo/cima/direita (encostar num bloco
vira o pinguim para ele), **M**/espaço empurra o
bloco da frente, **P** pausa, **H** ajuda no
título, **X** volta ao título. No título,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). No
joystick, direções andam, **fogo** empurra e
**fogo+baixo** pausa.

Adaptações declaradas desta conversão: campo
13×11, 3 abelhas e 4 ovos por nível, 3 vidas,
pontos (esmagar 400 × combo, gelo 30, ovo 500,
joias 1000, nível 500 mais bônus), bônus inicial
500 caindo com o tempo (zerado, as abelhas
aceleram), vida extra aos 10000, velocidades e 4
dificuldades são próprios, e não há o
atordoamento ao empurrar a parede; empurrar gelo
que desliza e esmaga, bloco encostado que se
desfaz, ovos que eclodem, três diamantes
alinhados e abelhas que desfazem blocos são do
original descrito.

## Versões e fitas

Três versões do mesmo fonte (`src/pengy.c`, z88dk
`+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7
reescrito a cada varredura, desenho incremental —
só as células que mudam, o pinguim, as abelhas e
o placar quando muda), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS gerados com `-Cz--fast` (para emulador; em
hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `pengy` — 12.192 bytes, BSS `$30A0` | `pengy-basic` — 11.945 bytes, BSS `$327E` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `pengy-mono` — 12.228 bytes, BSS `$30C4` | `pengy-mono-basic` — 11.981 bytes, BSS `$32A2` |
| blocos | SG6 64×48 (`$80=$60`) | `pengy-sg6` — 11.281 bytes, BSS `$2D11` | `pengy-sg6-basic` — 11.034 bytes, BSS `$2EEF` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o campo é azul com
gelo amarelo, diamantes e abelhas vermelhos e o
pinguim vermelho de barriga amarela; na fiel tudo
é preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em letras
de bloco e a cena vai azul/amarela/vermelha sobre
preto, com objetos sólidos. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da
versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play
na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título
animado com o pinguim passeando no gelo, ajuda,
**D** girando as dificuldades 1–4, início pelo
teclado, bônus decrescendo, andar **5/6/7/8**,
gelo deslizando e esmagando abelha, gelo e ovo
encostados quebrando (30 e 500), três joias
alinhadas valendo 1000, picada tirando vida, ovo
eclodindo após esmagar, limpar o campo passando
de nível, **P** pausa/retoma, última vida
encerrando o jogo, volta ao título e, em seguida,
o modo joystick (fogo começa e empurra, direções
andam, fogo+baixo pausa/retoma). Resultado:
**35/35 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
