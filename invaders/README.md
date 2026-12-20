# Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 110 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `spectres/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `invaders`.

## Troca declarada

O título da fila era **Spectres** (Bug-Byte,
1982), mas as descrições públicas confirmam
edição apenas para o **ZX Spectrum 16K**
(Bug-Byte Software, 1982), sem edição ZX81.
O substituto é **Invaders**, com edição ZX81
confirmada em descrições públicas: **Bug-Byte,
cassete ZX81, 1982**, clone do arcade de
formação alienígena que desce atirando, com
canhão embaixo e escudos. Título e slug
`invaders` conferidos com `grep -i` contra as
pastas do repositório (434 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (só há
as variantes QS/Galaxy/Space/Super Invaders).
Recriação original a partir da descrição
pública do gênero, sem ROM, código ou arte
copiados; tamanho da formação, valores e
ritmo são adaptação declarada.

## O jogo

Uma formação de alienígenas desce em zigzag,
acelerando conforme encolhe e soltando
**bombas** miradas no canhão. Você se move
embaixo e atira (**um tiro por vez**),
protegido por **4 escudos** que se desgastam
pedaço a pedaço com tiros e bombas. De vez
em quando a **nave-mãe** cruza o topo e vale
bônus de 100 a 300. Pontos por fileira:
30/20/20/10/10, tiro que anula uma bomba vale
5 e há **vida extra a cada 1500**. Limpar a
formação vale bônus e abre a onda seguinte,
mais baixa e mais rápida; se os alienígenas
**pousarem** ou as vidas acabarem, fim de
jogo. No título escolhem-se as opções: **A**
dificuldade **FACIL/NORMAL/DIFICIL** (formação
3×6, 4×7 ou 5×8, ritmo e bombas), **Z** **3 ou
5 vidas** e **2** velocidade do canhão de
**1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** movem o canhão e **M**
  atira. Começa com **M**, espaço ou ENTER.
- **Joystick 1**: esquerda/direita movem e o
  **fogo** atira (o **Q** da matriz é o baixo do
  joystick 1, sem uso neste jogo horizontal).
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `invaders.wav/.cas` | `invaders-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `invaders-mono.wav/.cas` | `invaders-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `invaders-sg6.wav/.cas` | `invaders-sg6-basic.wav/.cas` |

Na colorida, fundo azul, alienígenas vermelhos
e verdes, escudos verdes e canhão amarelo; na
fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3586`/`$3764`, RG6
`$35B1`/`$378F`, SG6 `$386C`/`$3A4A` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P movendo, tiro desgastando o escudo, bot
mirando e abatendo alienígena, nave-mãe
cruzando o topo, pausa, onda limpa no fácil
com 5 vidas subindo de nível, parado sob as
bombas perdendo as 3 vidas até o fim do jogo e
o mesmo pelo joystick 1, com Q=baixo sem mover
o canhão e fogo abatendo) e gera os
previews PNG: **29/29 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública do gênero (tamanho da
formação, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
