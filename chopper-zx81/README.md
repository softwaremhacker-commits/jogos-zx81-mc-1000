# Chopper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 113 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
a lista NVG/World of Spectrum dos snaps ZX81
registra **"Chopper (FNAR! Ed). ZX81"**
(`zx81/snaps/chopper.p`), e o catálogo
Timex/Sinclair descreve **Chopper**, da
**Just Games**, 16K para TS 1000 (família
ZX81), anunciado na revista Sync de
novembro/dezembro de 1982: manobrar o
helicóptero pela caverna traiçoeira até a
base inimiga, desviando do fogo constante
dos tanques, dos mísseis e de outros
obstáculos, em terreno acidentado. Título
exato e slug `chopper-zx81` conferidos com
`grep -i` contra o `CATALOGO-ZX81.md` e
contra o `repo/` (446 títulos): ausentes
dos dois — só há o distinto Chopper Drop
3000 (Nama, 2009), já convertido. Recriação
original a partir da descrição pública, sem
ROM, código ou arte copiados. Adaptações
declaradas: caverna com rolagem lateral,
gravidade e inércia do helicóptero, tiro do
helicóptero, valores, vidas, opções e ritmo
são desta conversão.

## O jogo

Você pilota o **helicóptero** por uma
**caverna** que rola para a esquerda, com
teto e chão de rocha irregulares, até a
**base inimiga** no fim do percurso
(distância no placar). **Tanques** no chão
atiram contra você e **mísseis** vêm de
frente; bater na rocha ou ser atingido
custa uma vida. A distância vale 1 ponto por
trecho, tanque abatido vale **50** e míssil
**30**; chegar à base vale bônus de
**200 + 50 por nível** e abre o nível
seguinte, com caverna mais longa e estreita
e mais inimigos. No título escolhem-se as
opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (largura da
caverna, distância e inimigos), **Z** vidas
**3/5** e **2** velocidade rápida **SIM/NAO**
(rolagem e helicóptero mais ágeis).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce (com gravidade: soltar faz cair)
  e **M** atira. Começa com **M**, espaço ou
  ENTER; **ENTER** pausa durante a partida (na
  pausa, ENTER volta e **T** sai para o título)
  e **M** segue para o próximo nível. O **Q**
  não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: direções pilotam e o **fogo**
  atira; fogo também segue para o próximo
  nível. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `chopper.wav/.cas` | `chopper-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `chopper-mono.wav/.cas` | `chopper-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `chopper-sg6.wav/.cas` | `chopper-sg6-basic.wav/.cas` |

Na colorida, caverna azul, rocha verde,
helicóptero amarelo e inimigos vermelhos; na
fiel mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto e a cena vai em blocos
coloridos, com o placar em letras de bloco e sem
linha de mensagem (cairia sobre o chão da
caverna). Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$34C0`/`$369E`, RG6 `$34DF`/`$36BD`, SG6
`$3667`/`$3845` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P/A/Z pilotando, inimigo surgindo, caverna
rolando e pontuando, M atirando, pausa, voo até
a base com bônus, nível 2, quedas no terreno até
o fim do jogo e o mesmo pelo joystick 1, com
Q=baixo e fogo atirando) e gera os previews PNG:
**37/37 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas (caverna, base,
tanques e mísseis); rolagem, gravidade, tiro,
valores e ritmo aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.
