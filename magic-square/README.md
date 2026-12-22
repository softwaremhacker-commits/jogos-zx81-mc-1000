# Magic Square — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 383 da frente ZX 81 - MC 1000. O computador gera
um quadrado mágico 3×3 — linhas, colunas e diagonais somam
o mesmo total — e esconde três números. Descubra os três
antes de o tempo acabar, sem errar três palpites.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Barber and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Magic Square**, type-in **ZX81**;
- publicado em ***49 Explosive Games for the ZX81***, edição
  de **Tim Hartnell** (**Interface, 1981**), **p. 36**;
- o corpo da edição traz o programa para o ZX81 (ou ZX80 de
  ROM nova com mais de 1K) descrevendo o quadrado em que os
  números somam o mesmo total na horizontal, na vertical e
  na diagonal, com zero em três casas para o jogador
  descobrir quais números ocupam os lugares, palpites
  conferidos casa a casa até completar — ou seja, há edição
  ZX81 confirmada.

Anti-duplicado: título, slug `magic-square` e variantes
`magic square`/`magicsquare`, e fonte (livro + edição +
página) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/` — livres. Candidato descartado na
conferência: **Telephone List** (do *ZX81 BASIC Book*,
p. 144) foi abandonado porque um irmão da sequência 383
reivindicou `telephone-list`. A pasta reservada
`cogitado-barber-rat/` foi renomeada para `magic-square/`
só após confirmar que o destino não existia; nenhum outro
conversor da sequência 383 reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 quadrados), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de informação mostra a **soma mágica** e o tempo.
  Três casas vêm com **?**; as outras seis mostram os
  números. Use a soma de uma linha, coluna ou diagonal
  completa para deduzir cada número oculto.
- **O/P** e **A/Z** (ou direções do joystick) movem o
  cursor pelo 3×3. **M** (ou fogo) entra no modo de edição
  da casa oculta, **O/P** ajusta o palpite dentro da
  progressão dos números do quadrado e **M** confirma.
- Acerto vale **50 pontos** — **100** se a **estrela
  cadente** estiver cruzando o alto da tela. Palpite errado
  conta erro; **3 erros** ou o tempo esgotado custam uma
  vida. Completar o quadrado vale **50 + 25 por nível +
  segundos restantes**, além dos acertos.
- **Nível A:** fácil tem base 0–4, passo 1 e 90 s; normal,
  base 0–20, passo 1 e 75 s; difícil, base 0–39, passo 2–3
  e 60 s. O quadrado gira e espelha a cada rodada.
- **Cota:** 6 quadrados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, quadrados/cota e vidas; as barras
  CERTOS e ERROS acompanham a rodada, e a linha de
  informação mostra soma, tempo, quantas casas faltam e os
  erros.

## Adaptações declaradas

- Do original vêm o quadrado mágico 3×3 gerado pelo
  computador, a soma igual em linhas, colunas e diagonais,
  as três casas escondidas (zero no original, **?** aqui) e
  a conferência de cada palpite até completar.
- Acréscimos do padrão da frente para partida solo curta:
  cursor e modo de edição com ajuste do palpite na
  progressão (em vez de digitar o número), relógio da
  rodada, limite de 3 erros, estrela cadente que dobra o
  acerto, base/passo por nível, giro e espelho do
  quadrado, vidas, pontos, cota e bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/magic-square.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `magic-square.wav` / `magic-square.cas` | `magic-square-basic.wav` / `magic-square-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `magic-square-mono.wav` / `magic-square-mono.cas` | `magic-square-mono-basic.wav` / `magic-square-mono-basic.cas` |
| SG6 em blocos | `magic-square-sg6.wav` / `magic-square-sg6.cas` | `magic-square-sg6-basic.wav` / `magic-square-sg6-basic.cas` |

Na CG6, fundo azul, molduras e números amarelos, casas
ocultas vermelhas e acertos verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a caixa alterada do 3×3 e a
  estrela são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `magic-square` | `$39C8` |
| `magic-square-basic` | `$3BA6` |
| `magic-square-mono` | `$3989` |
| `magic-square-mono-basic` | `$3B67` |
| `magic-square-sg6` | `$370A` |
| `magic-square-sg6-basic` | `$38E8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as casas ocultas e a solução, move o cursor, edita e
  ajusta o palpite até o número certo — completa os 6
  quadrados da cota pelo teclado e resolve casa pelo
  joystick 1, além de somas mágicas conferidas nas 8
  direções, palpite errado contando erro, estrela cruzando,
  tempo esgotado, pausa, cota 10, difícil e derrota
  completa:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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

Preparado por Marcelo Coelho Silva.
