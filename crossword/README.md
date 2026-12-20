# Crossword — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 116 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**"Crossword"**, da Computatutor, listada no
índice MIA (Missing in Action) do ZX81
(zx81stuff.org.uk, referência Sinclair User 2);
o pacote **"Games"** da Bridge Software para
ZX81 inclui Crossword (timexsinclair.com); e
**"Crossword"** (1982, C. J. Jones) é uma
ferramenta BASIC de montar e resolver palavras
cruzadas em grade de 5 a 15 casas, com dicas
horizontais e verticais e respostas validadas
contra a grade (timexsinclair.com). O slug
`crossword` foi conferido com `grep -i crossword`
contra o `CATALOGO-ZX81.md` e contra o `repo/`:
ausente dos dois. Recriação original a partir
das descrições públicas, sem ROM, código ou arte
copiados. Adaptações declaradas: grade 9×9 com
8 palavras cruzadas por tema (5 grades montadas
para esta conversão: ANIMAIS, FRUTAS, CORES,
ESCOLA, NATUREZA, girando a cada nível), palavras
e dicas em pt-BR sem acentos, valores, opções e
ritmo são desta conversão.

## O jogo

Palavras cruzadas: complete a grade pelas dicas.
A dica da palavra sob o cursor aparece abaixo da
grade (na SG6, à direita), com a direção
(HOR/VER) e o número de letras. Palavra completa
e certa trava destacada e vale **10 pontos por
letra**; completa e errada custa **5 pontos e 10
segundos** e conta para o limite de **8 erros**,
que encerra o jogo, como o tempo esgotado.
Completar as 8 fecha o nível com bônus de **50 +
metade do tempo restante** e traz o próximo tema.
No título escolhem-se as opções: **A** ajuda
**FACIL/NORMAL/DIFICIL** (FACIL: um terço das
letras já vem dado e travado; NORMAL: só as
dicas; DIFICIL: sem dica escrita e sem revelar),
**Z** tema inicial e **2** tempo **180/360/LIVRE**
segundos. **H** (no modo MOVER) revela a letra
sob o cursor por **20 pontos**, menos no DIFICIL.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: dois modos, alternados com
  **ESPAÇO** (o rodapé mostra MOVER ou DIGITAR).
  No **MOVER**: **O/P** esquerda/direita, **A/Z**
  sobe/desce (mover também escolhe a direção da
  palavra: horizontal ao andar de lado, vertical
  ao subir/descer), **M** gira a direção, **H**
  revela a letra e **ENTER** pausa (na pausa,
  ENTER volta e **T** sai para o título). No
  **DIGITAR**: as letras **A–Z** preenchem a casa
  e o cursor avança pulando casas travadas,
  **ENTER** gira a direção e **]** apaga a letra
  (em casa vazia, volta uma casa e apaga).
  Começa com **M**, espaço ou ENTER; **M** segue
  para o próximo nível. O **Q** como movimento não
  é usado no teclado: é o baixo do joystick 1
  (como letra, Q digita normalmente).
- **Joystick 1**: direções movem o cursor e o
  **fogo** abre o seletor de letra da casa atual:
  cima/baixo giram a letra (A–Z) e o fogo confirma
  e avança; fogo também segue para o próximo
  nível. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `crossword.wav/.cas` | `crossword-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `crossword-mono.wav/.cas` | `crossword-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `crossword-sg6.wav/.cas` | `crossword-sg6-basic.wav/.cas` |

Na colorida, fundo azul, casas amarelas com
letras azuis, casas pretas azuis, palavras
achadas verdes e cursor vermelho, com a dica
abaixo da grade; na fiel mono, letras pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`), com casas pretas pretas e
achadas invertidas (branco sobre preto); na SG6
o fundo é preto, as casas vazias são pontos
azuis, as letras vão em blocos 3×4 desenhados
para serem distintas entre si (amarelas, verdes
nas achadas, vermelhas nas dadas), com a dica à
direita da grade e o placar em letras de bloco.
Na SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos) e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado completa via AY com reg7
reescrito a cada varredura e desenho incremental) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3B17`/`$3CF5`, RG6 `$3BCA`/`$3DA8`, SG6
`$3D08`/`$3EE6` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes —
só leitura de variáveis, inclusive da solução para
preencher as palavras (opções A/Z/2 valendo no jogo,
ajuda, teclado O/P/A/Z movendo o cursor, grade e
palavras conferidas na memória, pausa, alternar
MOVER/DIGITAR, digitar e apagar letra, girar a
direção, palavra certa com pontos, palavra errada
custando pontos e tempo, correção, H revelando por
20, nível completo com bônus, nível 2 com tema novo,
fim por 8 erros e o mesmo pelo joystick 1, com Q=baixo
e o fogo abrindo o seletor de letra até completar a
palavra) e gera os previews PNG: **49/49 verificações
em cada uma das três versões** (CG6, RG6 fiel e SG6),
com os 6 previews gerados e conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas; grades, temas, palavras,
dicas, valores e ritmo aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.
