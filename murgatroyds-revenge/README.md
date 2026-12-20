# Murgatroyds Revenge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 76 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Animal Crossing: New Horizons**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo da
Nintendo de 2020 para o Switch (a série começou em 2001, também
sem ZX81). O substituto é **Murgatroyds Revenge**, da Collins
Computing (1982), confirmado para o **ZX81/TS1000 16K** e ainda
não convertido neste conjunto. A descrição pública sobrevivente
diz que os Murgatroyds atacam e o jogador se defende com
**minas, supercola, iscas e mais**; as regras detalhadas não
constam das descrições consultadas, então a mecânica abaixo
recria esse núcleo de forma original, sem ROM, código ou arte
copiados.

## O jogo

Os **Murgatroyds** descem em ondas rumo à **base** (fileira de
baixo, **5 de integridade**). Você move a **mira** pelo campo e
põe a ferramenta escolhida na casa dela, com estoque limitado
por onda:

- **Mina**: explode quem pisa e os vizinhos — **100** por
  inimigo (150 no veloz; o bruto de 2 HP perde 1 HP).
- **Supercola**: prende quem pisa por alguns segundos — **25**.
- **Isca**: atrai os Murgatroyds próximos e os atordoa ao ser
  alcançada — **40**.

Limpar a onda dá bônus, repõe o estoque e repara 1 da base.
As ondas seguintes trazem mais inimigos e mais rápidos, com
**velozes** a partir da onda 2 e **brutos** a partir da onda 3.
Quem bate na base tira 1 de integridade; a zero, fim de jogo.
O placar é limitado a 9999 e a mira é um cursor de defesa, sem
colisão com os inimigos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e põe a
  ferramenta; **A/L** ou **O/P** movem a mira para os lados,
  **K** para cima e **S** para baixo; **Z** troca a ferramenta.
- **Joystick 1**: o **fogo** começa e põe a ferramenta; as
  direções movem a mira (**baixo é o Q** da matriz) e
  **cima+fogo** troca a ferramenta.
- No título, **A** gira a onda inicial (1–5) e **H** mostra a
  ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `murgatroyds-revenge.wav/.cas` | `murgatroyds-revenge-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `murgatroyds-revenge-mono.wav/.cas` | `murgatroyds-revenge-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `murgatroyds-revenge-sg6.wav/.cas` | `murgatroyds-revenge-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas gaming)
e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000` (modo
de jogo, IRQ própria sem encadear a da ROM, matriz de teclado
via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (teclado e joystick, sem
pokes: o piloto observa os inimigos e põe mina, supercola e
isca no caminho deles, confere a troca de ferramenta por Z e
por cima+fogo e deixa um inimigo bater na base) e gera os
previews PNG. Precisa dos módulos Python `z80` e `pillow` (venv
em `~/workspace/zacman-smoke-venv`). O smoke não prova carga de
fita, cores exatas nem ritmo no aparelho — isso fica para o
teste no MAME4droid.

Preparado por Marcelo Coelho Silva.
