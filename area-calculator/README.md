# Area Calculator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 340 da frente ZX 81 - MC 1000. A obra pede a área
da forma desenhada no quadro: escolha entre os 4 cartões o
valor certo, fazendo a conta pela fórmula da placa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Area Calculator**, de **Martin Kempler**, type-in
  ZX81/Spectrum da revista ***ZX Computing***, edição de
  **outubro/novembro de 1982**, páginas **113 e 123**
  (utilitário de matemática; o índice de type-ins da revista
  registra a edição para ZX81 e Spectrum).

Armadilhas conferidas no corpo das edições: o “Area
Calculator” da *ZX Computing* do verão de 1982, página 65, é
programa **ZX80** (“o ZX80 calcula quanta área você vai
cobrir”, tapete ou tinta) e o “Tourist Trap” do número 1 é
aventura 4K **ZX80** — nenhum dos dois foi usado; vale a
edição ZX81 do Kempler, de outubro/novembro de 1982.

Anti-duplicado: slug `area-calculator`, título e variantes
com e sem hífen, autor e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados nas buscas:
Windfall, Powerboat, Zap, Swappo e Chopper Squad da *ZX
Computing* nº 1 (já convertidos), Tourist Trap (ZX80, acima),
Micromouse/One Armed Bandit (Micro Mouse e One-Arm Bandit já
convertidos) e Sketchpad (Sketcher e Etch-a-Sketch já
convertidos). A pasta reservada `cogitado-ass-cat/` foi
renomeada para `area-calculator/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 áreas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra a **forma e as medidas** (exemplo:
  `QUADRADO L14`), o desenho da forma, as chances restantes,
  a linha da fórmula (exemplo: `QUA L X L`), o tempo restante
  e os erros (E0/3 a E2/3). Os 4 cartões de valor ficam em
  grade 2x2, com moldura vermelha no cartão escolhido.
  **O/P** muda a coluna, **A/Z** muda a fileira e **M** (ou
  fogo) confirma o cartão. No joystick 1, as direções e o
  fogo fazem o mesmo.
- **Formas e fórmulas:** retângulo `L X C`, triângulo
  `B X A / 2`, quadrado `L X L`, paralelogramo `B X A`,
  losango `D X D / 2` e círculo `3 X R X R` (pi = 3, conta
  de cabeça declarada). Exemplo da ajuda: retângulo 12x8 =
  96.
- Os cartões errados são contas plausíveis: perímetro, soma
  dos lados, produto sem dividir por 2, metade, dobro, dez
  por cento a mais ou a menos e lado ao quadrado.
- **Níveis:** fácil, retângulo, triângulo e quadrado
  pequenos, com 45 segundos; normal, soma paralelogramo e
  losango e medidas maiores, com 60 segundos; difícil, soma
  o círculo (pi = 3) e as maiores medidas, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma forma. Na **terceira errada**, ou
  quando o **tempo esgota**, a área certa é revelada no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 áreas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, áreas/cota e vidas.

## Adaptações declaradas

- Do original vêm o cálculo de área (tapete, tinta e
  cobertura, no espírito da descrição da época) e o caráter
  de utilitário de matemática. As seis formas, as fórmulas da
  placa e o pi = 3 para conta de cabeça são a leitura jogável
  dessa mecânica.
- A forma de jogo — o computador sorteia forma e medidas em
  vez de o usuário digitá-las, resposta escolhida entre 4
  cartões com contas erradas plausíveis, cartão errado
  marcado, tempo por forma, níveis, vidas, pontos e bônus —
  é acréscimo do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/area-calculator.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `area-calculator.wav` / `area-calculator.cas` | `area-calculator-basic.wav` / `area-calculator-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `area-calculator-mono.wav` / `area-calculator-mono.cas` | `area-calculator-mono-basic.wav` / `area-calculator-mono-basic.cas` |
| SG6 em blocos | `area-calculator-sg6.wav` / `area-calculator-sg6.cas` | `area-calculator-sg6-basic.wav` / `area-calculator-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, forma
vermelha, cartões amarelos de moldura verde (vermelha no
escolhido) e textos vermelhos e amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `area-calculator` | `$3729` |
| `area-calculator-basic` | `$3907` |
| `area-calculator-mono` | `$3742` |
| `area-calculator-mono-basic` | `$3920` |
| `area-calculator-sg6` | `$3804` |
| `area-calculator-sg6-basic` | `$39E2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  forma e medidas, recalcula a área (inclusive círculo com
  pi = 3), erra dois cartões marcados e acerta na terceira,
  fecha a cota de 6 áreas pelo teclado e uma área pelo
  joystick 1, além de pausa, cota 10, nível difícil e derrota
  por três erros em três vidas:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
