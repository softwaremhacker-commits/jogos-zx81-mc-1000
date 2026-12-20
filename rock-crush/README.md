# Rock Crush — CCE MC-1000

**Troca declarada.** O jogo pedido era *Street
Fighter II*, mas não se confirmou edição ZX81
dele nas descrições públicas: a edição Sinclair
encontrada é ZX Spectrum 128K (U.S. Gold, 1993),
sem ZX81. No lugar entrou **Rock Crush**,
clássico com edição ZX81 confirmada (Steven
McDonald, 1985, ZX81 de 16K): guiar Diamond Dan
pela folha cavando a terra para coletar todos os
diamantes e passar à folha seguinte (o original
tinha 10 folhas); cavar ou coletar debaixo de
uma pedra faz a pedra cair, e a rota tem de
evitar que as pedras bloqueiem os diamantes
restantes — não dá para ficar parado debaixo de
pedra. Não havia pasta `rock-crush` entre os 236
jogos já convertidos (sequências 01–59) nem
entre os outros da sequência 60 no momento da
reserva, conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 60 antes de codar — a pasta
`rock-crush` foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código, desenho
ou folha original foi copiado — as folhas são
geradas pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 60 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você cava a **terra** (verde) em grade **16×10**
atrás dos **8 diamantes** amarelos de cada
**folha**; coletar todos avança de folha, e
limpar a **folha 10** vence. As **pedras**
(vermelhas) caem quando você cava ou coleta
debaixo delas, rolam de cima de pedra, diamante
ou parede para o lado livre e **esmagam** quem
ficar parado debaixo — a rota importa para as
pedras não bloquearem os diamantes restantes.
Pontos como no descrito: cavar terra **1**,
diamante **25**, coletar todos **200 por vida
restante**. São **3 vidas** e **4 dificuldades**
(**D** no título; muda a velocidade das pedras).
Placar espelhado nas variáveis de placar do modo
de jogo.

Controles: **5/8** esquerda/direita, **6** desce,
**7** sobe, **M**/espaço cava na direção olhada
sem andar (bom para tirar terra ou diamante
debaixo de pedra e sair), **B** desiste da folha
perdendo uma vida, **P** pausa, **H** ajuda no
título, **X** volta ao título. No título,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). No
joystick, direções andam cavando, **fogo** cava
sem andar e **fogo+baixo** pausa (desistir é só
no teclado).

Adaptações declaradas desta conversão: grade
16×10 com folhas geradas por semente (10 folhas,
8 diamantes e pedras crescendo por folha),
pedras que caem e rolam, diamantes fixos (só as
pedras caem), fogo cavando sem andar, **B**
desistindo da folha, 3 vidas e 4 dificuldades
são próprios; o tema, cavar terra, coletar todos
os diamantes por folha, as pedras que caem ao
cavar debaixo delas e a pontuação são do
original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/rock-crush.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo
AY com o registrador 7 reescrito a cada
varredura, desenho incremental — só as células
que mudam), cada uma com a fita principal de
modo de jogo (**TLOAD**) e a alternativa BASIC
(**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real,
regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `rock-crush` — 10.835 bytes, BSS `$2B53` | `rock-crush-basic` — 10.588 bytes, BSS `$2D31` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `rock-crush-mono` — 10.873 bytes, BSS `$2B79` | `rock-crush-mono-basic` — 10.626 bytes, BSS `$2D57` |
| blocos | SG6 64×48 (`$80=$60`) | `rock-crush-sg6` — 10.122 bytes, BSS `$288A` | `rock-crush-sg6-basic` — 9.875 bytes, BSS `$2A68` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida a terra é verde,
as pedras vermelhas e os diamantes amarelos
sobre azul; na fiel tudo é preto sobre branco,
no espírito do ZX81. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos,
então os textos vão em letras de bloco e a folha
vai verde/vermelha/amarela sobre preto, com
moldura azul. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com os 8 diamantes, ajuda, **D**
girando as dificuldades 1–4, início pelo teclado
na folha 1, andar cavando com **5/6/7/8**, **M**
cavando sem andar, coletar diamante (+25), pedra
caindo, pedra rolando para o lado, pedra
esmagando e tirando vida com reinício da folha,
**B** desistindo, **P** pausa/retoma, coletar
todos avançando de folha com bônus, limpar a
folha 10 vencendo, volta ao título e, em
seguida, o modo joystick (fogo começa e cava,
direções andam, fogo+baixo pausa/retoma).
Resultado: **35/35 verificações nas três
versões**, sem violação de direção do AY. Os
previews (`preview*.png`, título e jogo das três
versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
