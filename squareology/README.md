# Squareology — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 339 da frente ZX 81 - MC 1000. Ligue os pontos
vizinhos e feche quadrados contra o computador: quem fecha
o quarto lado marca o quadrado e joga de novo — mas não
entregue o quarto lado ao PC.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Squareology**, de **J. A. Enness** (Poole, Dorset),
  type-in para **ZX81 16K**;
- revista ***ZX Computing***, número 1, edição de
  **verão de 1982**, páginas **124–126**;
- o corpo da edição confere: o programa sai na seção de
  programas de 16K e joga o clássico de ligar pontos de
  uma matriz fechando quadrados contra o computador;
  quem completa um quadrado o marca para si (**+** você,
  **−** o computador) e ganha uma segunda jogada, com
  padrões iniciais de 1 a 9 ou mistério (A–Z) e entrada
  da jogada por letra e número da posição.

Anti-duplicado: slug `squareology`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
da mesma edição descartados: **Tourist Trap** (pp. 38–41)
e **One Armed Bandit** (pp. 56–57) são programas de ZX80
no corpo da edição, embora livres no sumário, e
**Micromouse** (p. 49) colide com o `micro-mouse` já
convertido. A pasta reservada `cogitado-wolf-cat/` foi
renomeada para `squareology/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 quadrados seus), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe
  o controle, sem misturar.
- O tabuleiro é uma matriz de pontos. **O/P** anda o
  cursor piscante pelas arestas, **A/Z** salta uma fileira
  de arestas e **M** (ou fogo) risca a aresta escolhida,
  ligando dois pontos vizinhos. No joystick 1, as direções
  e o fogo fazem o mesmo. Aresta já riscada não joga.
- Fechar um quadrado marca o interior como seu e você
  **joga de novo**; o computador faz o mesmo quando fecha
  um dele. Cada quadrado seu vale **50 pontos**; cada um
  do PC tira **20**. Vencer o tabuleiro rende **100** e
  empatar, **30**; perder o tabuleiro custa uma vida.
- Cada tabuleiro começa com um **padrão inicial** (1–9)
  de arestas já riscadas, como os padrões do original,
  sem nenhum quadrado fechado de saída.
- **Nível (A):** fácil tem tabuleiro **4×3** (12
  quadrados), **90 s** por jogada e computador falho, que
  às vezes não vê o quadrado para fechar e joga ao acaso;
  normal, **5×3** (15), **60 s** e computador que fecha e
  evita entregar o quarto lado; difícil, **5×4** (20),
  **30 s** e o mesmo computador esperto. Tempo de jogada
  esgotado perde uma vida.
- **Cota:** 12 quadrados seus (padrão) ou 20, somados
  entre tabuleiros. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadrados/cota e vidas; as
  linhas de informação mostram o padrão e o andamento do
  tabuleiro (`T89 VOCE 2 PC 0`).

## Adaptações declaradas

- A entrada por letra e número do original virou cursor
  nas arestas (O/P/A/Z, M ou fogo), com avanço automático
  para a próxima aresta livre após cada jogada.
- Os padrões 1–9/mistério A–Z viraram um padrão inicial
  sorteado de arestas simétricas já riscadas (4 no fácil,
  6 no normal, 8 no difícil), sem fechar quadrado.
- Tabuleiros 4×3/5×3/5×4 por nível, força do computador,
  tempo por jogada, cota de 12/20 quadrados, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm ligar pontos
  fechando quadrados, a marca +/−, a jogada extra ao
  fechar e o padrão inicial.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/squareology.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `squareology.wav` / `squareology.cas` | `squareology-basic.wav` / `squareology-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `squareology-mono.wav` / `squareology-mono.cas` | `squareology-mono-basic.wav` / `squareology-mono-basic.cas` |
| SG6 em blocos | `squareology-sg6.wav` / `squareology-sg6.cas` | `squareology-sg6-basic.wav` / `squareology-sg6-basic.cas` |

Na CG6, fundo azul, pontos e arestas amarelos, quadrados
seus amarelos, os do PC vermelhos e textos amarelos e
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `squareology` | `$3B88` |
| `squareology-basic` | `$3D66` |
| `squareology-mono` | `$3B57` |
| `squareology-mono-basic` | `$3D35` |
| `squareology-sg6` | `$3BDF` |
| `squareology-sg6-basic` | `$3DBD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as arestas, fecha quadrados e evita entregar o quarto
  lado — cumpre a cota de 12 quadrados pelo teclado e
  risca aresta pelo joystick 1, além de aresta ocupada,
  metade da cota com vida extra, pausa, cota 20, tempo
  esgotado no difícil e derrota por tempos esgotados:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
