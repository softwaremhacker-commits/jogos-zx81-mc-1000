# Gold — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 72 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Stardew Valley**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de fazenda
de 2016 (ConcernedApe), lançado para Windows e depois para
consoles e celular. O substituto é **Gold**, da Hilderbay
(1981), confirmado para o ZX81 e ainda não convertido neste
conjunto: aventura de caverna sem parser, só com comandos de
direção, PEGAR, LARGAR e ABRIR, em que o objetivo é pegar um
enorme tesouro de ouro e escapar; a caixa forte guarda
safiras e a chave está por perto, uma aranha devoradora ronda
a caverna e um espectro pode roubar o ouro e escondê-lo.
Recriação original gráfica a partir dessas regras públicas,
sem ROM, código ou arte copiados.

## O jogo

Explore a caverna em grade a partir da **entrada** (canto
superior esquerdo). Pegue a **chave** (+10), abra a **caixa
forte** ao lado dela para ficar com as **safiras** (+50),
pegue o **ouro** (+100) no canto inferior direito e volte à
entrada para escapar (+50). Sem o ouro, a entrada não deixa
sair. A **aranha devoradora** ronda e persegue devagar:
encostar nela custa **1 das 3 vidas**. Ao pegar o ouro, um
**espectro** surge e persegue você; se ele alcançar, rouba o
ouro e o esconde no canto inferior esquerdo — pegue de novo e
fuja. Níveis 1–3 deixam aranha e espectro mais rápidos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou
  **O/P** andam para os lados, **K** sobe, **S** desce e
  **M** pega ou abre na casa certa (chave, caixa forte, ouro).
- **Joystick 1**: o **fogo** começa; direções andam (**baixo
  é o Q** da matriz) e o fogo pega ou abre.
- No título, **A** gira o nível inicial (1–3) e **H** mostra a
  ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gold.wav/.cas` | `gold-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `gold-mono.wav/.cas` | `gold-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gold-sg6.wav/.cas` | `gold-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas gaming)
e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes: pega a chave, abre a caixa, pega o ouro e escapa)
e gera os previews PNG. O smoke não prova carga de fita,
cores exatas nem ritmo no aparelho — isso fica para o teste
no MAME4droid.

Preparado por Marcelo Coelho Silva.
