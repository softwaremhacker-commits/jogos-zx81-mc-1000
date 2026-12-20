# Very Nasty Mountain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 81 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Unicorn Overlord**, RPG tático de
2024 para Nintendo Switch, PlayStation 4, PlayStation 5 e
Xbox Series X/S — não há edição ZX81 dele. O substituto é
**Very Nasty Mountain** (Giltrole Ltd, 1982), aventura
confirmada para o **ZX81 com 16K** (também houve edição
Spectrum 16K) e ainda não convertida neste conjunto (slug
`very-nasty-mountain` ausente dos 320 títulos do
repositório e das demais pastas da sequência 81). A
descrição pública da época é o anúncio: "resolva as pistas
se quiser escapar". Recriação original dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Escale a parede terraço a terraço pelas **cordas**, ache
as **3 pistas** escondidas nos terraços e fuja das
**pedras** que caem — elas piscam um aviso no topo antes
de despencar. Adaptações declaradas: o **cume só abre com
as 3 pistas** (50 pontos cada uma, 10 por terraço novo,
100 mais o tempo restante pelo cume), tempo por vida
(75/60/45 s conforme a habilidade), **vento** empurrando
o escalador a partir do nível 3, cordas e pistas mudando
de lugar a cada nível, pedras mais frequentes e rápidas
nos níveis seguintes, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores), cada um com seu
nível e suas pistas. Pedra na cabeça ou tempo esgotado
custa uma vida; as pistas já achadas ficam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe pela corda, **Z**
  desce pela corda e **M** também sobe.
- **Joystick 1**: o **fogo** começa e sobe;
  **esquerda/direita/sobe/desce** andam e escalam (baixo é
  o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `very-nasty-mountain.wav/.cas` | `very-nasty-mountain-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `very-nasty-mountain-mono.wav/.cas` | `very-nasty-mountain-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `very-nasty-mountain-sg6.wav/.cas` | `very-nasty-mountain-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, pedras e tempo pelo relógio de ticks para o
ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$327A`/`$3458`,
RG6 `$329D`/`$347B`, SG6 `$334E`/`$352C` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, move nos dois eixos, sobe pelas cordas
achando as 3 pistas até o cume pelo teclado desviando das
pedras, fim das 3 vidas sem pokes, e sobe e move pelo
joystick, com Q=baixo) e gera os previews PNG: **21/21
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
