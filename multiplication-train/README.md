# Multiplication Train — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 287 da frente ZX 81 - MC 1000. O trem da tabuada
espera na linha: cada conta de multiplicação certa faz a
locomotiva andar um passo, com baforada de fumaça, rumo à
estação no fim da linha.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Frog and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Multiplication Train**, type-in ZX81 de **James Hurrell**,
  de Knutsford, Cheshire;
- publicado na ***Sinclair Programs***, **julho/agosto de
  1982**, **p. 44**;
- o corpo da edição confere a mecânica: levar o trem ao fim
  da linha respondendo contas de multiplicação sorteadas, com
  níveis de dificuldade (skill 1 ou 2); o acerto faz o trem
  andar com uma baforada de fumaça da chaminé e, ao chegar ao
  fim da linha, aparece o para-choque com “Well done”.

Anti-duplicado: slug `multiplication-train`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidato descartado da mesma edição: Cover the Box
(p. 42), por ser o Shut the Box já convertido na sequência
125. A pasta reservada `the-frog-and-the-fox/` foi renomeada
para `multiplication-train/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 viagens), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada conta aparece no alto com **quatro cartões de
  resposta** embaixo: um certo e três errados, gerados por
  desvios plausíveis da conta. **O/P** e **A/Z** movem o
  marcador entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** fatores de 2–6 × 2–9, relógio de 450
  quadros por conta. **Normal:** 3–9 × 3–12, 360 quadros.
  **Difícil:** 6–12 × 6–15, 270 quadros.
- Acertar vale **20 + 10 por nível** e o trem anda **1 passo**
  dos **10 da viagem**, soltando fumaça. Errar apaga o cartão
  escolhido e conta um erro; deixar o relógio zerar também
  conta erro e sorteia conta nova.
- **3 erros numa viagem** custam uma vida e a viagem recomeça
  do início da linha. Completar os 10 passos vale **500** e
  começa a viagem seguinte.
- **Cota:** 2 viagens (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, viagens/cota e vidas; a linha de
  baixo mostra a conta, o cartão selecionado e os passos
  (`6X3 = 18 P4/10`).

## Adaptações declaradas

- Do original vêm levar o trem ao fim da linha acertando
  multiplicações sorteadas, os níveis de dificuldade, a
  baforada de fumaça a cada acerto, os 10 passos até o fim da
  linha e o para-choque da chegada — aqui, a estação e o
  “CHEGOU! BEM!” da tela final.
- Responder escolhendo entre 4 cartões (em vez de digitar o
  resultado), as faixas de fatores dos três níveis, o relógio
  por conta, os 3 erros que custam vida, pontos, vidas, cota
  de viagens e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/multiplication-train.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `multiplication-train.wav` / `multiplication-train.cas` | `multiplication-train-basic.wav` / `multiplication-train-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `multiplication-train-mono.wav` / `multiplication-train-mono.cas` | `multiplication-train-mono-basic.wav` / `multiplication-train-mono-basic.cas` |
| SG6 em blocos | `multiplication-train-sg6.wav` / `multiplication-train-sg6.cas` | `multiplication-train-sg6-basic.wav` / `multiplication-train-sg6-basic.cas` |

Na CG6, céu azul, locomotiva e estação vermelhas, vagão,
fumaça, nuvens e cartões amarelos, trilho verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos e os cartões em fonte de blocos 3×5.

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
| `multiplication-train` | `$339C` |
| `multiplication-train-basic` | `$357A` |
| `multiplication-train-mono` | `$333C` |
| `multiplication-train-mono-basic` | `$351A` |
| `multiplication-train-sg6` | `$334F` |
| `multiplication-train-sg6-basic` | `$352D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  conta e os cartões, erra de propósito (cartão apagado),
  acerta os 10 passos das duas viagens da cota pelo teclado
  (vida extra na metade, bônus conferido no total), deixa o
  relógio esgotar, além de pausa, cota 3, nível difícil e
  derrota pelo joystick 1:
  - CG6: **113/113**;
  - RG6: **114/114** (checagem extra preto sobre branco);
  - SG6: **113/113**.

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
