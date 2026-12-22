# Maths Demonstration — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 391 da frente ZX 81 - MC 1000. A
**demonstração de conta** do programa original vira
partida: a tela mostra três números **A, B e C** e a
fórmula da vez — **K = A×B/C** ou, nos níveis mais altos,
**K = (A+C)/(B+C-A)** (na tela, “K=SOMA/DIF”, pois a fonte
de blocos não tem parênteses) — e o jogador escolhe, entre
**quatro cartões**, o **valor exato de K** antes que o
tempo acabe. A divisão é sempre exata.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Spinner and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Maths Demonstration**, programa do livro **Making the
  Most of Your ZX81**, de Tim Hartnell (Reston, **1981**),
  páginas **22–23**, na seção “Number Crunching” (sumário,
  p. 22);
- o corpo da edição confere a mecânica: o programa pede
  três números A, B e C e mostra “A multiplicado por B,
  dividido por C”, isto é, K = A×B/C, apresentando logo em
  seguida a variante K = (A+C)/(B+C-A).

Anti-duplicado: slug `maths-demonstration`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`math-demonstration`, `maths-demo`, `math-demo` e
`mathsdemonstration` (sem ocorrência como jogo convertido)
e os vizinhos `baby-maths`, `junior-maths`, `monster-maths`
e `mathspeed` — são outros programas; as páginas 22–23
desse livro estavam livres para este título. A pasta
reservada `cogitado-spinner-rat/` foi renomeada para
`maths-demonstration/` só após confirmar que o destino não
existia; uma irmã da sequência 391 reivindicou em paralelo
`number-juggle`, programa distinto da mesma seção do livro,
sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“A … B … C …”**, a fórmula da vez
  (“K=A X B/C” ou “K=SOMA/DIF”, isto é, A+C sobre B+C-A), a
  conta com os números substituídos e **quatro cartões**
  em grade 2×2 com valores de K e o cursor “>” no cartão
  escolhido. Os três distratores são K±1, K±2 e K±10 —
  sempre os quatro distintos e positivos, para haver uma
  só resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma conta nova.
  Erro ou tempo esgotado mostra “ERA OUTRO K!”, zera a
  sequência e custa **uma vida**.
- **Nível (A):** no fácil, só K=A×B/C com números pequenos
  e 20 segundos; no normal, números médios, as duas
  fórmulas sorteadas e 15 segundos; no difícil, números
  maiores, a fórmula soma/diferença na maioria das contas
  e 10 segundos.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da pergunta, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era uma demonstração sem jogador: ele pedia
  A, B e C digitados e imprimia o resultado da conta. Os
  números sorteados com divisão exata garantida, escolher
  o K exato entre quatro cartões, os distratores K±1/±2/±10,
  a entrada da fórmula variante por nível, o tempo por
  pergunta, as vidas, a cota de 6/10 acertos, os pontos e
  os bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm os três números A, B e C e as
  duas fórmulas de K.
- Na SG6 a tela vai em blocos, com conta, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/maths-demonstration.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maths-demonstration.wav` / `maths-demonstration.cas` | `maths-demonstration-basic.wav` / `maths-demonstration-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maths-demonstration-mono.wav` / `maths-demonstration-mono.cas` | `maths-demonstration-mono-basic.wav` / `maths-demonstration-mono-basic.cas` |
| SG6 em blocos | `maths-demonstration-sg6.wav` / `maths-demonstration-sg6.cas` | `maths-demonstration-sg6-basic.wav` / `maths-demonstration-sg6-basic.cas` |

Na CG6, fundo azul com conta e cartões amarelos e os
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (conta,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `maths-demonstration` | `$3050` |
| `maths-demonstration-basic` | `$322E` |
| `maths-demonstration-mono` | `$3079` |
| `maths-demonstration-mono-basic` | `$3257` |
| `maths-demonstration-sg6` | `$317C` |
| `maths-demonstration-sg6-basic` | `$335A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê A, B, C, tipo da fórmula, K, cartões e cursor da
  memória e confere que o K certo bate com a conta exata
  (A×B/C no fácil; a fórmula da vez no normal), que os
  quatro cartões são distintos e que os distratores são
  K±1, K±2 ou K±10 — movimentos do cursor nas quatro
  direções, Q inerte no teclado, cota de 6 acertos pelo
  teclado com vida extra na metade, pausa, cota 10,
  acerto pelo joystick 1 e derrota por erros:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
