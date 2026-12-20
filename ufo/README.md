# UFO — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 78 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Street Fighter 6**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2023 da
Capcom para PlayStation 4/5, Xbox Series, PC e arcade. O
substituto é **UFO**, da Protek Computing (1983), confirmado
para o **ZX81** 16K e ainda não convertido neste conjunto
(slug `ufo` ausente do repositório e das demais pastas da
sequência 78). A descrição pública da época da versão ZX81
diz: explodir os alienígenas enquanto eles se concentram nas
plataformas de pouso, ação rápida em código de máquina,
recorde, níveis de habilidade, opção para dois jogadores e
dificuldade crescente. Recriação original dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Discos voadores descem sobre **seis plataformas de pouso**
(pads) e você move o **canhão** da base para explodi-los
antes que pousem. Adaptações declaradas: disco (10 pontos),
batedor rápido em zigue-zague (25) e nave-mãe de 2 tiros que
também atira (40); alienígena pousado fica no pad e, com
**quatro pousados**, a base é invadida e perde-se uma vida;
ondas com cota de abates, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita e **M** segurado dispara.
- **Joystick 1**: o **fogo** começa e dispara;
  **esquerda/direita** movem o canhão (baixo é o **Q** da
  matriz, sem uso neste jogo).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `ufo.wav/.cas` | `ufo-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `ufo-mono.wav/.cas` | `ufo-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `ufo-sg6.wav/.cas` | `ufo-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores no
título, ajuda, acerta disco e move o canhão pelo teclado até
o fim das 3 vidas, e acerta e move pelo joystick, sem pokes)
e gera os previews PNG. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
