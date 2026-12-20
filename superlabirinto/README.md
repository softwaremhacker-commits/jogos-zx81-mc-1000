# Superlabirinto — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 110 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `embassy-assault/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `superlabirinto`.

## Troca declarada

O título da fila era **Embassy Assault**, sem
edição ZX81 confirmada nas descrições públicas:
é jogo do **ZX Spectrum 16K** (Sinclair Research /
ICL, 1982, também vendido como Embassy Siege),
sem outra versão registrada. O substituto é
**Superlabirinto**, com edição ZX81 confirmada
em descrições públicas: **TMX Portugal, 1983,
ZX81 16K**, do mesmo gênero labirinto. Título e
slug `superlabirinto` conferidos com `grep -i`
contra as pastas do repositório (435 títulos) e
contra o `CATALOGO-ZX81.md`: ausentes dos dois;
`embassy-assault` também ausente dos dois.
Recriação original a partir da descrição pública
do gênero, sem ROM, código ou arte copiados;
vista de cima, labirinto gerado a cada nível,
ouro, alçapões, bússola, guardas, valores e
ritmo são adaptação declarada.

## O jogo

Labirinto gerado a cada nível, visto de cima.
Pegue as **5 barras de ouro** para abrir a
**saída** e saia antes do **tempo** acabar,
fugindo dos **guardas** que patrulham os
corredores. **Alçapões** teleportam para o
alçapão gêmeo. A **bússola** aponta o ouro mais
perto (ou a saída aberta); o pulso da bússola
custa um pouco de tempo. Ouro vale 100; sair
vale 500 mais metade do tempo restante e abre o
nível seguinte, com labirinto novo e mais
guardas. Encostar num guarda ou ficar sem tempo
custa uma das **3 vidas**. No título escolhem-se
as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (número e ritmo dos
guardas), **Z** bússola **sim/não** e **2**
velocidade de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **I/Q/O/P** anda pelo labirinto,
  **M** pulsa a bússola. Começa com **M**, espaço
  ou ENTER.
- **Joystick 1**: direções andam (o **Q** da
  matriz é o baixo do joystick 1) e o **fogo**
  pulsa a bússola. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `superlabirinto.wav/.cas` | `superlabirinto-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `superlabirinto-mono.wav/.cas` | `superlabirinto-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `superlabirinto-sg6.wav/.cas` | `superlabirinto-sg6-basic.wav/.cas` |

Na colorida, fundo azul, paredes verdes, jogador
e ouro amarelos e guardas e alçapões vermelhos;
na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$39A9`/`$3B87`, RG6
`$39CC`/`$3BAA`, SG6 `$3B30`/`$3D0E` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
andando e M pulsando a bússola, bot que lê o
labirinto da memória e navega por BFS pegando
ouro, usando o alçapão, pausa, fase limpa no
fácil subindo de nível, bot que encosta nos
guardas e perde as 3 vidas até o fim do jogo e
o mesmo pelo joystick 1, com Q=baixo descendo
no labirinto e fogo pulsando a bússola) e gera os
previews PNG: **28/28 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública do gênero (vista,
valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
