# Stairs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 436, jogo 1 de 4, da frente ZX 81 - MC 1000.
Conte os degraus da escada, veja o escalador subir alguns
deles um a um e responda quantos ele subiu e quantos
faltam — antes que o gato roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boxers
Apprentice and the Rat”** (grafia sem apóstrofo, conto/fábula
clássica). Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da frente, ele
foi substituído por um clássico/type-in ZX81 confirmado ainda
não convertido:

- **Stairs**, de **Ms Goodridge**, type-in educacional para
  **ZX81**;
- publicado na ***ZX Computing*** de **junho/julho de 1983**,
  **p. 45**, na seção **“Six of the Best”** (o índice de
  type-ins da revista confere título, autora, edição, página,
  tipo educacional e máquina ZX81; é um dos seis programas
  educativos da seção, a mesma de **Ants** e **Monster
  Division**, já convertidos separadamente).

Anti-duplicado rigoroso: título e slug `stairs` conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, espaço e tudo junto —
livres. Descartados na busca por colisão de variante ou por
serem seção de programa já convertido: **Anagrams**
(Anagram), **Fireman** (The Fireman), **Helicopter**
(Helicopter Landing), **House Name File** (seção de House
Names), **Maths Maze** (Math Maze), **Money Grabber** (Money
Grabba/Moneygrabber), **Pit with Monsters** (Monster Pit) e
**Screen Store** (Toolbox Trio, mesma página de Block Move).
A pasta reservada `cogitado-boxers-apprentice-rat/` foi
renomeada para `stairs/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública
(educacional, contar degraus), com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 escadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada anuncia **DEGRAUS: N** e mostra a escada
  diagonal com a porta no topo, com uma pausa para contar os
  degraus. Depois, o escalador **sobe K degraus um a um**.
- Pergunta 1: **SUBIU?** Pergunta 2: **FALTAM?** As respostas
  vão em **quatro cartões numéricos** — um deles é a troca
  subiu/faltam, de isca. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** 5 a 9 degraus, 30 s por pergunta.
  **Normal:** 8 a 14, 25 s. **Difícil:** 12 a 20, 20 s.
- Acertar vale **25 + 10 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta (“SUBIU 4”, “FALTAM 3”).
- O **pássaro** ronda o topo e o **gato** cruza o patamar de
  tempos em tempos (aviso “GATO VEM!”); se chegar ao fim
  antes da sua resposta, rouba **5 s** do relógio.
- **Cota:** 6 escadas (pares certos, padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, escadas/cota e vidas, o total de
  degraus e o tempo com a pergunta (`9S SUBIU?`).

## Adaptações declaradas

- Do título e da descrição pública vêm o tema educacional de
  contar degraus. A escada diagonal com porta no topo, a
  pausa para contar, a subida um a um e as duas perguntas em
  ordem — quantos subiu, quantos faltam — são a encenação
  desta conversão.
- As respostas vão em quatro cartões numéricos, com a troca
  subiu/faltam como isca e vizinhos como distrações.
- O pássaro, o gato que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stairs.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stairs.wav` / `stairs.cas` | `stairs-basic.wav` / `stairs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stairs-mono.wav` / `stairs-mono.cas` | `stairs-mono-basic.wav` / `stairs-mono-basic.cas` |
| SG6 em blocos | `stairs-sg6.wav` / `stairs-sg6.cas` | `stairs-sg6-basic.wav` / `stairs-sg6-basic.cas` |

Na CG6, fundo verde, degraus amarelos com piso vermelho,
escalador e pássaro vermelhos, porta azul. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `stairs` | `$3BAB` |
| `stairs-basic` | `$3D89` |
| `stairs-mono` | `$3B49` |
| `stairs-mono-basic` | `$3D27` |
| `stairs-sg6` | `$3879` |
| `stairs-sg6-basic` | `$3A57` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere total/subiu/faltam, a porta e
  o escalador na grade, espera o gato cruzar e roubar tempo,
  acerta as duas perguntas, erra de propósito, fecha a cota
  de 6 escadas pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
