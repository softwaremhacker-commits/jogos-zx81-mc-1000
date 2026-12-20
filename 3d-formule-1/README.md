# 3D Formule 1 — CCE MC-1000

**Troca declarada.** O jogo pedido era *Out Run*,
mas não se confirmou edição ZX81 dele nas
descrições públicas: a edição Sinclair é ZX
Spectrum 48K/128K (U.S. Gold, 1987), ao lado de
arcade, Master System, Commodore 64, Amstrad CPC,
Atari ST, Amiga e outros, sem ZX81. No lugar
entrou **3D Formule 1**, clássico com edição ZX81
confirmada (ERE Informatique, 1984), corrida em
primeira pessoa nas 24 Horas de Le Mans. Não
havia pasta `3d-formule-1` entre os 224 jogos já
convertidos (sequências 01–56) nem entre os
outros da sequência 57 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 57 antes de codar — a pasta
`3d-formule-1` foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — a pista, os carros
e os sons são desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 57 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Corrida em **primeira pessoa** nas **24 Horas de
Le Mans**: ir o mais longe possível mantendo o
carro na pista — a curva empurra para fora, sair
da pista desacelera e sair rápido demais bate — e
mantendo a **velocidade média**: há um mínimo
conferido periodicamente, começando em
**216 km/h** e subindo **36 km/h a cada controle
aprovado**; abaixo do mínimo, o computador
**para o carro** e o turno acaba. Cada jogador
tem **3 chances** (batidas em tráfego ou fora da
pista custam uma) e jogam **1 a 4 jogadores em
hot seat**, um turno de cada vez, valendo a maior
pontuação (distância mais ultrapassagens). Antes
da corrida, a demonstração para examinar a pista
vira a cena animada do título.

Controles: **5/8** direção, **7** acelera, **6**
(ou **B**) freia, **M**/espaço também acelera,
**P** pausa, **A** abandona, **X** volta ao
título. No título, **D** escolhe o número de
jogadores (1–4), **H** abre a ajuda, **M**/espaço/
ENTER começam pelo teclado e o **fogo** do
joystick começa no modo joystick — quem começa
escolhe o controle, sem misturar no meio (o **Q**
é o baixo do joystick 1). No joystick, cima e
fogo aceleram, baixo freia, esquerda/direita
viram e **fogo+baixo** pausa. Placar espelhado
nas variáveis de placar do modo de jogo.

Adaptações declaradas desta conversão: o
controle de média vem a cada 1.200 m (escala dos
10 minutos de jogo do original), a demonstração
de 30 segundos virou a cena animada do título,
há tráfego para ultrapassar e os valores de
aceleração, curva e pontos são próprios desta
conversão; 216 + 36 km/h, 3 chances e 1–4
jogadores são do original descrito.

## Versões e fitas

Três versões do mesmo fonte (`src/formule1.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV
e CAS gerados com `-Cz--fast` (para emulador;
em hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `formule1` — 10.727 bytes, BSS `$2AE7` | `formule1-basic` — 10.480 bytes, BSS `$2CC5` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `formule1-mono` — 10.763 bytes, BSS `$2B0B` | `formule1-mono-basic` — 10.516 bytes, BSS `$2CE9` |
| blocos | SG6 64×48 (`$80=$60`) | `formule1-sg6` — 11.300 bytes, BSS `$2D24` | `formule1-sg6-basic` — 11.053 bytes, BSS `$2F02` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida a pista é azul
sobre grama verde, com zebras amarelas e
vermelhas e o carro vermelho; na fiel tudo é
preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco e a pista vai preta. O EMU1000
não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD`
(ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título/demonstração com 1 jogador, 3 chances e
mínimo 216, ajuda, **D** girando os jogadores
1–4, início pelo teclado, **7** acelerando acima
de 220, direção **5/8**, freio com **6** e **B**,
fora da pista desacelerando, ultrapassagem
pontuando, colisão com tráfego e batida fora da
pista custando chance, controle de média acima
de 216 aprovando e o mínimo subindo 36 (para
252), média baixa parando o carro, **M** jogando
de novo, pausa com **P** congelando e retomando,
**A** encerrando, **X** para o título, hot seat
de 2 jogadores com o turno passando ao parar e,
em seguida, o modo joystick (fogo começa e
acelera, cima acelera, baixo freia, esquerda/
direita viram, pausa com fogo+baixo). Resultado:
**37/37 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
