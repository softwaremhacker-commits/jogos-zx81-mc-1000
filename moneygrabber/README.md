# Moneygrabber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 102 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Mouse: P.I. For Hire**, FPS noir
da Fumi Games/PlaySide lançado em abril de 2026 para
PC, PS5 e Switch 2 (descrições públicas: Unity,
detetive Jack Pepper investigando Mouseburg em
animação preto e branco dos anos 1930) — não há edição
ZX81 dele. O substituto é **Moneygrabber**, arcade com
edição ZX81 confirmada em listagem pública (Sinclair
Library: Moneygrabber, 1984, ZX81 16K, arcade, editor
não registrado). Título e slug `moneygrabber`
conferidos com `grep -i` contra as 402 pastas do
repositório e contra o `CATALOGO-ZX81.md`: ausentes
dos dois. Pasta reservada com `mkdir` nesta sequência,
sem colidir com mazezam, tank-attack e zx-galaxia.
Recriação original a partir da descrição pública, sem
ROM, código ou arte copiados.

## O jogo

Moedas, sacos de dinheiro e gemas caem das janelas do
banco — apanhe com o saco a **cota da fase** (20 +
4×fase + 2×habilidade) para encher o cofre e avançar,
com bônus de fase. Valores: **moeda 10, saco 25, gema
50** (a gema deriva de lado ao cair); apanhar **no ar,
pulando, vale o dobro**. Bombas caem junto: apanhar
uma, ou deixar explodir perto no chão, custa uma das
**3 vidas** (extra a cada 1.500 pontos); **abaixar**
com o saco-escudo protege da explosão, com carga
limitada que recarrega. Dinheiro que bate no chão se
perde. Fases seguintes têm cota maior, quedas mais
rápidas e soltas mais seguidas.

Como a listagem pública só confirma título, ano e
plataforma, as regras acima são **adaptação declarada**
desta conversão, assim como habilidade 0–6 (tecla
**A** no título) e saco normal/grande (tecla **2**).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **O/P** movem o apanhador, **M** (ou
  espaço/ENTER para começar) pula, **Z** abaixa.
- **Joystick 1**: **Y/1** (esquerda/direita) movem, o
  **fogo** pula e **baixo** (o **Q** da matriz) abaixa.
- No título, **H** mostra a ajuda, **A** gira a
  habilidade e **2** alterna o tamanho do saco. **T**
  volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `moneygrabber.wav/.cas` | `moneygrabber-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `moneygrabber-mono.wav/.cas` | `moneygrabber-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `moneygrabber-sg6.wav/.cas` | `moneygrabber-sg6-basic.wav/.cas` |

Na colorida, céu azul, banco vermelho, moedas e saco
amarelos e chão verde; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a cena
vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o
painel vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$31D3`/`$33B1`, RG6
`$31F8`/`$33D6`, SG6 `$3300`/`$34DE` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (habilidade e
saco no título, ajuda, mover/abaixar/pular, bot sem
pokes apanhando a cota inteira da fase 1 fugindo e
abaixando das bombas pelo teclado e pelo joystick, com
Q=baixo abaixando, e fim de jogo parado nos dois
controles) e gera os previews PNG: **24/24
verificações na CG6 e na SG6 e 25/25 na RG6** (a extra
confere o preto sobre branco). Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
