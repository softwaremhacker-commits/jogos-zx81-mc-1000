# Fizz Buzz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 352 da frente ZX 81 - MC 1000. Conte depressa:
número com 5 vira FIZZ, com 7 vira BUZZ, com os dois vira
FIZZBUZZ — entre a garrafa de gás e a colmeia, com a bolha
grande cruzando o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Fizz Buzz** (no corpo da edição, **Fizzbuzz**), de
  **Peter Scott**, type-in para **ZX81**;
- publicado na ***Home Computing Weekly*** nº **41**, de
  **13 a 19 de dezembro de 1983**, **p. 23**, sob o cabeçalho
  “ZX81 PROGRAM” no corpo da edição (o índice de type-ins da
  revista lista Fizz Buzz, Peter Scott, ZX81, nº 41, p. 23);
- o corpo da edição confere a mecânica: contar de 1 a 100
  depressa; número que contém 5 ou é divisível por 5 (como
  25 ou 56) vira **Fizz**; número que contém 7 ou é divisível
  por 7 vira **Buzz**; quem se encaixa nos dois (como 35 ou
  57) vira **Fizzbuzz**; teclas **1** número, **2** fizz,
  **3** buzz e **4** fizzbuzz; o programa em ZX81 BASIC marca
  o placar de 100 e dá pouco tempo para pensar; errando, ele
  mostra a resposta certa e segue para o próximo número.

Anti-duplicado: slug `fizz-buzz`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`fizzbuzz`) — livres.
Candidatos descartados por armadilha de sumário no caminho:
Paintpad, Clearance, Generate e Cube Rotate são de Spectrum;
Alphabet Sort já foi convertido como **Alphabetical Sorting**;
Lightening, como **Lightning**; Cover the Box é o **Shut the
Box** já convertido; e o Fire Brigade do sumário é **Fire
Escape** no corpo da edição, também já convertido. A pasta
reservada `cogitado-hen-cat/` foi renomeada para `fizz-buzz/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O **número gigante** aparece no centro, entre a garrafa de
  gás e a colmeia, com quatro cartões embaixo na ordem das
  teclas do original: **1 NUM**, **2 FIZZ**, **3 BUZZ**,
  **4 FIZBZ**. No teclado, as teclas **1–4** respondem direto,
  como no original, ou **O/P** e **A/Z** movem o cursor e
  **M** confirma. No joystick 1, as direções e o fogo fazem o
  mesmo pelo cursor.
- **Regra:** contém 5 ou é múltiplo de 5 → **FIZZ**; contém 7
  ou é múltiplo de 7 → **BUZZ**; os dois → **FIZZBUZZ**;
  senão, o próprio número. A contagem avança a cada resposta
  (certa ou errada, como no original) e volta de 100 para 1.
- **Nível fácil:** começa no 1, 12 s por número.
  **Normal:** começa no 31, 9 s. **Difícil:** começa no 61,
  6 s. A trilha colorida embaixo da cena guarda as últimas
  respostas certas.
- Acertar vale **30 + 10 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  certo (“ERA FIZZ”, “ERA BUZZ”, “ERA FIZZBUZZ” ou
  “ERA NUMERO”).
- A **bolha grande** cruza o topo de tempos em tempos (aviso
  “BOLHA VEM!”); se chegar à colmeia antes da sua resposta,
  rouba **2 s** do relógio.
- **Cota:** 12 acertos (padrão) ou 20. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número da
  vez e o tempo (`NUM 5 TEMPO 11`).

## Adaptações declaradas

- Do original vêm a contagem de 1 a 100, a regra do 5/Fizz e
  do 7/Buzz (contém o algarismo ou é divisível), as teclas
  1–4 na mesma ordem, o pouco tempo para pensar e seguir
  contando depois do erro mostrando a resposta certa.
- São acréscimos do padrão da frente: começar a contagem em
  1/31/61 conforme o nível, voltar de 100 para 1, cartões com
  cursor além das teclas diretas, garrafa de gás, colmeia,
  número gigante, trilha das respostas, bolha que rouba
  tempo, relógio por número, pontos, vidas, cota e bônus.
- Controles do MC-1000 (teclas 1–4 ou O/P/A/Z + M, ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/fizz-buzz.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fizz-buzz.wav` / `fizz-buzz.cas` | `fizz-buzz-basic.wav` / `fizz-buzz-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fizz-buzz-mono.wav` / `fizz-buzz-mono.cas` | `fizz-buzz-mono-basic.wav` / `fizz-buzz-mono-basic.cas` |
| SG6 em blocos | `fizz-buzz-sg6.wav` / `fizz-buzz-sg6.cas` | `fizz-buzz-sg6-basic.wav` / `fizz-buzz-sg6-basic.cas` |

Na CG6, fundo azul, número e cartões amarelos, Fizz vermelho
e Buzz verde. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos e os cartões em fonte de blocos 3×5.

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
| `fizz-buzz` | `$36AF` |
| `fizz-buzz-basic` | `$388D` |
| `fizz-buzz-mono` | `$363E` |
| `fizz-buzz-mono-basic` | `$381C` |
| `fizz-buzz-sg6` | `$3645` |
| `fizz-buzz-sg6-basic` | `$3823` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a regra número a número
  (1, 3–13, 31 e 61), responde pela tecla direta 1, espera a
  bolha cruzar e roubar tempo, acerta e erra de propósito,
  fecha a cota de 12 acertos pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 20, nível difícil e derrota
  pelo joystick 1:
  - CG6: **121/121**;
  - RG6: **122/122** (checagem extra preto sobre branco);
  - SG6: **121/121**.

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
