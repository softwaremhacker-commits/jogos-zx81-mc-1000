# Super Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 94 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Call of Duty: Black Ops 7** (2025,
PlayStation 4/5, Xbox One/Series X|S e Windows) — não há
edição ZX81 dele. O substituto é **Super Invaders** (1982),
clássico ZX81 da Bridge Software, invasores de cassete da
era 16K com placar na tela e tabela de recordes. Slug
`super-invaders` ausente dos 372 títulos do repositório e
da sequência 94, reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## O jogo

Formação de **8×4 invasores** marchando e descendo: abata
todos antes que pousem sobre os escudos. Quatro **escudos
erodem** com tiros e bombas, a **nave-mãe** cruza o topo
valendo **100 pontos**, limpar a onda dá **bônus de 200** e
a próxima desce mais baixa e mais rápida. Linhas valem
30/20/10/10 pontos. Adaptações declaradas: recorde, três
níveis de habilidade (tecla **A** no título gira 1–3; muda
o ritmo da formação e das bombas), **duas pistas** para o
canhão e **dois jogadores** alternando a partida inteira
(tecla **2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem
  o canhão, **A/Z** trocam a pista e **M** atira.
- **Joystick 1**: o **fogo** começa e atira; as **direções**
  movem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `super-invaders.wav/.cas` | `super-invaders-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `super-invaders-mono.wav/.cas` | `super-invaders-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `super-invaders-sg6.wav/.cas` | `super-invaders-sg6-basic.wav/.cas` |

Na colorida, céu azul, invasores vermelhos/amarelos/verdes,
canhão amarelo e escudos verdes; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com invasores e
escudos em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o placar vai em
letras de bloco numa linha só e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — formação só redesenha ao marchar) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3209`/`$33E7`, RG6 `$3221`/`$33FF`, SG6 `$32D1`/`$34AF`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, move nas duas direções, troca
de pista, atira, limpa a onda de 32 sem pokes, fim de jogo
sem pokes, e abates pelo joystick, com Q=baixo descendo a
pista) e gera os previews PNG: **23/23 verificações nas
três versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
