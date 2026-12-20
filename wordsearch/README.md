# Wordsearch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 115 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrição pública:
**"Create a Word Search Puzzle"**, de Bill
McCray, na revista SYNC v1 n6 (novembro/
dezembro de 1981), programa de caça-palavras
15×11 para o ZX80, depois convertido para
ZX81/TS1000 por Duncan Teague ("Wordsearch:
A Comparison between the ZX80 and TS1000",
novembro/dezembro de 1986, timexsinclair.com,
que declara o ZX81 equivalente ao TS1000);
também há **"Word Search"** na ZX-Appeal
(verão de 1990, antes "Puzzle Generator",
1989). O slug `wordsearch` foi conferido com
`grep -i word` contra o `CATALOGO-ZX81.md` e
contra o `repo/` (455 títulos): ausente dos
dois (só consta `sword-of-peace`). Recriação
original a partir das descrições públicas, sem
ROM, código ou arte copiados. Adaptações
declaradas: grade 9×10, temas e palavras em
pt-BR sem acentos, seleção pelos dois
extremos, valores, opções e ritmo são desta
conversão.

## O jogo

Caça-palavras: uma grade **9×10** de letras
esconde as palavras da lista, de um tema que
gira a cada nível (**ANIMAIS, FRUTAS, CORES,
ESCOLA, NATUREZA**). Mova o cursor até a
primeira letra da palavra, marque, vá até a
última letra e confirme — a palavra achada
fica destacada na grade e riscada da lista
(na SG6, verde). Cada palavra vale **10
pontos por letra**; erro (linha que não é
palavra, ou seleção curta/torta) custa **5
pontos e 10 segundos** e conta para o limite
de **8 erros**, que encerra o jogo, como o
tempo esgotado. Achar todas fecha o nível com
bônus de **50 + metade do tempo restante** e
traz tema e grade novos. No título escolhem-se
as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (FACIL: só direita e
baixo; NORMAL: mais as diagonais para a
direita; DIFICIL: os oito sentidos, inclusive
invertidos), **Z** palavras **5/7/9** e **2**
tempo **120/240/LIVRE** segundos.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce e **M** (ou espaço) marca a letra
  e confirma o outro extremo; marcar a mesma
  célula cancela e **T** cancela a seleção.
  Começa com **M**, espaço ou ENTER; **ENTER**
  pausa durante a partida (na pausa, ENTER volta
  e **T** sai para o título) e **M** segue para
  o próximo nível. O **Q** não é usado no
  teclado: é o baixo do joystick 1.
- **Joystick 1**: direções movem o cursor e o
  **fogo** marca/confirma (na mesma célula,
  cancela); fogo também segue para o próximo
  nível. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `wordsearch.wav/.cas` | `wordsearch-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `wordsearch-mono.wav/.cas` | `wordsearch-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `wordsearch-sg6.wav/.cas` | `wordsearch-sg6-basic.wav/.cas` |

Na colorida, fundo azul, letras amarelas,
palavras achadas verdes e cursor/seleção
vermelhos, com a lista abaixo da grade; na
fiel mono, letras pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`),
com achadas sublinhadas; na SG6 o fundo é
preto e grade e lista vão em letras de bloco
3×4 desenhadas para serem distintas entre si
(a mini 3×3 do painel confunde H/M/N/W), com
a lista à direita da grade e o placar em
letras de bloco. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos)
e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3963`/`$3B41`, RG6 `$3980`/`$3B5E`, SG6
`$3AA1`/`$3C7F` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes —
só leitura de variáveis, inclusive das posições das
palavras escondidas para selecioná-las (opções A/Z/2
valendo no jogo, ajuda, teclado O/P/A/Z movendo o
cursor, grade e palavras conferidas na memória,
pausa, marcação pelos dois extremos achando as 7
palavras com pontos e bônus, erro custando pontos e
tempo, cancelamento na mesma célula, nível 2 com
tema novo, fim por 8 erros e o mesmo pelo joystick
1, com Q=baixo e fogo marcando) e gera os previews
PNG: **46/46 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6 previews
gerados e conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas; grade, temas, palavras,
valores e ritmo aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.
