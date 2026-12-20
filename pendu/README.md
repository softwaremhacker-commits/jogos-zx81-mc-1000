# Pendu — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 111 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**Le Pendu, ERE Informatique, 1984, ZX81 16K**,
o jogo da forca francês, lançado em fita com
Casse-Briques (cassette de 2 jogos; a lista
francesa de jogos ZX81 registra Casse-briques,
1983, Ère informatique, cassette com Pendu, e o
arquivo Sinclair registra Le Pendu, 1984, ERE
Informatique, ZX81 16K). Título e slug `pendu`
conferidos com `grep -i` contra as pastas do
repositório (438 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. Recriação
original a partir da descrição pública do gênero
(adivinhar a palavra letra a letra antes de
completar a forca), sem ROM, código ou arte
copiados. Adaptações declaradas: palavras em
português por tema (32 palavras), valores, vidas,
dica de vogal e ritmo são desta conversão.

## O jogo

Adivinhe a **palavra secreta** letra a letra.
Letra certa revela todas as ocorrências e vale
**10 pontos** cada; letra errada desenha mais
uma parte da forca (9 partes: base, poste,
viga, corda, cabeça, tronco, braços e pernas).
Letra repetida não custa nada. Completar a
palavra vale bônus de 50 mais 10 por erro que
sobrou e abre a palavra seguinte; completar a
forca custa uma das **3 vidas**, revela a
palavra e segue para outra. O alfabeto na tela
marca as letras usadas (certas e erradas). No
título escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (9/7/5 erros e
palavras mais longas nas dificuldades maiores),
**Z** tema **GERAL/ANIMAIS/COMIDA/LUGARES** e
**2** dica de vogal **SIM/NAO** (revela uma
vogal da palavra no começo, sem pontos).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: digite a **letra** do palpite
  (A–Z). Começa com **M**, espaço ou ENTER;
  **ENTER** pausa durante a partida (na pausa,
  ENTER volta e **T** sai para o título) e
  **M** segue para a próxima palavra.
- **Joystick 1**: as direções movem o cursor
  pelo alfabeto na tela (o **Q** da matriz é o
  baixo do joystick 1) e o **fogo** escolhe a
  letra; fogo também segue para a próxima
  palavra. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `pendu.wav/.cas` | `pendu-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `pendu-mono.wav/.cas` | `pendu-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `pendu-sg6.wav/.cas` | `pendu-sg6-basic.wav/.cas` |

Na colorida, fundo azul, forca verde, boneco
amarelo, letras certas verdes e erradas
vermelhas no alfabeto; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`), com ponto
sob a letra certa e risco sobre a errada; na
SG6 o fundo é preto e a cena vai em blocos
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
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2B05`/`$2CE3`, RG6
`$2BB7`/`$2D95`, SG6 `$2C69`/`$2E47` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
digitando letra errada, repetida sem custo e
certa pontuando, forca com 4 partes, pausa,
palavra completa com bônus, três enforcamentos
perdendo as 3 vidas até o fim do jogo e o mesmo
pelo joystick 1, com cursor no alfabeto, Q=baixo
e fogo escolhendo letra certa e errada; a
palavra secreta é lida da memória só para o
roteiro saber o que digitar) e gera os previews
PNG: **40/40 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública do gênero (palavras,
valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
