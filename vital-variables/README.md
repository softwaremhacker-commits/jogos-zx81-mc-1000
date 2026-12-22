# Vital Variables — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 397 da frente ZX 81 - MC 1000. As caixas com
nome do capítulo guardam valores com LET — e o jogador
segue a ordem das atribuições para dizer o valor final
entre quatro cartões antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farrier and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Vital Variables**, capítulo 8 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **22–25**;
- o corpo da edição confere a mecânica: **LET** define a
  variável como uma caixa com nome e um valor dentro
  (`LET X=5`; depois `LET X=999` joga fora o conteúdo e
  guarda o novo — é por mudar que se chama variável);
  nomes começam com letra e misturam letras e números;
  à direita do `=` vai um número (`LET B=75`), uma
  expressão com números (`LET C=23*45`), uma expressão
  com outras variáveis já definidas (`LET A=C`) ou com
  ela mesma (`LET B=B+10`, `LET A=A*X` — não é equação:
  tira o conteúdo da caixa, calcula e guarda de volta);
  o exemplo do círculo faz `R=5`, `D=2*R`, `C=3.14*D` e
  `A=R**2*3.14`; exercícios de câmbio e paraquedas
  fecham o capítulo.

Anti-duplicado: slug `vital-variables`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres (*The Vital
Message*, de outro livro, é jogo distinto já convertido;
*Rock Scissors Paper* e *Number Guess* do mesmo período
foram descartados por colidirem com *Scissors Paper
Rock* e *Guess the Number*). As irmãs da 397 reivindicam
em paralelo outros títulos (`very-logical`,
`son-of-graphics`), sem colisão com este. A pasta
reservada `cogitado-farrier-rat/` foi renomeada para
`vital-variables/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo: **cópia e soma** (`A=n B=A+k`, quanto vale B?),
  **troca com C** (`A=n B=m C=A`, depois `A=B B=C`,
  quanto vale A?), **acumula** (`A=A+k` duas vezes),
  **dobra e tira** (`A=A*2`, depois `A=A-k`), **produto**
  (`C=A*B`), **círculo** (`R=n D=2*R`, quanto vale D?) e
  **ele mesmo** (`B=A+A`, depois `B=B-k`). A tela mostra
  o tema e as atribuições em ordem.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** A–D em 2×2; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e mostra
  o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s (no difícil os valores iniciais crescem).
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas produto e
  círculo. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é sobre o LET do ZX81 BASIC; virou
  partida solo curta: quiz de 4 cartões girando pelos 7
  temas, valores inteiros sorteados por rodada,
  distratores vizinhos do valor certo, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente. Do original vêm a caixa com nome, a troca de
  conteúdo, a expressão com outra variável, o `B=B+10`/
  `A=A*X` que guarda de volta e o `D=2*R` do círculo. A
  troca com C é a aplicação clássica dessas regras; a
  circunferência e a área com 3.14 ficaram fora para os
  cartões serem inteiros exatos.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/vital-variables.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `vital-variables.wav` / `vital-variables.cas` | `vital-variables-basic.wav` / `vital-variables-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `vital-variables-mono.wav` / `vital-variables-mono.cas` | `vital-variables-mono-basic.wav` / `vital-variables-mono-basic.cas` |
| SG6 em blocos | `vital-variables-sg6.wav` / `vital-variables-sg6.cas` | `vital-variables-sg6-basic.wav` / `vital-variables-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tema,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `vital-variables` | `$3183` |
| `vital-variables-basic` | `$3361` |
| `vital-variables-mono` | `$31A6` |
| `vital-variables-mono-basic` | `$3384` |
| `vital-variables-sg6` | `$32AF` |
| `vital-variables-sg6-basic` | `$348D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e parâmetros, confere a resposta recalculando as
  atribuições do tema, move o cursor 2×2 nos quatro
  sentidos, confirma o cartão certo até fechar a cota de
  6 pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
