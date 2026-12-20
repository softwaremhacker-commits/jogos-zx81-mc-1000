# Hieroglyphics — CCE MC-1000

**Troca declarada.** O jogo pedido era *Final
Fantasy VII*, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Square,
lançado em 1997 para PlayStation, sem nenhuma
edição Sinclair. No lugar entrou
**Hieroglyphics**, clássico com edição ZX81
confirmada (Carnell Software, no *ZX Compendium*
de 1983 para o ZX81): decifrar os 39
hieróglifos colocando uma letra ou uma
combinação de vogais sob o símbolo certo, com
uma palavra dada pelo computador para ajudar —
cada erro faz a areia subir na tumba do
explorador Wullie Makeit. Não havia pasta
`hieroglyphics` entre os 252 jogos já
convertidos (sequências 01–63) nem entre os
outros da sequência 64 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 64 antes de codar — a
pasta foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado; os desenhos dos
39 símbolos são próprios.

Preparado por Marcelo Coelho Silva.

Sequência 64 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

O computador dá uma **palavra em hieróglifos**
com uma **dica** (por exemplo, a primeira é
CHAVE, "ABRE A PORTA"). Mova o cursor até um
símbolo, escolha a **letra ou combinação** no
quadro das 39 unidades e coloque-a sob o
símbolo: acertando, o símbolo fica decifrado
para o resto do nível, em todas as palavras;
errando, a **areia sobe** na tumba do
explorador. Fechar a palavra traz a próxima —
as 28 palavras juntas usam os **39 símbolos**,
e decifrar todos passa de nível, com o mapa
sorteado de novo. Areia cheia, a tumba fecha.

Os 39 são **21 letras** (o alfabeto português
sem H, K, Q, W e Y soltos) mais **18
combinações**: CH, LH, NH, RR, SS, QU, GU e os
ditongos AO, OU, EI, AI, EU, OI, IA, IO, UA,
UE e UI. Pontos: acerto **100**, palavra
completa **250 mais o bônus** (o **bônus
começa em 300** por palavra e cai com o tempo —
zerado, a areia sobe de tempos em tempos),
erro **−25** e areia +1, nível decifrado
**1000**; aos **10000** a areia baixa 2. A
**dica** (tecla **B**, só no teclado) revela o
símbolo do cursor por −200 e areia +1. São
**4 dificuldades** (**D** no título; areia
máxima 14/12/10/8, menos 1 por nível). Placar
espelhado nas variáveis de placar do modo de
jogo.

Controles: **5/8** movem o cursor entre os
símbolos, **7/6** giram a escolha no quadro
(pulando as já decifradas), digitar uma **letra**
escolhe a unidade direto (M, P, X e B são
reservadas), **M**/espaço coloca a escolha sob
o símbolo, **B** dica, **P** pausa, **H** ajuda
no título, **X** volta ao título. No título,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). No
joystick, esquerda/direita movem o cursor,
cima/baixo giram a escolha, **fogo** coloca e
**fogo+baixo** pausa (sem dica no joystick).

Adaptações declaradas desta conversão: os 39
como 21 letras + 18 combinações, as palavras
portuguesas com dica, o mapa sorteado a cada
nível, pontos, bônus, dica, areia máxima e
dificuldades são próprios; decifrar os 39
colocando letra ou combinação sob o símbolo,
a palavra dada para ajudar e a areia que sobe
a cada erro são do original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/hieroglyphics.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta
pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental — só a peça, a
casa do quadro, a tumba e o placar que mudam),
cada uma com a fita principal de modo de jogo
(**TLOAD**) e a alternativa BASIC (**LOAD** +
**RUN**), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem o
`--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `hieroglyphics` — 12.260 bytes, BSS `$30E4` | `hieroglyphics-basic` — 12.013 bytes, BSS `$32C2` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `hieroglyphics-mono` — 12.336 bytes, BSS `$3130` | `hieroglyphics-mono-basic` — 12.089 bytes, BSS `$330E` |
| blocos | SG6 64×48 (`$80=$60`) | `hieroglyphics-sg6` — 11.648 bytes, BSS `$2E80` | `hieroglyphics-sg6-basic` — 11.401 bytes, BSS `$305E` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida as peças são
amarelas sobre azul, decifradas em verde, com
a tumba e o quadro das 39 unidades; na fiel
tudo é preto sobre branco, no espírito do
ZX81. Na versão SG6 o pino A/S é global — não
há mistura de texto com blocos, então os textos
vão em letras de bloco, o quadro vira grade de
blocos (verde decifrada, vermelha a escolha) com
a unidade escolhida escrita ao lado, e a cena
vai azul/amarela/vermelha sobre preto. O
EMU1000 não renderiza SG6. Para carregar: monte
o WAV da versão escolhida, rebobine, digite
`TLOAD` (ou `LOAD` e depois `RUN`, na fita
BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com a palavra e a tumba, ajuda,
**D** girando as dificuldades 1–4, início pelo
teclado, bônus decrescendo, cursor **5/8**,
escolha **7/6** e direta por letra, acerto
decifrando o símbolo, erro subindo a areia,
dica **B** revelando com custo, palavra
completa avançando, **P** pausa/retoma,
decifrar os 39 passando de nível, tumba cheia
encerrando o jogo, volta ao título e, em
seguida, o modo joystick (fogo começa e coloca
a letra, direções movem cursor e escolha,
fogo+baixo pausa/retoma). Resultado:
**35/35 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
