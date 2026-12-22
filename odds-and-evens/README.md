# Odds and Evens — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 306 da frente ZX 81 - MC 1000. Separe os números
ímpares dos pares: a coluna de origem traz de 1 a 9, os
ímpares vão para a coluna 2, os pares para a coluna 3, e
duas colunas de apoio dão o espaço de manobra — sem pôr
maior sobre menor, nem par sobre ímpar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Groom”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Odds & Evens**, de **B. Mcintosh**;
- revista ***Sinclair User***, edição nº 6, de
  **setembro de 1982**, página **29**;
- o corpo da edição confere a mecânica: o jogador recebe uma
  coluna de números de 1 a 9 e deve separar os ímpares e os
  pares, em ordem de valor, numa segunda e numa terceira
  colunas, com duas outras colunas para manobrar; os
  movimentos são digitados como coluna de origem e coluna de
  destino; o computador conta os movimentos e informa o
  placar no fim; um número maior não pode ser posto sobre um
  menor, um par não pode ser posto sobre um ímpar e
  vice-versa, e um número que saiu da primeira coluna não
  pode voltar a ela.

Anti-duplicado: slug `odds-and-evens`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e com `&` — livres.
Candidatos descartados: Pipeline (o corpo da edição de maio
de 1983 da *Sinclair Programs* prova que é de Spectrum),
Helicopter Landing (ZX80) e Old Forty-Niner (Forty Niner já
convertido na sequência 10). A pasta reservada
`the-horse-and-the-groom/` foi renomeada para
`odds-and-evens/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 puzzles), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** (ou **A/Z**) move o cursor entre as 5 colunas e
  **M** (ou fogo) pega o número do topo e solta na coluna do
  cursor. No joystick 1, as direções e o fogo fazem o mesmo.
  A linha de mensagem mostra a coluna (`COL 2 IMPARES`) ou o
  número segurado (`SEGURA 7 COL 3`).
- **Colunas:** 1 é a origem (começa com 1 no topo até 9 na
  base), 2 recebe só os **ímpares**, 3 só os **pares** e
  4/5 são o **apoio**. Só o topo de cada coluna se move.
- **Regras do original:** maior não pode ser posto sobre
  menor; par só sobre par e ímpar só sobre ímpar; número que
  saiu da coluna 1 não volta a ela. Soltar de volta na coluna
  de onde pegou cancela, sem contar movimento. Jogada ilegal
  apita e não conta.
- **Níveis:** fácil separa de 1 a 7 com limite de 50
  movimentos, normal de 1 a 9 com limite de 90 e difícil de
  1 a 9 com limite de 60. O ótimo conferido é de 23
  movimentos (1–7) e 49 movimentos (1–9). Estourar o limite
  custa uma vida.
- **Pontos:** 5 por movimento, 500 por puzzle resolvido mais
  10 por movimento economizado do limite.
- **Cota:** 2 puzzles (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, puzzles/cota e vidas; as linhas de
  informação mostram movimentos/limite (`MOV 11/50`) e quantos
  números já estão nos ímpares, pares e apoios.

## Adaptações declaradas

- No original, digitam-se a coluna de origem e a de destino;
  aqui o cursor **O/P** escolhe a coluna e **M** pega e solta
  o topo, com cancelamento ao soltar de volta na coluna de
  onde pegou.
- As colunas 2 e 3 só aceitam a própria paridade, como pede
  a separação do original; níveis com limite de movimentos,
  cota de 2/3 puzzles, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm a coluna de 1 a 9, as colunas de ímpares, pares e apoio,
  as três proibições e a contagem de movimentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/odds-and-evens.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `odds-and-evens.wav` / `odds-and-evens.cas` | `odds-and-evens-basic.wav` / `odds-and-evens-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `odds-and-evens-mono.wav` / `odds-and-evens-mono.cas` | `odds-and-evens-mono-basic.wav` / `odds-and-evens-mono-basic.cas` |
| SG6 em blocos | `odds-and-evens-sg6.wav` / `odds-and-evens-sg6.cas` | `odds-and-evens-sg6-basic.wav` / `odds-and-evens-sg6-basic.cas` |

Na CG6, fundo azul, fichas ímpares vermelhas e pares verdes
com dígitos amarelos, guias das colunas verdes e cursor
amarelo. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos e o dígito vazado em 3×3 na ficha colorida.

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
| `odds-and-evens` | `$31C0` |
| `odds-and-evens-basic` | `$339E` |
| `odds-and-evens-mono` | `$31A7` |
| `odds-and-evens-mono-basic` | `$3385` |
| `odds-and-evens-sg6` | `$326D` |
| `odds-and-evens-sg6-basic` | `$344B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as
  pilhas e resolve o puzzle por busca em largura (BFS)
  respeitando as regras — fecha a cota de 2 puzzles pelo
  teclado e um puzzle de 1 a 9 pelo joystick 1, além de
  pegar de coluna vazia, cancelamento, ímpar na coluna dos
  pares, paridade errada, maior sobre menor, pausa, cota 3 e
  derrota por limite de movimentos:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
