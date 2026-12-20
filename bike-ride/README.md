# Bike Ride — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 112 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**Bike Ride** consta da lista NVG/World of
Spectrum de programas ZX81
(`zx81/snaps/bikeride.p`, marcado "BUGGED!") e o
índice NVG descreve `BIKERIDE.P` (broken) como
"a bike ride thru twists and turns" — um passeio
de bicicleta por curvas. Editora e ano não
constam das descrições públicas encontradas.
Título e slug `bike-ride` conferidos com
`grep -i` contra as pastas do repositório (442
títulos) e contra o `CATALOGO-ZX81.md`: ausentes
dos dois. Recriação original a partir da
descrição pública, sem ROM, código ou arte
copiados. Adaptações declaradas: a estrada
sinuosa rolante, os cones, as velocidades, os
níveis, as vidas, os valores e o ritmo são desta
conversão.

## O jogo

Pedale pela **estrada sinuosa** sem sair da
pista nem bater nos **cones**. A estrada rola e
curva para os lados; a distância vale pontos
conforme a velocidade, cada cone passado vale
**25 pontos** e a cada **200 de distância** sobe
o nível (pista mais estreita). Sair da pista ou
bater num cone custa uma das **3 vidas** e a
bicicleta volta ao meio da pista piscando por
instantes. No título escolhem-se as opções:
**A** dificuldade **FACIL/NORMAL/DIFICIL**
(largura da pista e velocidade inicial), **Z**
pista **CAMPO/CIDADE/MONTANHA** (cenário das
margens: árvores, prédios ou montanhas) e **2**
cones **SIM/NAO**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** guiam a bicicleta,
  **A/Z** sobem e descem a velocidade e **M** é
  o turbo enquanto segurado. Começa com **M**,
  espaço ou ENTER; **ENTER** pausa durante a
  partida (na pausa, ENTER volta e **T** sai
  para o título).
- **Joystick 1**: esquerda/direita guiam, cima
  acelera e baixo freia (o **Q** da matriz é o
  baixo do joystick 1) e o **fogo** é o turbo.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `bike-ride.wav/.cas` | `bike-ride-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `bike-ride-mono.wav/.cas` | `bike-ride-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `bike-ride-sg6.wav/.cas` | `bike-ride-sg6-basic.wav/.cas` |

Na colorida, pista amarela com bordas e cones
vermelhos sobre grama verde e ciclista azul; na
fiel mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto e a cena vai em blocos
coloridos, com o placar em letras de bloco. Na
SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2A53`/`$2C31`, RG6
`$2A9B`/`$2C79`, SG6 `$2BD6`/`$2DB4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
guiando com O/P, velocidade com A/Z, turbo com
M, cones na pista, pausa, quedas saindo da pista
até perder as 3 vidas e o mesmo pelo joystick 1,
com Q=baixo freando, I acelerando e fogo no
turbo) e gera os previews PNG: **36/36
verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (a cópia preservada é
marcada como defeituosa; estrada, cones, valores
e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
