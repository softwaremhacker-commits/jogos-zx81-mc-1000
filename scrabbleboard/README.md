# Scrabbleboard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 353 da frente ZX 81 - MC 1000. O tabuleiro de
palavras: falta uma letra da palavra no centro e você
escolhe a ficha certa entre quatro, com casa prêmio,
suporte de peças e a peça ladra cruzando o topo para
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Scrabbleboard**, type-in para **ZX81**;
- publicado na ***ZX Computing*** de **dezembro de
  1985/janeiro de 1986**, **p. 106** — o sumário da edição
  lista “Scrabbleboard … 106 — Puzzle time for ZX81 owners”
  (autor não consta no sumário);
- é título distinto do **Scrabble** já convertido na
  sequência 117 (grade 9×9 contra a CPU), e o **Painters**
  da mesma edição também já foi convertido.

Anti-duplicado: slug `scrabbleboard`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
a variante com hífen (`scrabble-board`) — livres. A pasta
reservada `cogitado-hare-cat/` foi renomeada para
`scrabbleboard/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **palavra com uma letra faltando** aparece no centro
  do tabuleiro xadrez (`PALAVRA C?SA`), com quatro fichas
  de letra embaixo. No teclado, as teclas **1–4** escolhem
  direto, ou **O/P** e **A/Z** movem o cursor e **M**
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo pelo cursor.
- **Nível fácil:** palavras de 4 letras, 15 s por palavra.
  **Normal:** 5 letras, 12 s. **Difícil:** 6 letras, 9 s.
  As palavras são em português, sem acentos, e a letra que
  falta muda de posição a cada rodada.
- A **casa prêmio** vale **×1, ×2 ou ×3** em ciclo a cada
  palavra (os cantos do tabuleiro acendem). Acertar vale
  **20 + valor da letra × 10 × prêmio + segundos
  restantes** — vogais valem 1, letras raras como Q, X e Z
  valem 6. Errar ou deixar o tempo acabar custa uma vida
  e mostra a letra certa (“ERA LETRA A”).
- A **peça ladra** cruza o topo de tempos em tempos
  (aviso “LADRA VEM!”); se atravessar antes da sua
  resposta, rouba **2 s** do relógio. A peça brilhante
  passeia pelo topo e a trilha guarda as últimas
  respostas.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, a
  palavra da vez, o prêmio e o tempo (`PREMIO X1 6S`).

## Adaptações declaradas

- Do título e da descrição pública vêm o tabuleiro de
  palavras como quebra-cabeça para ZX81; a mecânica de
  completar a palavra escolhendo a ficha é recriação,
  sem copiar listagem, arte ou código.
- São acréscimos do padrão da frente: palavras em pt-BR
  por nível, fichas com cursor além das teclas diretas,
  casa prêmio em ciclo, valor por letra, suporte de
  peças, peça ladra que rouba tempo, relógio por palavra,
  pontos, vidas, cota e bônus.
- Controles do MC-1000 (teclas 1–4 ou O/P/A/Z + M, ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/scrabbleboard.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `scrabbleboard.wav` / `scrabbleboard.cas` | `scrabbleboard-basic.wav` / `scrabbleboard-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `scrabbleboard-mono.wav` / `scrabbleboard-mono.cas` | `scrabbleboard-mono-basic.wav` / `scrabbleboard-mono-basic.cas` |
| SG6 em blocos | `scrabbleboard-sg6.wav` / `scrabbleboard-sg6.cas` | `scrabbleboard-sg6-basic.wav` / `scrabbleboard-sg6-basic.cas` |

Na CG6, fundo azul, peças amarelas, casa prêmio vermelha
e casas do tabuleiro verdes e vermelhas. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `scrabbleboard` | `$37A0` |
| `scrabbleboard-basic` | `$397E` |
| `scrabbleboard-mono` | `$372F` |
| `scrabbleboard-mono-basic` | `$390D` |
| `scrabbleboard-sg6` | `$3735` |
| `scrabbleboard-sg6-basic` | `$3913` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/ficha certa, espera a peça ladra cruzar e roubar
  tempo, acerta e erra de propósito, responde pela tecla
  direta, fecha a cota de 6 palavras pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 10, nível difícil
  (palavra de 6 letras) e derrota pelo joystick 1:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
