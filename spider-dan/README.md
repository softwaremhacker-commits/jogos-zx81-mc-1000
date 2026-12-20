# Spider-Dan — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 78 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Marvel's Spider-Man 2**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo
de PS5 (2023); *Spider-Man 2* (2004) também não saiu para o
ZX81, e o *Questprobe featuring Spider-Man* (1984) é do ZX
Spectrum. O substituto temático é **Spider-Dan**, da
Synchro-Sette (abril/1982), confirmado para o **ZX81** 1K e
ainda não convertido neste conjunto (slug `spider-dan`
conferido contra os 308 jogos do repositório). A descrição
pública da época diz: um arranha-céu gráfico é exibido, uma
figura sobe por ele de forma aleatória e meio descontrolada,
o jogador aperta esquerda/direita para controlá-la e o
objetivo é chegar ao topo sem derrubar nenhum bloco do
prédio. Recriação original dessas regras públicas, sem ROM,
código ou arte copiados.

## O jogo

Dan **sobe sozinho** pela fachada e **deriva ao acaso** para
os lados; você só corrige para **esquerda/direita** para ele
não pisar nos **blocos rachados** (derruba o bloco e cai).
Adaptações declaradas: vasos que caem das janelas, estrelas
para recolher (+25), **teia** que segura a subida por um
instante (e poupa o fôlego), fôlego que drena, 5 pontos por
andar, +100 no topo, 3 vidas, recorde, níveis com mais
blocos frágeis e três velocidades (tecla **A** no título
gira 1–3).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita e **M** lança a teia.
- **Joystick 1**: o **fogo** começa e lança a teia;
  **esquerda/direita** corrigem a subida (baixo é o **Q** da
  matriz, não usado neste jogo).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `spider-dan.wav/.cas` | `spider-dan-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `spider-dan-mono.wav/.cas` | `spider-dan-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `spider-dan-sg6.wav/.cas` | `spider-dan-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (O/P e teia pelo
teclado até o fim das 3 vidas, e esquerda/direita e teia
pelo joystick, sem pokes) e gera os previews PNG. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
