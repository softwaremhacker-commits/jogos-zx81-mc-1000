# GLOOPS — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 53 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Barbarian → Gloops

A sequência 53 pedia *Barbarian*, mas **nenhuma edição ZX81 dele
se confirmou** nas descrições públicas consultadas:
*Barbarian: The Ultimate Warrior* (Palace Software, 1987) saiu
para ZX Spectrum 48K, Commodore 64, Amstrad CPC, BBC Micro,
Electron, Amiga, Atari ST, Apple II e MS-DOS, sem ZX81
(Wikipedia e demais listas de plataformas; o outro *Barbarian*,
da Melbourne House, também é de Spectrum). Entra **Gloops**,
clássico com edição ZX81 confirmada e ainda não convertido
(conferido nos slugs do repositório — há `gobbleman`, `pac-man`,
`puckman` e `super-glooper`, mas não `gloops` — e nas pastas já
criadas da sequência 53: `booster`, `roman-empire` e
`treasure-quest`, sem repetir os demais pedidos da sequência:
International Karate, The Way of the Exploding Fist e IK+):
*Gloops* (Quicksilva, 1983, ZX81 16K, na fita dupla *Galaxians
& Gloops*), versão do jogo de labirinto de arcade descrita
publicamente com o "Gobbler" comendo pílulas de comida de cerca
de 10 pontos, fantasmas que comem o jogador se o alcançam,
pílulas de poder que invertem a caçada por um tempo e valem 100
pontos por fantasma alcançado, **10 labirintos a escolher** e
**velocidade selecionável em 10 passos (0 a 9)** (resenhas da ZX
Computing e da Sinclair User; Sinclair Library).

## O jogo

Coma todas as pílulas do labirinto fugindo dos **4 fantasmas**.
Limpar o labirinto passa ao seguinte (nível sobe, fantasmas um
pouco mais rápidos); ser alcançado custa uma das **3 vidas**.

- **Pílula de comida:** 10 pontos.
- **Pílula de poder** (4 por labirinto, perto dos cantos): 50
  pontos e, por alguns segundos, os fantasmas fogem e podem ser
  comidos por **100 pontos** cada; o fantasma comido volta à
  casa no centro e reentra depois de uma pausa.
- **No título, `A` escolhe o labirinto (0 a 9)** e **`S` a
  velocidade dos fantasmas (0 rápido a 9 lento; padrão 4)**,
  como no original. Os labirintos são gerados por semente a
  partir do número escolhido, com toda pílula alcançável.
- Os fantasmas perseguem pelo caminho mais curto, com um desvio
  ocasional para não serem perfeitos, e saem da casa um a um.
- O jogador anda sem parar na direção escolhida; a direção nova
  entra na primeira abertura, como no arcade.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` labirinto; `S` velocidade; `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` esquerda/direita, `I` cima, `A` baixo
  (também `5`/`8`/`7`/`6`).
- **Joystick 1:** direções do joystick (baixo na linha do `Q`).
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `gloops.wav/.cas`, `gloops-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `gloops-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `gloops-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, as paredes verdes, o jogador e as
pílulas amarelos, os fantasmas e as pílulas de poder vermelhos
(fantasma assustado fica verde). Na versão SG6 a tela é toda de
blocos (o pino A/S é global na porta $80, sem misturar texto com
blocos): placar e telas são desenhados em letras de bloco, e
parede, pílula e jogador dividem o amarelo porque a cor do SG6
é por byte de 2×3 elementos. **O EMU1000 não renderiza SG6**;
essa versão foi conferida no harness próprio do smoke test,
pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `gloops.bin` | 12671 | $327F |
| `gloops-basic.bin` | 12424 | $345D |
| `gloops-mono.bin` | 12753 | $32D1 |
| `gloops-mono-basic.bin` | 12506 | $34AF |
| `gloops-sg6.bin` | 12668 | $327C |
| `gloops-sg6-basic.bin` | 12421 | $345A |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas confirmam o núcleo — labirinto de
  arcade, pílulas de cerca de 10 pontos, fantasmas, pílula de
  poder com fantasma a 100, 10 labirintos e velocidade de 0 a 9.
  Os 50 pontos da pílula de poder, as 3 vidas, os 4 fantasmas
  com saída escalonada, a perseguição pelo caminho mais curto
  com desvio ocasional, o desenho dos labirintos (gerados por
  semente do número escolhido) e o avanço de nível são valores
  próprios desta conversão, fiéis a esse núcleo.
- Desenhos (labirinto, jogador, fantasmas, fonte), sons e
  textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só a célula que muda é redesenhada).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando os 10
labirintos de volta ao 0, `S` levando a velocidade de 4 a 9
(fantasmas lentos, para o piloto), ajuda, início pelo teclado
(nível 1, 3 vidas, 130 pílulas), as quatro direções pelo
teclado, um piloto BFS que só lê variáveis e células e aperta
teclas — come uma pílula de poder, caça um fantasma no poder e
limpa o labirinto inteiro subindo ao nível 2 no labirinto 1
(CG6: 2900 pontos; RG6: 2600; SG6: 3000; sem mortes nas três)
—, em máquina fresca ficar parado (os fantasmas alcançam o
jogador e as 3 vidas acabam, fim de jogo), volta ao título e,
em outra máquina fresca, início pelo fogo do joystick, as
quatro direções do joystick (`Q` é o baixo) e pílulas comidas
pelo joystick — **29/29 verificações em cada versão** (CG6, RG6
e SG6), com previews de título e de jogo gerados do próprio
teste e conferidos visualmente. Requer os módulos `z80` e
Pillow (por exemplo num venv: `python3 -m venv /tmp/z80venv &&
/tmp/z80venv/bin/pip install z80 pillow`, rodando o teste com
esse Python e o nome do binário, ex. `gloops`, `gloops-mono`,
`gloops-sg6`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
