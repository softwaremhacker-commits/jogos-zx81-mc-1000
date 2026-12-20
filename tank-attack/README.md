# Tank Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 102 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Pragmata** — jogo da Capcom para
PS5, PC, Xbox Series X/S e Nintendo Switch 2 (2026),
sem edição ZX81 nas descrições públicas. O substituto
é **Tank Attack**, edição ZX81 16K confirmada em
listagem pública de títulos Sinclair. Título e slug
`tank-attack` foram conferidos com `grep -i` contra
todas as pastas do repositório do conjunto (403
títulos) e contra o `CATALOGO-ZX81.md`: ausentes dos
dois. A pasta foi reservada com `mkdir` na sequência
102, sem colidir com as outras pastas da sequência.
Recriação original — cenário, desenho e código
próprios, sem ROM, código ou arte copiados; as
descrições públicas confirmam a edição ZX81, mas não
detalham as regras, e as regras abaixo são a
adaptação declarada desta conversão.

## O jogo

Comande seu tanque numa arena de batalha: destrua
**6 tanques inimigos** por nível (200 pontos cada)
com o **tiro direcional** — o canhão aponta para o
último movimento —, pegue os **galões de
combustível** (150 pontos, +15 de tempo e turbo por
alguns segundos) e desvie dos inimigos, que
perseguem e atiram quando alinhados. São **3 vidas**
e um relógio por nível; completar o nível vale 500
mais bônus de tempo, e o nível seguinte traz
inimigos mais rápidos e menos tempo. Adaptações
declaradas: recorde, três níveis de habilidade
(tecla **A** no título gira 1–3; muda a velocidade
dos inimigos e o tempo) e **dois jogadores**
alternando a partida inteira (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e atira;
  **O/P** move para esquerda/direita, **A** sobe,
  **Z** desce; o canhão segue a última direção.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem, **cima** sobe, **baixo**
  desce (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `tank-attack.wav/.cas` | `tank-attack-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `tank-attack-mono.wav/.cas` | `tank-attack-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `tank-attack-sg6.wav/.cas` | `tank-attack-sg6-basic.wav/.cas` |

Na colorida, campo verde, seu tanque amarelo,
inimigos vermelhos e crateras azuis; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 a arena vai em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$35B6`/`$3794`, RG6
`$35D5`/`$37B3`, SG6 `$36E4`/`$38C2` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro,
sem pokes, em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, mover nas quatro
direções virando o canhão, combustível/turbo e tiro
direcional pelo teclado, piloto destruindo 6 tanques
até completar o nível, fim de jogo por colisão; o
mesmo pelo joystick, com Q=desce) e gera os previews
PNG: **21/21 verificações nas três versões**. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
