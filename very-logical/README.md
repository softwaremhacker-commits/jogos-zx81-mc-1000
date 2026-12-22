# Very Logical — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 397 da frente ZX 81 - MC 1000. O tanque de água
do capítulo tem quatro torneiras e um alarme ligado por
AND/OR — o jogador escolhe, entre quatro combinações de
torneiras abertas/fechadas, a que toca o alarme ou a que
segura a água, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Whitesmith
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Very Logical**, capítulo 27 de **Robin Norman**, no
  livro **ZX81 BASIC Book** (Newnes, **1982**), páginas
  **95–98**;
- o corpo da edição confere a mecânica: um tanque de água
  com quatro torneiras **A$**, **B$**, **Y$** e **Z$**
  (**O** = aberta, **S** = fechada); o alarme (“DING DONG /
  WATER RUNNING OUT”) toca se **A$ ou B$** estiver aberta,
  ou se **Y$ e Z$** estiverem ambas abertas — primeiro em
  duas linhas, depois numa linha só com **OR** e **AND**;
  **AND tem prioridade sobre OR**, parênteses mudam ou
  enfatizam a prioridade, e o **NOT** existe mas é
  dispensável (NOT A=B equivale a A<>B). O exercício 27.1
  troca o encanamento pelo tanque “mark 2”, de três
  torneiras, com a linha **A AND (B OR C)**.

Anti-duplicado: slug `very-logical`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres (o único
“logical” anterior é *Ecological Chain*, outro jogo, e
*The Vital Message* não colide). Candidatos do mesmo
livro já convertidos e descartados: *Strictly
Functional*, *Magic Roundabout*, *A Chancy Business*,
*Change Speed, Stop and Pause*, *Gone Out, Bizzy, Back
Soon* e os 14 programas do Apêndice 3. As irmãs da 397
reivindicaram em paralelo `son-of-graphics` e
`vital-variables`, sem colisão com este. A pasta
reservada `cogitado-whitesmith-rat/` foi renomeada para
`very-logical/` só após confirmar que o destino não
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
- Cada rodada gira por um dos **7 encanamentos** do
  capítulo, em ciclo: **tanque clássico** (alarme se A ou
  B aberta, ou Y e Z ambas abertas), **mark 2** (A e
  (B ou C), três torneiras), **prioridade** (A ou B e C
  ou D, com AND vencendo OR), **parênteses**
  ((A ou B) e (C ou D)), **NOT** (não A e (B ou C)),
  **todas AND** (só toca com as quatro abertas) e
  **qualquer OR** (só segura com as quatro fechadas).
  A tela mostra o encanamento, a expressão e a pergunta:
  **TOCA O ALARME?** ou **SEGURA A AGUA?**
- Os **4 cartões** mostram combinações **O** (aberta) /
  **S** (fechada) na ordem das torneiras indicada
  (`ORDEM A B Y Z`); só um cartão satisfaz a pergunta.
  **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os cartões; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  combinação certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos encanamentos
  de prioridade, parênteses e NOT. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina AND/OR/NOT com o programa
  do tanque; virou partida solo curta: quiz de 4 cartões
  de combinações O/S girando pelos 7 encanamentos (o
  clássico e o mark 2 são do capítulo; prioridade,
  parênteses e NOT isolam as regras que ele explica;
  todas-AND e qualquer-OR são os extremos), com a
  pergunta alternando entre tocar o alarme e segurar a
  água, distratores que fazem o contrário do pedido,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm as
  quatro torneiras A/B/Y/Z com O/S, a regra do alarme, a
  prioridade do AND, os parênteses, o NOT e o mark 2.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; na tela, `A/B` lê-se “A ou B”, `B/C` lê-se
  “(B ou C)” e o `-` marca a torneira ausente nos
  encanamentos de três torneiras.

## Versões e fitas

O mesmo fonte C (`src/very-logical.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `very-logical.wav` / `very-logical.cas` | `very-logical-basic.wav` / `very-logical-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `very-logical-mono.wav` / `very-logical-mono.cas` | `very-logical-mono-basic.wav` / `very-logical-mono-basic.cas` |
| SG6 em blocos | `very-logical-sg6.wav` / `very-logical-sg6.cas` | `very-logical-sg6-basic.wav` / `very-logical-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (encanamento, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `very-logical` | `$33C5` |
| `very-logical-basic` | `$35A3` |
| `very-logical-mono` | `$33FD` |
| `very-logical-mono-basic` | `$35DB` |
| `very-logical-sg6` | `$34F1` |
| `very-logical-sg6-basic` | `$36CF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tipo, pedido, resposta e cartões, confere o alarme
  recalculando a regra do encanamento (cartão certo
  satisfaz a pergunta e os três distratores fazem o
  contrário), move o cursor nos quatro sentidos, confirma
  o cartão certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte, pausa, cota
  10 e derrota por erros:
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
