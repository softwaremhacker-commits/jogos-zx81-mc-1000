# Lap Record — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 107 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Marvel's Blade** — projeto moderno da
Arkane/Bethesda, sem edição ZX81 nas descrições públicas. O
substituto é **Lap Record**, edição ZX81 da Macronics (1981,
16K) confirmada em descrições públicas (lista de jogos ZX81
e arquivo Sinclair). Título e slug `lap-record` foram
conferidos com `grep -i` contra todas as pastas do
repositório do conjunto (422 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (só `bigflap-attack`
contém "lap"). A pasta foi reservada com `mkdir` na
sequência 107, sem colidir com as outras pastas da
sequência. Recriação original — pista, desenho e código
próprios, sem ROM, código ou arte copiados.

## O jogo

Corrida vista de cima: a **pista curva e rola**, com zebras
nas bordas e faixa central tracejada. Complete **3 voltas
cronometradas** (600 de distância cada), ultrapassando os
**rivais** que surgem à frente (+50 cada) sem sair da pista
nem bater neles — bater custa uma vida e zera a velocidade.
O **recorde de volta** fica guardado e aparece no painel.
Há **3 turbos** por corrida. Sem comando, o carro mantém a
velocidade de cruzeiro; acelerar demais sem frear nas curvas
é o caminho mais rápido para a grama. No título, **A** gira
a dificuldade (1–3, pista mais estreita e mais rivais) e
**2** gira as vidas (3 ou 5). Ao fechar as 3 voltas, **M**
ou fogo segue para a próxima corrida, mais estreita.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **O/P** viram; **A** acelera e **Z** freia;
  **M** (ou espaço/ENTER) começa e aciona o turbo; **0**
  volta ao título.
- **Joystick 1**: **esquerda/direita** viram, **cima**
  acelera e **baixo** freia (baixo é o **Q** da matriz); o
  **fogo** começa e aciona o turbo.
- No título, **H** mostra a ajuda, **A** gira a dificuldade
  e **2** gira as vidas.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `lap-record.wav/.cas` | `lap-record-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `lap-record-mono.wav/.cas` | `lap-record-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `lap-record-sg6.wav/.cas` | `lap-record-sg6-basic.wav/.cas` |

Na colorida, grama verde, pista azul, carro vermelho e
rivais e faixas amarelos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido visualmente no
`preview-mono.png` e no `preview-title-mono.png`); na SG6 a
pista vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2C65`/`$2E43`, RG6 `$2C92`/`$2E70`, SG6 `$2D86`/`$2F64`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro, sem pokes, em emulador Z80 genérico nas três
versões (dificuldade e vidas no título, ajuda, teclado O/P
vira, A acelera, Z freia, M turbo, primeira volta e
recorde, 3 voltas e corrida seguinte, 0 de volta; o mesmo
pelo joystick, com Y/1 virando, I acelerando, Q=baixo
freiando e fogo no turbo até fechar a volta) e gera os
previews PNG: **30/30 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
