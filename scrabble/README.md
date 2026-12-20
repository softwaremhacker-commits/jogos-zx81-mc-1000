# Scrabble — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 117 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Não há edição completa oficial de Scrabble para o
ZX81 nas listas consultadas: a edição clássica é
**Computer Scrabble** (Psion/Sinclair Research,
1983) para o ZX Spectrum 48K, com dicionário de
mais de 11 mil palavras (Sinclair User 20; V&A
Museum of Childhood; ZXDB). No ZX81 constam
**Scrabble Scorer** (16K, editora não registrada,
listado na Sinclair Library/ZXDB) e **ZXrabble**,
do pacote Wordplay 2 (Orbyte, citado na SYNC
v3 n3, 1983): 7 letras para formar a palavra
mais longa. O slug `scrabble` foi conferido com
`grep -i scrabble` contra o `CATALOGO-ZX81.md` e
contra o `repo/`: ausente dos dois. Recriação
original das regras públicas do jogo de
tabuleiro, sem ROM, código ou arte copiados.

Adaptações declaradas (o Scrabble completo 15×15
com dicionário não cabe em 16 KB): grade **9×9**
com casas de prêmio próprias, dicionário
embutido **reduzido a 18 palavras** de 4–5 letras
em pt-BR sem acentos (RATO, OLHO, VIDA, JOGO,
LEAO, PEIXE, AMIGO, TEMPO, CHUVA, PRATA, PEDRA,
CAMPO, MONTE, NARIZ, CARTA, CARRO, PONTE,
LEITE), cruzamentos de 2–3 letras livres,
valores de letras aproximados, jogador contra o
computador, rodadas contadas, bingo de 30 ao
usar as 7 letras e sem coringa. O suporte
inicial e o trocado trazem as letras de uma
palavra de 5 do dicionário mais 2 sorteadas,
para sempre haver jogada; nas reposições vale o
saco de letras, e sem jogada troca-se (T) ou
passa-se a vez (V).

## O jogo

Forme palavras cruzadas com as 7 letras do
suporte, ligando nas letras já no tabuleiro; a
primeira jogada passa pelo centro. Casas de
prêmio: ponto azul dobra a letra, casa vermelha
triplica a letra (ou triplica a palavra, nos
cantos), casa amarela dobra a palavra. Palavra
fora do dicionário, cruzamento de 4+ letras fora
do dicionário ou sem ligação: jogada recusada,
**−5 pontos** e conta erro (**8 erros** encerram
a partida). Depois da sua jogada a CPU joga com
o suporte dela (pensa alguns segundos; no
DIFICIL, mais). Vence quem somar mais ao fim
das rodadas. No título escolhem-se as opções:
**A** dificuldade da CPU **FACIL** (primeira
jogada válida) / **NORMAL** (aceita jogada boa
cedo) / **DIFICIL** (melhor jogada encontrada),
**Z** rodadas **6/10/14** e **2** prêmio
**COM/SEM**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: dois modos, alternados com
  **ESPAÇO** (o rodapé mostra MOVER ou DIGITAR).
  No **MOVER**: **O/P** esquerda/direita, **A/Z**
  sobe/desce (mover também escolhe a direção da
  palavra), **M** gira a direção, **T** troca as
  letras e passa a vez, **V** passa a vez, **]**
  desfaz a última letra pendente e **ENTER**
  pausa (na pausa, ENTER volta e **T** sai para
  o título). No **DIGITAR**: as letras **A–Z** do
  suporte colocam a letra pendente e o cursor
  avança (letra já no tabuleiro só avança se
  conferir), **ENTER** confirma a jogada e **]**
  desfaz. Começa com **M**, espaço ou ENTER. O
  **Q** como movimento não é usado no teclado: é
  o baixo do joystick 1 (como letra, Q digita
  normalmente).
- **Joystick 1**: direções movem o cursor e o
  **fogo** abre o seletor do suporte: cima/baixo
  giram a letra (até **SAIR**), fogo coloca,
  esquerda desfaz e direita confirma a jogada.
  Começa com fogo ou uma direção. Trocar/passar
  a vez só pelo teclado.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `scrabble.wav/.cas` | `scrabble-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `scrabble-mono.wav/.cas` | `scrabble-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `scrabble-sg6.wav/.cas` | `scrabble-sg6-basic.wav/.cas` |

Na colorida, fundo azul, casas normais verdes,
prêmios azuis/amarelos/vermelhos, suas letras
azuis sobre amarelo, letras da CPU amarelas
sobre vermelho, pendentes amarelas sobre verde
e suporte abaixo da grade; na fiel mono, letras
pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`), com grade
fina, prêmios em pontos pretos, pendentes
invertidas e letras da CPU sublinhadas; na SG6
o fundo é preto, as casas vazias são pontos
coloridos, as letras vão em blocos 3×4 desenhados
para serem distintas entre si (amarelas as suas,
vermelhas as da CPU, verdes as pendentes), com
placar e suporte em letras de bloco à direita.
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
`$3D0B`/`$3EE9`, RG6 `$3D60`/`$3F3E`, SG6
`$3DE6`/`$3FC4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes —
só leitura de variáveis, com o dicionário lido do
fonte (opções A/Z/2, ajuda, teclado O/P/A/Z movendo o
cursor, pausa, jogada inválida recusada com erro,
jogada válida pelo centro valendo pontos e com
resposta da CPU avançando a rodada, desfazer letra,
trocar e passar a vez com a CPU jogando, fim por 8
erros e o mesmo pelo joystick 1, com Q=baixo, fogo
abrindo o seletor do suporte, esquerda desfazendo,
direita confirmando e SAIR voltando a mover) e gera
os previews PNG: **53/53 verificações em cada uma das
três versões** (CG6, RG6 fiel e SG6), com os 6
previews gerados e conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/.venvs/life-smoke`).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo (inclusive o tempo de pensamento da
CPU) e leitura de teclado/joystick no aparelho —
isso fica para o teste de Marcelo no MAME4droid ou
em hardware real; a versão SG6 não teve teste em
hardware e o EMU1000 não renderiza SG6. Também não
foram conferidos os detalhes finos das edições
citadas além das descrições públicas; grade,
prêmios, dicionário, valores, opções e ritmo aqui
são adaptação declarada.

Preparado por Marcelo Coelho Silva.
