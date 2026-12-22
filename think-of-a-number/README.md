# Think of a Number — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 332 da frente ZX 81 - MC 1000. Pense num número:
ele vira a soma de um quadrado mágico 4×4, e você completa
as células ocultas para fechar linhas, colunas e diagonais
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Think of a Number**, de **Cecil K. Johnson**, type-in
  **ZX81/TS1000** na coluna **Just for Fun** da revista
  ***SYNC***, **vol. 4, nº 1, janeiro/fevereiro de 1984**,
  páginas **17–21** (item logo após “If Betsy Ross Had Had a
  ZX81…”);
- o corpo da edição confere a mecânica: é um truque
  matemático — o jogador pensa um número, digita-o e o
  programa mostra um quadrado mágico 4×4 feito para esse
  número, em que linhas, colunas, diagonais, os quatro
  cantos e os quatro do centro somam todos o número pensado.

Anti-duplicado: slug `think-of-a-number`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados no caminho: Fire Brigade do sumário de Sinclair
Programs (jul/ago 1982, p. 28) é no corpo Fire Escape, já
convertido; Cover the Box (p. 42) é o Shut the Box, já
convertido; Alphabet Sort (set/out 1982, p. 46) é no corpo
Alphabetical Sorting, já convertido; Ol' Faithful é programa
de ZX80; Clearance, Amaze, Hurkle e Pattern Maker da mesma
edição são de Spectrum, apesar do sumário. A pasta reservada
`cogitado-horse-fox/` foi renomeada para
`think-of-a-number/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 quadrados), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- O computador “pensa” a **soma** e mostra o quadrado 4×4
  com algumas células **ocultas** (em vermelho na CG6). Os
  valores são 16 números seguidos embaralhados de forma
  mágica: cada linha, coluna e diagonal soma o mesmo total,
  mostrado no topo (`SOMA 82 T54`).
- **O/P** escolhe a célula oculta (moldura), **A/Z** soma ou
  tira 1 do palpite e **M** (ou fogo) **confere** o quadrado
  inteiro. No joystick 1, esquerda/direita escolhem a célula,
  cima/baixo ajustam e o fogo confere. A linha de mensagem
  mostra a célula e o palpite (`CEL 4 VALE 25`).
- **Níveis (A):** fácil esconde 3 células com 90 segundos;
  normal esconde 4 com 60 segundos; difícil esconde 5 com
  45 segundos e somas maiores.
- Conferência errada custa 10 pontos; **3 conferências
  erradas** no mesmo quadrado, ou o **tempo esgotado**,
  custam uma vida. Fechar o quadrado vale 100 pontos, mais
  2 por segundo restante e 50 por nível acima do fácil.
- **Cota:** 6 quadrados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadrados/cota e vidas; as linhas
  de informação mostram soma e tempo (`SOMA 82 T54`) e o
  quadrado atual com o número de ocultas (`Q1 OCULTAS 4`).

## Adaptações declaradas

- No original o jogador digita o número pensado e só admira
  o quadrado pronto; aqui o computador pensa a soma, esconde
  células e o jogador completa os valores — é o jogo de
  dedução derivado do truque, com níveis, tempo, vidas,
  pontos, cota e bônus do padrão da frente para partida solo
  curta. Do original vêm o quadrado mágico 4×4, a soma igual
  em linhas/colunas/diagonais e a ideia do número pensado.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/think-of-a-number.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `think-of-a-number.wav` / `think-of-a-number.cas` | `think-of-a-number-basic.wav` / `think-of-a-number-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `think-of-a-number-mono.wav` / `think-of-a-number-mono.cas` | `think-of-a-number-mono-basic.wav` / `think-of-a-number-mono-basic.cas` |
| SG6 em blocos | `think-of-a-number-sg6.wav` / `think-of-a-number-sg6.cas` | `think-of-a-number-sg6-basic.wav` / `think-of-a-number-sg6-basic.cas` |

Na CG6, fundo azul, células verdes, números conhecidos
amarelos e palpites ocultos vermelhos, com moldura amarela
na célula escolhida. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos e os dígitos das
células em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do quadrado
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `think-of-a-number` | `$2F9B` |
| `think-of-a-number-basic` | `$3179` |
| `think-of-a-number-mono` | `$2FBB` |
| `think-of-a-number-mono-basic` | `$3199` |
| `think-of-a-number-sg6` | `$306B` |
| `think-of-a-number-sg6-basic` | `$3249` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  palpites e soluções, ajusta cada célula oculta com A/Z (ou
  joystick) e confere com M/fogo — fecha a cota de 6
  quadrados pelo teclado e um quadrado difícil pelo joystick
  1, além de soma/linhas/colunas/diagonal conferidos na
  grade, conferências erradas, pausa, cota 10 e derrota por
  3 erros repetidos:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
