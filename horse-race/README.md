# Horse Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 113 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
a Sinclair Library (acervo NVG/World of Spectrum)
registra **Horse Race** para **ZX81 2K**, com
editora não registrada e sem ano; a revista SYNC
v2n6 (nov/dez 1982) lista Horse Race em cassete
para ZX81/TS1000 de 16K; o guia de compras da
Timex Sinclair User (1983) descreve **"a
five-horse race"** (corrida de cinco cavalos, sem
empates); e a Popular Computing Weekly de
20/05/1982 descreve a simulação no ZX81: cavalos
apresentados com as cotações (starting prices),
escolha do cavalo e aposta **"on the nose"**
(vitória) ou **"each way"** (vitória/colocação).
Título e slug `horse-race` conferidos com
`grep -i` contra o `CATALOGO-ZX81.md` e contra o
`repo/` (446 títulos): ausentes dos dois
(Racehorse Trainer é outro título, já convertido).
Recriação original a partir das descrições
públicas, sem ROM, código ou arte copiados.
Adaptações declaradas: nomes dos cavalos,
forças/cotações, valores de aposta e prêmios,
banca, número de corridas, opções e ritmo são
desta conversão.

## O jogo

**Cinco cavalos** correm da esquerda para a
direita. Antes de cada corrida, veja as
**cotações** (de 3/1 a 9/1, conforme a força
sorteada de cada cavalo), escolha o cavalo e o
**valor da aposta** (10, 20, 50 ou 100) e depois
o **tipo**: **VITORIA** paga a aposta mais a
cotação se o cavalo vencer; **COLOCACAO** paga
metade do prêmio de vitória mais um oitavo da
cotação se vencer, ou metade da aposta mais um
oitavo da cotação se chegar em segundo. A reunião
tem **5, 10 ou 15 corridas** (opção **A** no
título), a banca inicial é **100 ou 200** (opção
**Z**) e **2** liga a velocidade rápida. A reunião
acaba antes se a banca não cobrir a aposta mínima
de 10.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **A/Z** escolhe o cavalo, **O/P**
  muda o valor da aposta (e o tipo, na tela do
  tipo) e **M** confirma e larga. Começa com
  **M**, espaço ou ENTER; **ENTER** pausa durante
  a corrida (na pausa, ENTER volta e **T** sai
  para o título) e **M** segue para a próxima
  corrida. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: **cima/baixo** escolhe o cavalo,
  **esquerda/direita** muda valor e tipo e o
  **fogo** confirma, larga e segue para a próxima
  corrida. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `horse-race.wav/.cas` | `horse-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `horse-race-mono.wav/.cas` | `horse-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `horse-race-sg6.wav/.cas` | `horse-race-sg6-basic.wav/.cas` |

Na colorida, fundo azul, cavalos coloridos e
raias verdes; na fiel mono, cavalos pretos sobre
fundo branco, como no ZX81 (conferido no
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
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2AE8`/`$2CC6`, RG6 `$2B1D`/`$2CFB`, SG6
`$2C9F`/`$2E7D` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
A/Z/O/P escolhendo cavalo e aposta, tipo
vitória/colocação, corrida largando, cavalos
avançando, pausa, chegada dos cinco com colocação
e prêmio coerentes com a banca, reunião completa
até o fim e o mesmo pelo joystick 1, com Q=baixo)
e gera os previews PNG:
**44/44 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas (cinco cavalos,
cotações, aposta vitória/colocação); nomes,
forças, valores e ritmo aqui são adaptação
declarada.

Preparado por Marcelo Coelho Silva.
