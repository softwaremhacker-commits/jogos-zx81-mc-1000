# Memory — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 301 da frente ZX 81 - MC 1000. Olhe bem a grade
6×6 por poucos segundos, guarde onde está cada símbolo e
depois vire as cartas de duas em duas achando os 18 pares
antes que os erros cheguem ao limite.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Memory**, type-in **ZX81 16K** de **Jack Anderson**, de
  Svenstrup, Dinamarca;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, páginas **29–30**;
- o corpo da edição confere a mecânica: uma grade de seis
  por seis com 36 símbolos é mostrada por poucos segundos e
  depois o jogador indica as posições dos pares iguais; até
  quatro jogadores competem, com placar corrido dos acertos.

Anti-duplicado: slug `memory`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. É distinto de
**Memory Game**, já convertido de outra fonte e com mecânica
de repetir sequência numa grade 3×3. Candidatos descartados:
Horse Race/Horserace (já convertido) e Doodle, da mesma
edição, que não se confirmou no corpo da revista. A pasta
reservada `the-dog-and-the-horse/` foi renomeada para
`memory/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 tabuleiros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada tabuleiro abre com a **espiada**: as 36 cartas
  aparecem viradas por **8/5/3 segundos** conforme o nível e
  depois viram de costas. **O/P** e **A/Z** movem o cursor
  (com volta nas bordas) e **M** (ou fogo) vira a carta. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Os símbolos são as letras **A–R**, 18 pares embaralhados.
  Dois iguais ficam abertos e valem **50 pontos**; dois
  diferentes contam **erro**, tiram **10 pontos**, ficam
  visíveis por 1 segundo e fecham de novo.
- **Limite de erros** por tabuleiro conforme o nível:
  **12/8/5**. Bater no limite custa uma vida e sorteia um
  tabuleiro novo. Fechar os 18 pares vale **300 pontos mais
  20 por erro restante** do limite.
- **Cota:** 2 tabuleiros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tabuleiros/cota e vidas; as linhas
  de informação mostram pares e erros (`PARES 3/18 E1`) e
  limite e tabuleiro (`LIMITE 12 T1`); na espiada, a contagem
  regressiva (`OLHE BEM! 8`).

## Adaptações declaradas

- A partida de até quatro jogadores do original virou
  **partida solo** contra o limite de erros, com símbolos em
  letras A–R, níveis com tempo de espiada e limite próprios,
  cota de 2/3 tabuleiros, vidas, pontos e bônus — acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm a grade 6×6, os 36 símbolos em pares, a espiada de
  poucos segundos e a busca dos pares iguais.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/memory.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `memory.wav` / `memory.cas` | `memory-basic.wav` / `memory-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `memory-mono.wav` / `memory-mono.cas` | `memory-mono-basic.wav` / `memory-mono-basic.cas` |
| SG6 em blocos | `memory-sg6.wav` / `memory-sg6.cas` | `memory-sg6-basic.wav` / `memory-sg6-basic.cas` |

Na CG6, fundo azul, cartas de costas vermelhas, carta aberta
amarela com letra azul e par feito verde com letra amarela.
Na RG6, desenhos pretos sobre fundo branco: costas e carta
aberta pretas com sinal branco, par feito branco com letra
preta. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a carta do cursor antigo/novo e as
  cartas viradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `memory` | `$2BED` |
| `memory-basic` | `$2DCB` |
| `memory-mono` | `$2C12` |
| `memory-mono-basic` | `$2DF0` |
| `memory-sg6` | `$2CF5` |
| `memory-sg6-basic` | `$2ED3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  tabuleiro e o estado das cartas, acha os pares e fecha a
  cota de 2 tabuleiros pelo teclado e um tabuleiro pelo
  joystick 1, além de espiada, erro que fecha as cartas, par
  de 50 pontos, pausa, cota 3 e derrota por limite de erros:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
