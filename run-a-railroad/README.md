# Run a Railroad — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 103 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Denshattack** — jogo da
Undercoders/Fireshine para PC, PS5, Xbox Series X|S e
Nintendo Switch 2 (2026), sem edição ZX81 nas descrições
públicas. O substituto é **Run a Railroad**, edição ZX81
16K confirmada em listagem pública de títulos Sinclair
(Sinclair Library). Título e slug `run-a-railroad` foram
conferidos com `grep -i` contra todas as pastas do
repositório do conjunto (406 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. A pasta foi
reservada com `mkdir` na sequência 103, sem colidir com as
outras pastas da sequência. Recriação original — cenário,
desenho e código próprios, sem ROM, código ou arte
copiados; as descrições públicas confirmam a edição ZX81,
mas não detalham as regras, e as regras abaixo são a
adaptação declarada desta conversão.

## O jogo

Conduza sua locomotiva pelo pátio ferroviário, entre os
trilhos: embarque passageiros em **6 estações** por nível
(200 pontos cada, +15 de tempo e turbo por alguns
segundos) e desvie dos **trens desgovernados**, que
perseguem sua locomotiva. O **sinal direcional** (M/fogo,
na direção do último movimento) para um trem desgovernado
por alguns segundos e vale 50 pontos. São **3 vidas** e um
relógio por nível; completar a rota vale 500 mais bônus de
tempo, e o nível seguinte traz trens mais rápidos e menos
tempo. Adaptações declaradas: recorde, três níveis de
habilidade (tecla **A** no título gira 1–3; muda a
velocidade dos trens e o tempo) e **dois jogadores**
alternando a partida inteira (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e sinaliza;
  **O/P** move para esquerda/direita, **A** sobe,
  **Z** desce; o sinal segue a última direção.
- **Joystick 1**: o **fogo** começa e sinaliza;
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
| Colorida | CG6 128×192 (`$80=$98`) | `run-a-railroad.wav/.cas` | `run-a-railroad-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `run-a-railroad-mono.wav/.cas` | `run-a-railroad-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `run-a-railroad-sg6.wav/.cas` | `run-a-railroad-sg6-basic.wav/.cas` |

Na colorida, pátio verde, sua locomotiva amarela, trens
desgovernados vermelhos, trilhos azuis e estações
amarelas; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido visualmente no
`preview-mono.png` e no `preview-title-mono.png`); na SG6
o pátio vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel
vai em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$33FF`/`$35DD`, RG6
`$3420`/`$35FE`, SG6 `$352D`/`$370B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro,
sem pokes, em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, mover nas quatro
direções virando o sinal, estação/turbo e sinal
direcional parando trem pelo teclado, piloto embarcando
em 6 estações até completar a rota, fim de jogo por
colisão; o mesmo pelo joystick, com Q=desce) e gera os
previews PNG: **21/21 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
