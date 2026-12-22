# Converting ZX80 Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 641 da frente ZX 81 - MC 1000, fila A. Quiz de
4 cartões sobre converter programas do ZX80 para o ZX81:
acerte o cartão com a resposta certa antes que o tempo da
pergunta acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Dolores Men /
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é título gerado, sem jogo
ZX81 localizado. Pela regra de troca da frente, ele foi
substituído por um capítulo ZX81 confirmado ainda não
convertido:

- **Converting ZX80 Programs**, capítulo de
  ***Hints and Tips for the ZX81***, de **Andrew Hewson**
  (Hewson Consultants, **1982**, 76 páginas);
- o corpo da edição confere: os capítulos são *Saving
  Space*, *Understanding the Display File*, *Converting
  ZX80 Programs*, *Chaining Programs* e *Machine Code*,
  mais doze programas de 1K (não é seção Spectrum nem só
  ZX80). Converter do ZX80 ao ZX81: a área de variáveis
  do sistema é 85 bytes maior no ZX81, a variável ocupa
  5 bytes contra 2 do ZX80 inteiro, a constante ganha
  6 bytes extras, o `TL$` vira a fatia `(2 TO)`, o índice
  de vetor começa em 1 no ZX81 (0 no ZX80) e `RND` e a
  divisão pedem `INT` explícito.

Anti-duplicado rigoroso: slug `converting-zx80-programs`,
título, variantes com e sem hífen
(`convertingzx80programs`) e fonte+capítulo foram
conferidos no catálogo principal (`CATALOGO-ZX81.md`),
nos catálogos das faixas B e C (`catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as pastas já reservadas nas
sequências 641 e 642 do lote — livres. A pasta reservada
`cogitado-doloresmen-apprentice-rat/` foi então renomeada
para `converting-zx80-programs`, e o slug foi reconferido
nas sequências 641 e 642 logo após renomear e antes de
finalizar, sem colisão. (Os prefixos DD, ED e FD do
dicionário de opcodes já estavam reservados por outros
conversores do lote, por isso o substituto veio de
*Hints and Tips for the ZX81*.)

Nenhuma ROM, código, arte ou listagem foi copiada: o quiz
foi recriado a partir do título/capítulo, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) move o cursor
  entre os 4 cartões e **M** (ou fogo) confirma o cartão
  marcado.
- São **7 perguntas em ciclo** sobre a conversão:
  páginas do livro (76), bytes a mais da área de
  variáveis do sistema (85), bytes da variável no ZX81
  (5) e no ZX80 (2), bytes extras por constante (6),
  índice inicial de vetor no ZX81 (1) e ano do livro
  (1982). Os outros 3 cartões trazem valores vizinhos.
- Acerto vale **100 mais o tempo restante** da pergunta.
  Errar o cartão ou deixar o tempo acabar custa **1 vida**
  (são 3) e a mensagem mostra a resposta certa.
- **Nível (A):** tempo por pergunta de 45/30/20 segundos
  (fácil/normal/difícil).
- **Cota (B):** 6 acertos (padrão) ou 10. Na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram o tempo restante e a pergunta.

## Adaptações declaradas

- O capítulo do livro virou um quiz de 4 cartões com as 7
  perguntas acima, cursor, tempo por pergunta, níveis,
  vidas, cota, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Da fonte vêm o tema da
  conversão ZX80→ZX81, os números 85/5/2/6/1, as 76
  páginas e o ano de 1982.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/converting-zx80-programs.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `converting-zx80-programs.wav` / `converting-zx80-programs.cas` | `converting-zx80-programs-basic.wav` / `converting-zx80-programs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `converting-zx80-programs-mono.wav` / `converting-zx80-programs-mono.cas` | `converting-zx80-programs-mono-basic.wav` / `converting-zx80-programs-mono-basic.cas` |
| SG6 em blocos | `converting-zx80-programs-sg6.wav` / `converting-zx80-programs-sg6.cas` | `converting-zx80-programs-sg6-basic.wav` / `converting-zx80-programs-sg6-basic.cas` |

Na CG6, fundo azul, cartões amarelos com números verdes,
cursor e textos de informação vermelhos, placar amarelo.
Na RG6, desenhos pretos sobre fundo branco, cartões pretos
com números brancos. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `converting-zx80-programs` | `$2FB0` |
| `converting-zx80-programs-basic` | `$318E` |
| `converting-zx80-programs-mono` | `$2F78` |
| `converting-zx80-programs-mono-basic` | `$3156` |
| `converting-zx80-programs-sg6` | `$3008` |
| `converting-zx80-programs-sg6-basic` | `$31E6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a pergunta e os cartões, marca o cartão da resposta
  certa até cumprir a cota de 6 pelo teclado (com erro no
  meio, metade com vida extra e bônus), pausa, cota 10 e
  derrota por 3 erros pelo joystick 1:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
