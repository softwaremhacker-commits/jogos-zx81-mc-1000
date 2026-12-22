# Equation Solver — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 364 da frente ZX 81 - MC 1000. Uma equação cai
no quadro de giz e você precisa achar o valor de X entre
quatro cartões, antes que o apagador voador roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pig and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Equation Solver**, type-in educacional ZX81 de
  **John Norbury** em ***ZX Computing***,
  **agosto/setembro de 1983**, **p. 94** — no sumário de
  type-ins da revista consta como educacional, ZX81, BASIC
  (E/1/B): é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `equation-solver`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Equations
of Motion**, **Cubic Equations** e **Quadratic Equations**,
já convertidos, são outros títulos, de outras fontes e
outras mecânicas; **The Fireman** e **Four in a Row** foram
descartados por colisão de título com títulos já
convertidos. A pasta reservada `cogitado-pig-mouse/` foi
renomeada para `equation-solver/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra uma **equação** no quadro, com o giz
  andando sobre ele e **quatro cartões** com valores de X:
  o certo, os vizinhos **X+1** e **X−1** e o **erro clássico
  de sinal** (trocar o sinal ao passar a constante de lado;
  com parênteses, esquecer de dividir), com ajuste
  anti-colisão. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** **AX+B=C** (A de 2 a 6, X de 2 a 9), 40 s
  por equação, com a dica do primeiro passo (“DICA AX=…”).
  **Normal:** **AX−B=C** ou **A(X+B)=C**, 30 s, também com
  dica do primeiro passo. **Difícil:** **AX+B=DX+E** (X dos
  dois lados), 25 s, sem dica.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  X certo (“ERA X=…”).
- O **apagador voador** cruza o topo de tempos em tempos
  (aviso “APAGADOR VOA!”); se atravessar antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a dica
  (“DICA 4X=20”) e o tempo com os acertos
  (`TEMPO 19 OK 0`).

## Adaptações declaradas

- Do original vêm o título e o resolvedor de equações. O
  type-in educacional virou jogo: o quadro de giz com giz
  andando, os quatro cartões (erradas geradas dos vizinhos e
  do erro clássico de sinal), os três níveis de forma de
  equação e dicas, o apagador voador que rouba tempo, o
  relógio por equação, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/equation-solver.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `equation-solver.wav` / `equation-solver.cas` | `equation-solver-basic.wav` / `equation-solver-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `equation-solver-mono.wav` / `equation-solver-mono.cas` | `equation-solver-mono-basic.wav` / `equation-solver-mono-basic.cas` |
| SG6 em blocos | `equation-solver-sg6.wav` / `equation-solver-sg6.cas` | `equation-solver-sg6-basic.wav` / `equation-solver-sg6-basic.cas` |

Na CG6, quadro verde, giz, equação e cartões amarelos,
moldura e cursor vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `equation-solver` | `$3691` |
| `equation-solver-basic` | `$386F` |
| `equation-solver-mono` | `$361D` |
| `equation-solver-mono-basic` | `$37FB` |
| `equation-solver-sg6` | `$35EB` |
| `equation-solver-sg6-basic` | `$37C9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo e coeficiente/constante da equação,
  espera o apagador cruzar e roubar tempo, acerta e erra de
  propósito, fecha a cota de 6 acertos pelo teclado, deixa o
  tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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
