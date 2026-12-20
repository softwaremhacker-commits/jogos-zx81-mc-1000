# 3D TIC-TAC-TOE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 54 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Double Dragon → 3D Tic-Tac-Toe

A sequência 54 pedia *Double Dragon*, mas **nenhuma edição ZX81
dele se confirmou** nas descrições públicas consultadas:
*Double Dragon* (Technos, 1987) saiu para arcade, Amiga, Amstrad
CPC, Atari 2600/7800/ST, Commodore 64, DOS, NES, Master System,
Game Boy, MSX, Genesis, Lynx, GBA, Xbox 360 e Wii, e a edição
Sinclair é **ZX Spectrum 48K** (Melbourne House, 1989), sem ZX81
(listas de plataformas e Sinclair Library). Entra **3D
Tic-Tac-Toe**, clássico com edição ZX81 confirmada e ainda não
convertido (conferido nos slugs do repositório e nas pastas já
criadas da sequência 54 — `admiral-graf-spee`,
`bears-in-the-wood` e `zombies` — sem repetir os demais pedidos da sequência:
Renegade, Target Renegade e Final Fight): *3D Tic-Tac-Toe* (em
BASIC, na **Cassette 4 de Michael Orwin, 1982**, 8 jogos para
ZX81 16K), descrito publicamente como jogado num **tabuleiro
4 × 4 × 4**, "jogo para o cérebro", **muito difícil de vencer o
computador** (anúncios na *Sinclair User*, 1982; Centre for
Computing History).

## O jogo

O tabuleiro 4×4×4 aparece como **4 camadas 4×4** (duas em cima,
duas embaixo; a camada do cursor é indicada no placar). Você é o
**X**, o computador é o **O**; alternando marcas em casas vagas,
vence quem primeiro fizer **4 em linha** — reta ou diagonal,
dentro de uma camada ou atravessando camadas (são 76 linhas
vencedoras). Tabuleiro cheio sem linha é empate. A linha
vencedora fica destacada no fim da partida.

- **No título, `S` escolhe o nível do computador** (0 fácil —
  joga quase ao acaso; 1 normal — vence, bloqueia e constrói
  linhas; **2 difícil, o padrão** — ainda avalia as ameaças
  duplas, os *forks*, como no original "muito difícil de
  vencer") e **`A` alterna quem começa** (você ou o computador).
- **Pontos:** vitória 100 mais 2 por jogada que sobrou das 32,
  empate 30, derrota 10; o placar guarda vitórias, derrotas,
  empates e o recorde da sessão.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `S` nível; `A` quem começa; `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` esquerda/direita, `I` cima, `A` baixo
  (também `5`/`8`/`7`/`6`); **`Z`/`X` descem/sobem de camada**;
  `M`, espaço ou ENTER marca o X. O cursor anda pelas 64 casas
  e passa de uma camada à seguinte nas bordas.
- **Joystick 1:** direções movem o cursor (baixo na linha do
  `Q`), **fogo marca** o X.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `3d-tic-tac-toe.wav/.cas`, `3d-tic-tac-toe-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `3d-tic-tac-toe-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `3d-tic-tac-toe-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, a grade verde, o X amarelo e o O
vermelho. Na versão SG6 a tela é toda de blocos (o pino A/S é
global na porta $80, sem misturar texto com blocos): placar e
telas são desenhados em letras de bloco, a grade é verde, o X
amarelo e o O vermelho, com a cor por byte de 2×3 elementos.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `3d-tic-tac-toe.bin` | 10481 | $29F1 |
| `3d-tic-tac-toe-basic.bin` | 10234 | $2BCF |
| `3d-tic-tac-toe-mono.bin` | 10513 | $2A11 |
| `3d-tic-tac-toe-mono-basic.bin` | 10266 | $2BEF |
| `3d-tic-tac-toe-sg6.bin` | 10339 | $2963 |
| `3d-tic-tac-toe-sg6-basic.bin` | 10092 | $2B41 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas confirmam o núcleo — tabuleiro
  4 × 4 × 4 contra o computador, muito difícil de vencer. Os
  3 níveis, a escolha de quem começa, a pontuação, o cursor
  pelas camadas e a inteligência do computador (avaliação das
  76 linhas, com ameaças duplas no nível difícil) são valores
  próprios desta conversão, fiéis a esse núcleo.
- Desenhos (tabuleiro, X, O, fonte), sons e textos são próprios
  desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só a casa que muda é redesenhada).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título (nível difícil, jogador
começa), `S` girando os 3 níveis de volta ao fácil, `A`
alternando quem começa, ajuda, início pelo teclado, as quatro
direções e as camadas com `Z`/`X`, marca X com resposta O do
computador, casa ocupada recusada, um piloto que só lê o
tabuleiro e aperta teclas e **faz 4 em linha vencendo no fácil**
(10 jogadas, 144 pontos nas três versões), volta ao título, em
máquina fresca um jogo ruim no difícil **perde em 5 jogadas**
(fim de jogo), e em outra máquina fresca início pelo fogo do
joystick, as quatro direções do joystick (`Q` é o baixo) e
marca com o fogo e resposta do computador — **30/30
verificações em cada versão** (CG6, RG6 e SG6), com previews de
título e de jogo gerados do próprio teste e conferidos
visualmente. Requer os módulos `z80` e Pillow (por exemplo num
venv: `python3 -m venv /tmp/z80venv && /tmp/z80venv/bin/pip
install z80 pillow`, rodando o teste com esse Python e o nome
do binário, ex. `3d-tic-tac-toe`, `3d-tic-tac-toe-mono`,
`3d-tic-tac-toe-sg6`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
