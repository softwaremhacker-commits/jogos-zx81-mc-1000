# Haydn — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 114 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrição pública:
o INDEX da biblioteca TSLIB no NVG (snaps
ZX81) registra `HAYDN.P` como **"Don't get
trampled on game"** — jogo de não ser pisado
(atropelado). Editora e ano não constam dessa
descrição. Título e slug `haydn` conferidos
com `grep -i` contra o `CATALOGO-ZX81.md` e
contra o `repo/` (450 títulos): ausentes dos
dois. Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Adaptações declaradas: manada de bois que
atravessa a arena em faixas horizontais nos
dois sentidos e some na borda oposta, notas
musicais para coletar (alusão ao nome Haydn),
valores, vidas, opções e ritmo são desta
conversão.

## O jogo

Não seja pisado pela **manada**: os bois
atravessam a arena em cinco faixas, alternando
o sentido, e pegue **3 notas musicais** para
fechar o nível: cada nota vale **50 pontos**,
sobreviver vale **1 ponto por segundo** e
fechar o nível rende bônus de **100 + 20 por
nível**, com manada maior e mais rápida. Ser
pisado custa uma vida e volta ao centro, com
breve invulnerabilidade. No título escolhem-se
as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (quantidade e
velocidade dos bois), **Z** vidas **3/5** e
**2** velocidade rápida **SIM/NAO** (jogador e
manada mais ágeis).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce e **M** corre (segurado). Começa com
  **M**, espaço ou ENTER; **ENTER** pausa durante
  a partida (na pausa, ENTER volta e **T** sai
  para o título) e **M** segue para o próximo
  nível. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: direções movem e o **fogo**
  corre; fogo também segue para o próximo nível.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `haydn.wav/.cas` | `haydn-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `haydn-mono.wav/.cas` | `haydn-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `haydn-sg6.wav/.cas` | `haydn-sg6-basic.wav/.cas` |

Na colorida, fundo azul, jogador amarelo,
bois vermelhos e nota verde; na fiel mono,
entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6
o fundo é preto e a cena vai em blocos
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
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2988`/`$2B66`, RG6 `$29A1`/`$2B7F`, SG6
`$2C35`/`$2E13` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P/A/Z movendo, boi atravessando em faixa,
sobreviver pontuando, pausa, coleta das 3 notas
fugindo da manada com bônus, nível 2, mortes
pisado pela manada até o fim do jogo e o mesmo pelo
joystick 1, com Q=baixo e fogo correndo) e gera
os previews PNG: **37/37 verificações em cada
uma das três versões** (CG6, RG6 fiel e SG6),
com os 6 previews gerados.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública ("Don't get trampled on
game"); arena, faixas, notas, valores e ritmo aqui
são adaptação declarada.

Preparado por Marcelo Coelho Silva.
