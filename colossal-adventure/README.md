# Colossal Adventure — CCE MC-1000

**Troca declarada.** O jogo pedido era *The
Sims*, mas não se confirmou edição ZX81 dele
nas descrições públicas: é da Maxis/Electronic
Arts, lançado em 2000 para PC, sem nenhuma
edição Sinclair. No lugar entrou **Colossal
Adventure**, clássico com edição ZX81
confirmada (Level 9 Computing, 1982; consta da
lista de jogos do ZX81 e os manuais/resenhas da
edição Level 9 descrevem a versão completa do
clássico de mainframe): explorar a caverna,
achar os tesouros e trazê-los de volta, com
lamparina, anões que atiram machados, poços,
magia e limite de itens carregados — a Level 9
cortou o limite para quatro. Não havia pasta
`colossal-adventure` entre os 260 jogos já
convertidos (sequências 01–65) nem entre os
outros da sequência 66 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 66 antes de codar — a
pasta foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código, texto
ou desenho original foi copiado; o mapa, os
desenhos e os textos são próprios.

Preparado por Marcelo Coelho Silva.

Sequência 66 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você parte da **cabana** na entrada de uma
caverna-labirinto gerada a cada nível. Ande
sobre os **tesouros** (losangos vermelhos) para
pegá-los — a **mochila leva 4**, o limite da
Level 9 — e volte à cabana para **depositar**
(200 pontos cada; pegar vale 50). Depositados
todos, o nível fecha com o bônus da lamparina
restante e **M** desce para o próximo nível,
com mais tesouros e anões.

A **lamparina** gasta com o tempo (o depósito
recarrega parte dela); se apagar, custa uma
vida. Os **anões** (verdes) perseguem você pelos
corredores: encostar num anão ou cair num
**poço** custa uma das 3 vidas e você renasce
na cabana (depositando o que carregava). O
**fogo gira o machado**: anão encostado morre
(100 pontos) e outro aparece depois. A palavra
mágica **XYZZY** (tecla **B**, só no teclado)
teleporta de volta à cabana por 50 pontos.
Poço nunca fecha o único corredor até um
tesouro: se fecharia, ele vira chão na geração
do mapa. Placar espelhado nas variáveis de
placar do modo de jogo.

São **4 dificuldades** (**D** no título):
3, 4, 6 e 8 tesouros, 1, 1, 2 e 3 anões e
lamparina cada vez mais curta.

Controles: **5/6/7/8** andam (segurar repete),
**M**/espaço gira o machado, **B** magia XYZZY,
**P** pausa, **H** ajuda no título, **X** volta
ao título. No título, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no
modo joystick — quem começa escolhe o controle,
sem misturar no meio (o **Q** é o baixo do
joystick 1). No joystick, as direções andam,
**fogo** gira o machado e **fogo+baixo** pausa
(sem magia no joystick).

Adaptações declaradas desta conversão: o
adventure de texto vira exploração gráfica em
grade numa caverna-labirinto gerada; pegar
andando sobre o tesouro, depositar na cabana,
os pontos, as 3 vidas, as dificuldades e o
crescimento por nível são próprios; explorar a
caverna, achar os tesouros e trazê-los de
volta, lamparina que gasta, anões perigosos,
poços, magia e o limite de 4 itens são do
original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/colossal-adventure.c`, z88dk `+mc1000`,
modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental — só as
células e o placar que mudam), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV
e CAS gerados com `-Cz--fast` (para emulador;
em hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `colossal-adventure` — 13.434 bytes, BSS `$357A` | `colossal-adventure-basic` — 13.187 bytes, BSS `$3758` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `colossal-adventure-mono` — 13.474 bytes, BSS `$35A2` | `colossal-adventure-mono-basic` — 13.227 bytes, BSS `$3780` |
| blocos | SG6 64×48 (`$80=$60`) | `colossal-adventure-sg6` — 13.009 bytes, BSS `$33D1` | `colossal-adventure-sg6-basic` — 12.762 bytes, BSS `$35AF` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida as paredes são
amarelas, os corredores azuis, você é amarelo,
os tesouros vermelhos, os anões e a cabana
verdes; na fiel tudo é preto sobre branco, no
espírito do ZX81. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos,
então os textos vão em letras de bloco e a
caverna vira blocos grossos (a cor no SG6 é por
byte de 6 elementos, então as fronteiras
parede/corredor são simplificadas), sobre
preto. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada,
**sem pokes para o essencial** (só lê o mapa,
como quem vê a tela, e navega de verdade):
título animado com caverna, cabana e tesouros,
ajuda, **D** girando as dificuldades 1–4,
início pelo teclado, lamparina gastando,
navegar até um tesouro e pegar, magia **B**
voltando e depositando, **P** pausa/retoma,
pegar os tesouros restantes, voltar à cabana e
completar o nível, **M** começando o nível
seguinte mais fundo, **X** ao título e, em
seguida, o modo joystick (fogo começa,
direções I/Q/Y/1 movem, fogo gira o machado,
navega até um tesouro, fogo+baixo
pausa/retoma). Resultado: **26/26 verificações
nas três versões**, sem violação de direção do
AY. Os previews (`preview*.png`, título e jogo
das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
