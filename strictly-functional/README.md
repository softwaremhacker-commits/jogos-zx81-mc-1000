# Strictly Functional — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 396 da frente ZX 81 - MC 1000. A máquina de
funções do capítulo pede um valor exato — raiz, parte
inteira, sinal, arredondamento, parte decimal ou trig —
e o jogador escolhe entre quatro cartões antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Silversmith
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Strictly Functional**, capítulo 11 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **32–35**;
- o corpo da edição confere a mecânica: a função opera
  sobre o argumento que a segue; **SQR** é a raiz quadrada
  (exemplos SQR 81, SQR 2, SQR (A*9)); as funções trig
  **SIN/COS/TAN** pedem ângulo em radianos (PI radianos =
  180 graus; a tabela do capítulo dá, para 60 graus,
  SIN 0.866, COS 0.5 e TAN 1.732, e ASN devolve o ângulo);
  o “machado” **INT/ABS/SGN** vem com tabela (3.14: INT 3,
  ABS 3.14, SGN 1; 0.14: INT 0; 0: tudo 0; -3: INT -3,
  ABS 3, SGN -1; -3.14: INT -4, ABS 3.14, SGN -1), com o
  INT cortando para o inteiro menor que o número; a parte
  decimal é exercício (não há função pronta para ela) e o
  arredondamento é **INT(N+0.5)** (7.01 vira 7, 7.5 e 7.99
  viram 8), também para uma casa decimal multiplicando
  por 10 antes.

Anti-duplicado: slug `strictly-functional`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres. Candidatos
do mesmo livro já convertidos e descartados: *Magic
Roundabout*, *A Chancy Business*, *Change Speed, Stop
and Pause* e os 14 programas do Apêndice 3. As irmãs da
396 reivindicam em paralelo outros títulos (uma delas,
`number-crunching`), sem colisão com este. A pasta
reservada `cogitado-silversmith-rat/` foi renomeada para
`strictly-functional/` só após confirmar que o destino
não existia.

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
  ciclo: **SQR** de quadrado exato, **INT** (corta para
  baixo, inclusive com negativos: INT -3.14 = -4), **ABS**
  (tira o sinal), **SGN** (só o sinal: -1, 0 ou 1),
  **arredondamento** INT(N+0.5), **parte decimal** e
  **trig** SIN/COS/TAN de ângulo conhecido (0, 30, 45, 60
  ou 90 graus, valores da tabela do capítulo). A tela
  mostra o tema, a expressão (ex.: `SIN 60G = ?`) e uma
  dica curta.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** A–D em 2×2; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e mostra
  o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s (no difícil a raiz vai a quadrados maiores).
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas SQR e
  trig. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é sobre as funções do ZX81 BASIC;
  virou partida solo curta: quiz de 4 cartões girando
  pelos 7 temas, valores sorteados por rodada (raízes
  exatas, decimais com duas casas, ângulos conhecidos em
  graus em vez de radianos, como na tabela do capítulo),
  distratores vizinhos do valor certo, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o SQR, a tabela INT/ABS/SGN com
  o corte para baixo do INT, o arredondamento INT(N+0.5),
  a parte decimal como exercício e os valores trig de
  60 graus do capítulo.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; na tela, `ARRED` e `DECIM` abreviam
  arredondamento e parte decimal, e o `G` após o ângulo
  marca graus.

## Versões e fitas

O mesmo fonte C (`src/strictly-functional.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `strictly-functional.wav` / `strictly-functional.cas` | `strictly-functional-basic.wav` / `strictly-functional-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `strictly-functional-mono.wav` / `strictly-functional-mono.cas` | `strictly-functional-mono-basic.wav` / `strictly-functional-mono-basic.cas` |
| SG6 em blocos | `strictly-functional-sg6.wav` / `strictly-functional-sg6.cas` | `strictly-functional-sg6-basic.wav` / `strictly-functional-sg6-basic.cas` |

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
| `strictly-functional` | `$3482` |
| `strictly-functional-basic` | `$3660` |
| `strictly-functional-mono` | `$34A5` |
| `strictly-functional-mono-basic` | `$3683` |
| `strictly-functional-sg6` | `$35AE` |
| `strictly-functional-sg6-basic` | `$378C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema, argumento, resposta e cartões, confere a resposta
  recalculando a função do tema, move o cursor 2×2 nos
  quatro sentidos, confirma o cartão certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota por erros:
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
