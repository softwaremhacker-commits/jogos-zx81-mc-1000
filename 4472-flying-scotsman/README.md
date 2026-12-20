# 4472 Flying Scotsman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 104 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Chrono Odyssey** — MMORPG de
mundo aberto da Chrono Studio/Kakao Games anunciado
para PC, PlayStation 5 e Xbox Series X|S, sem data
(janela indicada de 2027), sem edição ZX81 nas
descrições públicas. O substituto é **4472 Flying
Scotsman**, com edição ZX81 16K confirmada nas
descrições públicas (listagens de jogos ZX81,
simulação de veículo/condução de trem): conduza a
locomotiva a vapor de Londres a Edimburgo parando
nas estações. Título e slug `4472-flying-scotsman`
conferidos com `grep -i` contra as pastas do
repositório e contra o catálogo: ausentes. Pasta
reservada nesta sequência, sem colisão com as demais
pastas da sequência 104. Recriação original, sem ROM,
código, arte ou texto copiados.

## O jogo

Conduza o expresso a vapor de **Londres a Edimburgo**
parando em **York** e **Newcastle** (tecla **2** no
título alterna 2 ou 3 paradas). Regule o **acelerador
0–4**, aplique e solte o **freio**, **apite** para
liberar o **sinal vermelho** de cada trecho (apito a
até 350 m do sinal, +100 pontos) e **pare com a frente
entre 0 e 60 m do fim da plataforma**: chegada vale
500 pontos mais precisão e carvão restante, e o carvão
é reabastecido na estação. Passar o sinal vermelho ou
passar mais de 150 m da estação custa 1 de **3 vidas**;
se passar um pouco, parado, o apito faz a **manobra de
ré** até a plataforma (−200 pontos). Acelerador alto
consome carvão — sem carvão, sem tração. Três níveis
de habilidade (tecla **A** no título gira 1–3; nível
maior, limite de velocidade menor e menos carvão
inicial). No painel, velocidade e carvão vão nas
barras sob os trilhos.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa, **apita**,
  parte da plataforma e faz a manobra; **A/Z** sobem e
  descem o acelerador; **O** aplica e **P** solta o freio.
- **Joystick 1**: o **fogo** começa, apita e parte;
  **cima/baixo** regulam o acelerador (baixo é o **Q**
  da matriz); **esquerda** aplica e **direita** solta
  o freio.
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 2/3 paradas. **T** volta ao título;
  no fim da viagem, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `4472-flying-scotsman.wav/.cas` | `4472-flying-scotsman-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `4472-flying-scotsman-mono.wav/.cas` | `4472-flying-scotsman-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `4472-flying-scotsman-sg6.wav/.cas` | `4472-flying-scotsman-sg6-basic.wav/.cas` |

Na colorida, céu azul, campo verde e trem vermelho e
amarelo; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto com a cena em blocos coloridos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$2E24`/`$3002`, RG6
`$2E46`/`$3024`, SG6 `$2F4F`/`$312D` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (nível e
paradas no título, ajuda, acelerador e freio pelo
teclado, viagem completa Londres–York–Newcastle–
Edimburgo apitando para o sinal e parando na
plataforma lendo velocidade/distância da memória —
sem pokes —, nova viagem, e o mesmo pelo joystick,
com Q=baixo reduzindo o acelerador) e gera os
previews PNG: **24/24 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
