# Crocky — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 98 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Saros** (2026, PS5, da Housemarque) —
não há edição ZX81 dele nas descrições públicas; as buscas
só encontram o título atual de PS5. O substituto é
**Crocky**, jogo ZX81 confirmado (Loriciels, 1984; consta
da lista pública de jogos do ZX81 e é o clone de Pac-Man
da casa francesa, também lançado para outras máquinas da
época). Título e slug `crocky` foram conferidos com
`grep -i` contra todas as pastas do repositório do conjunto
e contra os nomes do `CATALOGO-ZX81.md`: ausentes dos dois.
A pasta foi reservada com `mkdir` na sequência 98, sem
colidir com as outras pastas da sequência. Recriação
original — labirinto, desenho e código próprios, sem ROM,
código ou arte copiados; as regras abaixo são a adaptação
declarada desta conversão.

## O jogo

Coma as **78 bolinhas** do labirinto fugindo dos **quatro
fantasmas**, que perseguem com alvos diferentes (um mira
à frente do seu caminho, outro espelha sua posição e dois
alternam perseguição e dispersão para os cantos). As
**bolinhas de força** dos cantos viram o jogo por alguns
segundos: fantasma assustado vale **200** e volta para o
centro. Há **túnel lateral** na fileira do meio e uma
**fruta de 300** que aparece quando metade das bolinhas
some. São **3 vidas**; completando o labirinto, a fase
seguinte repõe as bolinhas com fantasmas mais rápidos.
Adaptações declaradas: recorde, três níveis de habilidade
(tecla **A** no título gira 1–3; muda a velocidade dos
fantasmas e a duração da força) e **dois jogadores**
alternando a partida inteira (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  move para esquerda/direita, **A** para cima e **Z**
  para baixo. A direção fica enfileirada até o próximo
  cruzamento, como no fliperama.
- **Joystick 1**: o **fogo** começa; **esquerda/direita/
  cima/baixo** movem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `crocky.wav/.cas` | `crocky-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `crocky-mono.wav/.cas` | `crocky-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `crocky-sg6.wav/.cas` | `crocky-sg6-basic.wav/.cas` |

Na colorida, fundo azul, paredes verdes, bolinhas
amarelas e Crocky vermelho; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido
visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 o labirinto vai em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$31E9`/`$33C7`, RG6 `$3212`/`$33F0`, SG6
`$331E`/`$34FC` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro, sem
pokes, em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, movimento nas quatro direções
pelo teclado, piloto BFS comendo bolinhas até completar o
nível — força, fruta e túnel no caminho — e fim de jogo
nos fantasmas; movimento e piloto pelo joystick, com
Q=baixo) e gera os previews PNG:
**20/20 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
