# Tower Of Hanoi — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 115 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrição pública:
a Sinclair Library (zx-spectrum-archive.uk)
registra **"Tower of Hanoi" 1983, ZX81 16K**
(editora não registrada), **"Towers of
Hanoi" da Logical Computers, ZX81 16K** e
ainda uma edição ZX81 1K sem editora; a
revista **ZX Computing** de outubro/novembro
de 1983 traz **"Towers Of Hanoi"**, de
G Jackson, para o ZX81. Título e slug
`tower-of-hanoi` conferidos com `grep -i
hanoi` contra o `CATALOGO-ZX81.md` e contra
o `repo/`: ausentes dos dois. Recriação
original das regras clássicas a partir de
descrições públicas, sem ROM, código ou
arte copiados. Adaptações declaradas:
cursor de pino com o disco levantado
seguindo o cursor, opções de discos, pino
meta e desfazer, desfazer o último
movimento, contadores de movimentos, erros
e tempo e os pontos por torre fechada são
desta conversão. Textos do jogo em pt-BR.

## O jogo

Três pinos e uma torre de discos de
tamanhos distintos no pino 1. Mova um disco
por vez, só o do topo de cada pino, nunca
um disco maior sobre um menor, e remonte a
torre inteira no pino meta. O mínimo é
**2^n−1 movimentos** (3 discos = 7, 5 = 31,
7 = 127) e o placar mostra movimentos,
mínimo, tempo e erros (pino vazio ou maior
sobre menor). Fechar a torre vale **100 por
disco**, com bônus de **500** no mínimo
exato, 200 até o mínimo + n e 50 até o
dobro do mínimo; **M** segue para a torre
com um disco a mais (até 7, depois volta ao
título). No título escolhem-se as opções:
**A** discos **3 a 7** (começa em 5), **Z**
pino meta **3 ou 2** e **2** desfazer
**SIM/NAO**. A ajuda (**H**) resume as
regras.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** move o cursor entre
  os pinos, **1/2/3** vai direto ao pino e
  **M** (ou espaço) levanta/solta o disco.
  **U** desfaz o último movimento, **Z**
  cancela o disco levantado (sem disco na
  mão, desfaz), **R** reinicia a torre e
  **ENTER** pausa (na pausa, ENTER volta e
  **T** sai para o título). Começa com **M**,
  espaço ou ENTER. O **Q** não é usado no
  teclado: é o baixo do joystick 1.
- **Joystick 1**: esquerda/direita move o
  cursor, o **fogo** levanta/solta e o
  **baixo (Q)** cancela o disco levantado
  (sem disco na mão, desfaz). Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `tower-of-hanoi.wav/.cas` | `tower-of-hanoi-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `tower-of-hanoi-mono.wav/.cas` | `tower-of-hanoi-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `tower-of-hanoi-sg6.wav/.cas` | `tower-of-hanoi-sg6-basic.wav/.cas` |

Na colorida, fundo azul, pinos amarelos e
discos coloridos por tamanho; na fiel mono,
discos e pinos pretos sobre fundo branco,
como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto
e pinos, discos e placar vão em blocos
coloridos, com o placar em letras de bloco.
Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos) e o **EMU1000
não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou,
nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria
sem encadear a da ROM, matriz de teclado
via AY com reg7 reescrito a cada varredura
e desenho incremental — só o pino afetado,
o cursor e o disco levantado redesenham) e
confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$2C45`/`$2E23`, RG6
`$2C87`/`$2E65`, SG6 `$2C40`/`$2E1E`
(gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (opções A/Z/2 valendo no
jogo, ajuda, teclado O/P e 1/2/3, pino
vazio, maior sobre menor recusado, cancelar,
desfazer, a **solução ótima de 3 discos em
7 movimentos** com vitória e 800 pontos,
torre de 4 discos, pausa, reiniciar e o
mesmo pelo joystick 1, com Q cancelando e
fogo levantando/soltando, resolvendo também
em 7) e gera os previews PNG: **42/42
verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware
real, e a versão SG6 não teve teste em
hardware (o EMU1000 não a renderiza).
Também não foram conferidos os detalhes
finos do original além das descrições
públicas; cursor, opções, desfazer,
contadores e pontos aqui são adaptação
declarada. Na SG6 as letras de bloco são
menos legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
