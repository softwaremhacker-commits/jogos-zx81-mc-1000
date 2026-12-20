# Princess of Kraal — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 82 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Black Myth: Wukong**, action RPG de
2024 para PlayStation 5, Windows e Xbox Series X/S — não há
edição ZX81 dele. O substituto é **Princess of Kraal**
(Michael Orwin, Cassette 3, 1982), aventura confirmada para
o **ZX81 com 16K** e ainda não convertida neste conjunto
(slug `princess-of-kraal` ausente dos 324 títulos do
repositório e das demais pastas da sequência 82). A
descrição pública da época (*Sinclair User*, maio e outubro
de 1982): resgatar a princesa de uma masmorra de seis
níveis, com escolha de dificuldade, tempo e tipo de
labirinto, perigos de desabamentos, monstros e inundações e
bônus pelo caminho. Recriação original dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Desça os **6 níveis** da masmorra pelas **escadas**, ache as
**3 chaves** (50 pontos cada) que abrem a cela da princesa
no fundo, pegue os **bônus** (25) e fuja das **pedras** que
caem — elas piscam um aviso no topo antes de despencar — e
dos **monstros** de patrulha, que a **espada** mata de
perto (25). Depois do resgate (100), a **água sobe** do
fundo da masmorra: volte à **saída no topo** antes que ela
alcance você (100 mais o tempo restante). Adaptações
declaradas: tempo por vida (165/150/135 s conforme a
habilidade), 10 pontos por nível novo alcançado, escadas,
chaves e bônus mudando de lugar a cada masmorra, pedras
mais frequentes nas masmorras seguintes, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna 1/2 jogadores),
cada um com sua masmorra, chaves e resgate. Pedra, monstro,
água ou tempo esgotado custa uma vida; as chaves já achadas
ficam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe pela escada, **Z**
  desce pela escada e **M** golpeia com a espada.
- **Joystick 1**: o **fogo** começa e golpeia;
  **esquerda/direita/sobe/desce** andam e usam as escadas
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `princess-of-kraal.wav/.cas` | `princess-of-kraal-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `princess-of-kraal-mono.wav/.cas` | `princess-of-kraal-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `princess-of-kraal-sg6.wav/.cas` | `princess-of-kraal-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, pedras, monstros, água e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3A8F`/`$3C6D`, RG6 `$3AB2`/`$3C90`, SG6 `$3B1C`/`$3CFA`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, move nos dois eixos, desce os 6
níveis achando as 3 chaves, mata monstros com a espada,
resgata a princesa e foge pelo teclado desviando das
pedras, fim das 3 vidas sem pokes, e desce, resgata e foge
pelo joystick, com Q=baixo) e gera os previews PNG:
**21/21 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
