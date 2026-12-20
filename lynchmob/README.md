# Lynchmob — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 104 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Exodus (Archetype)** — RPG de ficção
científica da Archetype Entertainment para PlayStation 5,
Windows e Xbox Series X|S, sem edição ZX81 nas descrições
públicas. O substituto é **Lynchmob**, edição ZX81 16K da
Bridge Software confirmada em descrições públicas (Sinclair
User: versão de Hangman para ZX81 e Spectrum, de 2 a 6
jogadores, o computador como árbitro, sequência de
enforcamento animada e grande cadafalso). Título e slug
`lynchmob` foram conferidos com `grep -i` contra todas as
pastas do repositório do conjunto (410 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. A pasta foi reservada
com `mkdir` na sequência 104, sem colidir com as outras
pastas da sequência. Recriação original — cenário, desenho
e código próprios, sem ROM, código ou arte copiados.

## O jogo

Forca com árbitro. No modo de **2 a 6 jogadores** (tecla **2**
no título gira 1–6), quem arma a rodada digita a **palavra
secreta escondida** (3 a 10 letras, **ENTER** confirma, **]**
apaga, sem mostrar a tela aos demais) e os outros adivinham
em turnos — quem armou não chuta. Letra certa vale **10
pontos por ocorrência**, completar a palavra vale **50 mais
5 por erro restante** e, se o boneco for enforcado, quem
armou ganha **50**. Cada jogador arma uma rodada; vence quem
somar mais. Cada erro levanta um pedaço do cadafalso e do
boneco, com balanço no enforcamento. Adaptação declarada:
**modo solo** (1 jogador) contra o computador, com palavra
sorteada, dica no rodapé e **3 vidas** — a edição original
não deixava um jogador desafiar o computador. Três níveis de
habilidade (tecla **A** no título gira 1–3): **8, 7 ou 6
erros** até enforcar. Letra repetida não conta.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo (a palavra secreta é sempre digitada no teclado):

- **Teclado**: **M** (ou espaço/ENTER) começa; durante a
  adivinhação, digite a **letra** do chute; **0** volta ao
  título.
- **Joystick 1**: o **fogo** começa e escolhe a letra;
  **esquerda/direita/cima/baixo** movem o cursor no alfabeto
  da tela (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  gira o número de jogadores (1–6). No fim da rodada, **M**
  ou fogo segue para a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `lynchmob.wav/.cas` | `lynchmob-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `lynchmob-mono.wav/.cas` | `lynchmob-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `lynchmob-sg6.wav/.cas` | `lynchmob-sg6-basic.wav/.cas` |

Na colorida, campo verde, cadafalso e palavra amarelos,
boneco e erros vermelhos e acertos verdes no alfabeto; na
fiel mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 o cadafalso e o alfabeto
vão em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3088`/`$3266`, RG6 `$30C0`/`$329E`, SG6 `$3144`/`$3322`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro, sem pokes, em emulador Z80 genérico nas três
versões (nível e jogadores 1–6 no título, ajuda, modo
árbitro de 2 jogadores com palavra secreta CASA digitada e
apagada com **]**, acerto/erro/letra repetida, completar com
bônus, segunda rodada BOLA enforcada com 7 erros, placar e
fim de jogo, solo contra o computador; o mesmo pelo
joystick, com cursor no alfabeto, Q=desce e fogo escolhendo
C/A/S até completar) e gera os previews PNG: **33/33
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
