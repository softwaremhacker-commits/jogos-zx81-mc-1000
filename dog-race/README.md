# Dog Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 112 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**Dog Race, EZRA GROUP II, 1K, ZX81/TS 1000**
(catálogo Timex/Sinclair), e a lista NVG/World of
Spectrum registra **Dog Race. ZX81** (`dogs.p`).
O ano não foi localizado nas descrições
consultadas. A descrição irmã **Dog Races**, da
mesma editora, resume a mecânica: ver os cães
perseguirem o coelho e adivinhar o vencedor.
Título e slug `dog-race` conferidos com `grep -i`
contra o `CATALOGO-ZX81.md` e contra as pastas do
repositório (442 títulos): ausentes dos dois (só
Night Gunner e Klingons citam "dog"). Recriação
original a partir dessa descrição, sem ROM, código
ou arte copiados. Adaptações declaradas: aposta em
pontos com cotação pela forma, segundo lugar
devolve metade, campeonato de 8 corridas, valores
e ritmo são desta conversão.

## O jogo

Adivinhe o **vencedor**: escolha um cão, ajuste a
aposta e veja os cães perseguirem o **coelho** até
a linha de chegada quadriculada. Cada cão tem uma
**forma** (F, de 1 a 5 sinais +): forma alta corre
com vantagem, mas paga cotação menor (COT de 2 a
6). Vencer paga **aposta × cotação**; chegar em
segundo **devolve metade** da aposta. Você começa
com **200 pontos** e disputa um campeonato de
**8 corridas** (acaba antes se o saldo não cobrir
a aposta mínima de 10). No título escolhem-se as
opções: **A** velocidade **LENTA/NORMAL/RAPIDA**,
**Z** cães **6/4/5** e **2** forma **SIM/NAO**
(com NAO, a forma fica escondida atrás de `?????`,
mas a cotação continua visível).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **1–6** escolhe o cão, **O/P**
  diminui/aumenta a aposta de 10 em 10 e **M**
  larga a corrida (e segue para a próxima).
  Começa com **M**, espaço ou ENTER; **ENTER**
  pausa na aposta ou na corrida (na pausa, ENTER
  volta e **T** sai para o título).
- **Joystick 1**: **cima/baixo** escolhe o cão
  (o **Q** da matriz é o baixo do joystick 1),
  **esquerda/direita** ajusta a aposta e o
  **fogo** larga e segue para a próxima corrida.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `dog-race.wav/.cas` | `dog-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `dog-race-mono.wav/.cas` | `dog-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `dog-race-sg6.wav/.cas` | `dog-race-sg6-basic.wav/.cas` |

Na colorida, fundo azul, raias verdes, cães
vermelhos/amarelos/verdes e coelho amarelo; na
fiel mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto e a pista vai em blocos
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
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental na corrida) e
confere **BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$2C50`/`$2E2E`, RG6 `$2C6D`/`$2E4B`, SG6
`$3018`/`$31F6` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
escolhendo cão e aposta, pausa, largada com aposta
descontada, corrida até a chegada com pagamento
conferido pela fórmula, campeonato de 8 corridas
até o fim do jogo e o mesmo pelo joystick 1, com
Q=baixo escolhendo o cão, esquerda/direita na
aposta e fogo largando) e gera os previews PNG:
**52/52 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (ano não localizado;
valores, cotações e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
