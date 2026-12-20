# Tables Countdown — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 117 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Countdown** (o jogo de letras
e números do programa de TV), mas não se
confirmou edição ZX81 dele: a adaptação do
programa de TV é do **ZX Spectrum, Commodore
64 e BBC Micro** (Macsen/Central Solutions,
1985/86, conforme GameFAQs, wiki do Apterous
e Spectrum Computing) e no ZX81 "Countdown"
é a **série educativa da AVC Software**
(French Countdown, Tables Countdown, Similes
Countdown), sem relação com o programa de TV.
`grep -i countdown` contra o
`CATALOGO-ZX81.md` e contra o `repo/` também
não encontrou nada.

Entrou, no lugar, **Tables Countdown**, dessa
série: edição ZX81 confirmada pela resenha na
**Sinclair User de setembro de 1982** (AVC
Software, £3 por programa: "testa as quatro
regras, sem ajuda, em quatro níveis de
dificuldade", com recompensa gráfica e
impressão do placar) e pela lista de fitas
ZX81 do **zx81stuff.org.uk**, que registra
"Tables Countdown" na coleção. Slug
`tables-countdown` conferido contra o
`CATALOGO-ZX81.md` e o `repo/`: ausente dos
dois. A pasta reservada `countdown/` foi
renomeada para `tables-countdown/`.

Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Adaptações declaradas: contagem regressiva
por pergunta (o "countdown" do título),
opção de operações e de 10/20 perguntas,
pontos com bônus de tempo e de sequência,
seletor de dígitos para o joystick, estrela
de recompensa por acerto, nota final e
respostas nunca negativas com divisão sempre
exata são desta conversão. Textos do jogo em
pt-BR sem acentos.

## O jogo

Responda à conta antes de o tempo acabar —
**sem ajuda**, como no original. As quatro
operações (+, −, ×, ÷) aparecem sorteadas e
a dificuldade cresce com o nível: no nível 1,
somas e subtrações até 10, tabuadas até 5×5 e
divisões pequenas, com 30 segundos por
pergunta; no nível 4, somas até 199+99,
multiplicações de 11–19 por 6–9 e divisões de
dois algarismos, com 15 segundos. Acerto vale
10×nível pontos, mais o tempo que sobrou e
bônus pela sequência de acertos, e rende uma
**estrela de recompensa** na tela; erro ou
tempo esgotado mostra a resposta certa e zera
a sequência. No título escolhem-se as opções:
**A** nível **1 a 4** (começa em 1), **Z**
operações **TODAS/+ E −/X E /** e **2**
perguntas **10/20**. A ajuda (**H**) resume as
regras. No fim, acertos, pontos, recorde,
melhor sequência e nota (EXCELENTE com 80% ou
mais).

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **0 a 9** digita a resposta,
  **ENTER** (ou **M**) confirma, **]** apaga um
  dígito, **O/P** move o seletor de dígitos,
  **espaço** pausa (na pausa, ENTER volta e
  **T** sai para o título) e **R** reinicia a
  partida. Começa com **M**, espaço ou ENTER.
  O **Q** não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: esquerda/direita move o
  seletor sobre os dígitos 0–9, o **fogo**
  digita o dígito escolhido, **cima** confirma
  e o **baixo (Q)** apaga um dígito. Começa
  com fogo ou uma direção; no fim, fogo joga
  de novo e baixo volta ao título.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `tables-countdown.wav/.cas` | `tables-countdown-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `tables-countdown-mono.wav/.cas` | `tables-countdown-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `tables-countdown-sg6.wav/.cas` | `tables-countdown-sg6-basic.wav/.cas` |

Na colorida, fundo verde, conta vermelha,
texto amarelo e barra de tempo amarela com
moldura azul; na fiel mono, conta, texto e
barra pretos sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o
fundo é preto e conta, placar, barra e
estrelas vão em blocos coloridos, com letras,
dígitos e símbolos (+, −, ×, ÷, =, ?) em
blocos legíveis. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos)
e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura, contagem
regressiva por ticks e desenho incremental —
só HUD que muda, barra de tempo por segundo,
resposta e cursor do seletor redesenham) e
confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$2D96`/`$2F74`, RG6 `$2DB0`/`$2F8E`,
SG6 `$2E77`/`$3055` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes, só leitura de variáveis
(opções A/Z/2 valendo no jogo, ajuda, filtro
de operações X/ conferido, cada pergunta
conferida a partir dos números sorteados e da
operação — subtração nunca negativa e divisão
sempre exata —, contagem regressiva andando,
ENTER vazio recusado, digitar/apagar com ]/
acertar pontuando e ganhando estrela, errar
zerando a sequência, pausa e volta, **partida
completa** de 10 perguntas com 9 acertos e 1
erro, nota, recorde, novo jogo, reiniciar e o
mesmo pelo joystick 1 no nível 3, com seletor
de dígitos, fogo digitando, Q apagando, cima
confirmando e estouro de tempo contando erro,
jogando também até o fim) e gera os previews
PNG: **47/47 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste no MAME4droid ou em hardware real, e
a versão SG6 não teve teste em hardware (o
EMU1000 não a renderiza). Também não foram
conferidos os detalhes finos do original além
da descrição pública da resenha; contagem
regressiva, opções, pontos, estrelas e nota
aqui são adaptação declarada. Na SG6 as
letras de bloco são menos legíveis que nas
outras versões.

Preparado por Marcelo Coelho Silva.
