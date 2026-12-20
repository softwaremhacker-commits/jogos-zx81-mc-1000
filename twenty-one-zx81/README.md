# Twenty-One — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 98 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Marvel's Wolverine**, jogo de ação
da Insomniac para PlayStation 5 (2026 nas descrições
públicas) — não há edição ZX81 dele. O substituto é
**Twenty-One**, da Sinclair Research, na **Cassette 4:
Games** para ZX81 com 16K (catálogo Sinclair de 1981):
Blackjack de dados, cinco rodadas por partida, o jogador
sempre começa e tenta um total de 21 ou o mais perto
possível, sem passar. Slug `twenty-one-zx81` ausente dos
títulos do repositório e do catálogo (`grep -i`) e
reservado nesta sequência, sem colisão com as pastas já
presentes. Recriação original a partir de descrições
públicas, sem ROM, código ou arte copiados.

## O jogo

Cinco **rodadas** de Blackjack com **dado**: você sempre
começa, rola o dado somando ao total e decide quando
**parar** — o objetivo é chegar a **21** ou o mais perto
possível, sem passar; estourou, perdeu a rodada. Depois
a **banca** rola tentando passar o seu total: se
estourar, você vence; se empatar, empate. Pontos por
rodada vencida (mais perto de 21, mais pontos), bônus
por **21 exato** e poucos pontos pelo empate.
Adaptações declaradas: dado de 1 a 6 a cada rolagem,
comportamento da banca por nível (tecla **A** no título:
nível 1 a banca para em 17, nível 2 em 19, nível 3 ela
sempre busca vencer, inclusive desempatar) e **dois
jogadores** alternando a partida inteira (tecla **2** no
título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e rola o
  dado; **Z** para de rolar e passa a vez à banca.
- **Joystick 1**: o **fogo** começa e rola; **baixo**
  (o **Q** da matriz) para de rolar.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `twentyone.wav/.cas` | `twentyone-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `twentyone-mono.wav/.cas` | `twentyone-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `twentyone-sg6.wav/.cas` | `twentyone-sg6-basic.wav/.cas` |

Na colorida, feltro verde com dados amarelos de pontos
vermelhos e banca vermelha; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a cena vai
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a cada
varredura) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$29F5`/`$2BD3`, RG6 `$2A11`/`$2BEF`, SG6
`$2B24`/`$2D02` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, rolagem, parada, bot sem
pokes completando as 5 rodadas contra a banca e fim de
partida — pelo teclado e pelo joystick, com Q=baixo) e
gera os previews PNG: **20/20 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
