# Deathrider — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 112 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**Deathrider, Matt Barber, 1995, ZX81 16K** (lista
NVG/World of Spectrum, `zx81/snaps/death.zip`, e o
catálogo Sinclair registram Deathrider 1995, Matt
Barber, ZX81 16K; o mesmo autor lançou uma versão
ZX Spectrum 16K em 2007, descrita como ação arcade).
Título e slug `deathrider` conferidos com `grep -i`
contra as pastas do repositório (443 títulos) e
contra o `CATALOGO-ZX81.md`: ausentes dos dois.
As descrições públicas só registram o gênero (ação
arcade); esta é uma recriação original no espírito
do gênero — moto pseudo-3D pela floresta, atirar nos
dois pilotos rivais de cada setor e desviar das
árvores — sem ROM, código ou arte copiados.
Adaptações declaradas: valores, vidas, setores,
opções e ritmo são desta conversão.

## O jogo

Acelere pela floresta para alcançar os **dois
pilotos rivais** do setor: eles serpenteiam à
frente e só se aproximam se você mantiver a
velocidade alta. O **tiro segue a direção da moto**
(virar guia o tiro) e cada piloto derrubado vale
**100 pontos**; derrubar os dois vale bônus de 200,
alterna **dia/noite** e avança o setor, com a
floresta mais densa. Bater numa árvore em
velocidade custa uma das **3 vidas**. No título
escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (velocidade máxima e
densidade da floresta), **Z** começar de
**DIA/NOITE** e **2** som do motor **SIM/NAO**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** viram, **I** acelera, **Q**
  freia, **M** atira. Começa com **M**, espaço ou
  ENTER; **ENTER** pausa durante a partida (na
  pausa, ENTER volta e **T** sai para o título).
- **Joystick 1**: esquerda/direita viram, cima
  acelera, baixo freia (o **Q** da matriz é o baixo
  do joystick 1) e o **fogo** atira. Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `deathrider.wav/.cas` | `deathrider-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `deathrider-mono.wav/.cas` | `deathrider-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `deathrider-sg6.wav/.cas` | `deathrider-sg6-basic.wav/.cas` |

Na colorida, céu azul, chão verde, copas vermelhas
com tronco amarelo e pilotos vermelho/amarelo; à
noite céu e chão escurecem. Na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido
no `preview-mono.png`). Na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$30B9`/`$3297`, RG6 `$30B9`/`$3297`, SG6
`$31FC`/`$33DA` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
acelerando/virando/atirando e derrubando os dois
pilotos com avanço de setor e noite, pausa, batidas
nas árvores perdendo as 3 vidas até o fim do jogo e
o mesmo pelo joystick 1, com Q=baixo freando e fogo
atirando; alvo e árvore são lidos da memória só
para o roteiro mirar) e gera os previews PNG:
**34/34 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas (valores e ritmo aqui
são adaptação).

Preparado por Marcelo Coelho Silva.
