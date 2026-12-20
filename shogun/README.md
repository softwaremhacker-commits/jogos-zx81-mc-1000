# Shogun — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 100 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Onimusha: Way of the Sword**,
ação de samurai da Capcom para PS5, Xbox Series X|S,
PC e Nintendo Switch 2 (2026 nas descrições públicas)
— não há edição ZX81 dele. O substituto é **Shogun**,
jogo de tabuleiro para ZX81 16K da YRS (2011, listagem
pública da Sinclair Library), inspirado no jogo de
tabuleiro homônimo: cada lado tem o shogun e 7 peões
numerados num tabuleiro 8×8; o peão anda exatamente o
número dele, ortogonal, com no máximo uma virada, sem
pular peças nem voltar atrás; pousar em peça inimiga
captura, e o terreno oculto da casa define o novo
número do peão (1 a 4); o shogun anda 1 ou 2. Vence
capturar o shogun ou reduzir o rival a shogun + 1
peão. Slug `shogun` ausente dos títulos do repositório
e do catálogo (`grep -i`) e reservado nesta sequência,
sem colisão com as pastas já presentes. Recriação
original a partir de descrições públicas, sem ROM,
código ou arte copiados.

## O jogo

Você comanda as peças de baixo contra a CPU (ou um
segundo jogador no mesmo aparelho). Selecione uma peça
e dê os passos um a um: o peão precisa andar
**exatamente o número dele** (o painel conta os passos
restantes), só na ortogonal, com **uma virada** no
máximo, sem pular peças nem revisitar casa. Pousar em
peça inimiga no passo final **captura**; ao pousar, o
**terreno oculto** da casa sorteia o novo número do
peão (1 a 4) — memorizar onde ficam os números grandes
é metade do jogo. O **shogun anda 1 ou 2** (fogo para
parar no primeiro passo). Vence quem capturar o
shogun rival ou deixá-lo com um único peão. Adaptações
declaradas: números iniciais fixos 1-2-3-S-3-2-1-2,
terreno oculto sorteado por partida, lance que fica
sem saída no meio do caminho desfaz e volta à casa
inicial, lado sem lance legal perde, limite de 60
lances com desempate por peças e pontos, nível da CPU
na tecla **A** do título (1 fraco, 2 médio, 3 forte) e
**dois jogadores** na tecla **2**.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **A/Z/O/P** movem o cursor e dão os
  passos, **M** (ou espaço/ENTER) seleciona a peça,
  cancela a seleção e para o shogun.
- **Joystick 1**: direções movem o cursor e dão os
  passos — **baixo** (o **Q** da matriz) desce o
  cursor — e o **fogo** seleciona, cancela e para o
  shogun.
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `shogun.wav/.cas` | `shogun-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `shogun-mono.wav/.cas` | `shogun-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `shogun-sg6.wav/.cas` | `shogun-sg6-basic.wav/.cas` |

Na colorida, tabuleiro verde/azul com suas peças
vermelhas e as da CPU amarelas; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 — suas peças
pretas com número branco e as do rival brancas de
contorno preto (conferido no `preview-mono.png`); na
SG6 o fundo é preto e a cena vai em blocos coloridos,
com o número de cada peão em pontos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$39DF`/`$3BBD`, RG6
`$3C15`/`$3DF3`, SG6 `$3BDC`/`$3DBA` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, seleção de casa vazia
recusada, bot sem pokes jogando a partida inteira até
o fim — pelo teclado e pelo joystick, com Q=baixo
descendo o cursor) e gera os previews PNG: **24/24
verificações na CG6 e na SG6 e 25/25 na RG6** (a extra
confere o preto sobre branco), com partida completa
do bot nos dois controles nas três versões. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
