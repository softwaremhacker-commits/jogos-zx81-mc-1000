# Life Expectancy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 292 da frente ZX 81 - MC 1000. Perguntas de
hábitos num parque com coração no centro: escolha o
hábito mais saudável e some anos à sua expectativa de
vida antes que o relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and
the Shepherd”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Life Expectancy**, listagem ZX81 de **Tim Hartnell**
  em *Making the Most of Your ZX81* (Reston, 1981),
  página **95**, na seção “The ZX81 as Teacher” —
  estimativa de expectativa de vida.

Anti-duplicado: slug `life-expectancy`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
de grafia com e sem hífen — livres. Um candidato
anterior do mesmo livro, Flipping a Coin (p. 18),
surgiu como pasta de outro conversor da própria
sequência 292 e foi abandonado, conforme a regra da
frente. A pasta reservada `the-lion-and-the-shepherd/`
foi renomeada para `life-expectancy/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da seção do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta de hábito (sono, exercício, cigarro,
  água, frutas, estresse, cinto no carro...) mostra
  **4 cartões**. **O/P** e **A/Z** movem a escolha e
  **M** (ou fogo) responde. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A expectativa começa em **70 anos**. Acerto soma
  **2 anos**; erro ou tempo esgotado tira **3 anos**,
  custa uma vida e revela o cartão certo.
- **Fácil:** 20 segundos por pergunta. **Normal:** 15
  segundos. **Difícil:** 10 segundos e as rodadas
  alternam: nas rodadas “EVITE!”, o certo é apontar o
  **pior** hábito dos quatro cartões.
- São **16 perguntas** de hábitos, sem acentos, como no
  padrão da frente.
- Acerto vale **100 + 5 por segundo restante + 50 por
  nível**; a cada **3 acertos seguidos**, bônus de 50.
- **Cota:** 8 acertos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de cima mostra a expectativa em anos e os segundos
  restantes.

## Adaptações declaradas

- A estimativa de expectativa de vida do original virou
  partida solo curta no padrão da frente: 16 perguntas
  de hábitos com 4 cartões de múltipla escolha, relógio
  por pergunta, níveis com tempo próprio, rodadas
  invertidas no difícil, expectativa em anos que sobe e
  desce, sequência de acertos com bônus, vidas, cota
  8/12 e bônus final.
- As 16 perguntas e os hábitos “certo” e “pior” de cada
  uma foram escolhidos para esta conversão, sem
  pretensão médica — é brincadeira de fliperama, não
  diagnóstico.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) e
  textos em português, sem acentos.

## Versões e fitas

O mesmo fonte C (`src/life-expectancy.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `life-expectancy.wav` / `life-expectancy.cas` | `life-expectancy-basic.wav` / `life-expectancy-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `life-expectancy-mono.wav` / `life-expectancy-mono.cas` | `life-expectancy-mono-basic.wav` / `life-expectancy-mono-basic.cas` |
| SG6 em blocos | `life-expectancy-sg6.wav` / `life-expectancy-sg6.cas` | `life-expectancy-sg6-basic.wav` / `life-expectancy-sg6-basic.cas` |

Na CG6, céu azul, sol e textos amarelos, coração e
telhado vermelhos, árvore e grama verdes, cartão
escolhido amarelo e o certo revelado em verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 e os cartões alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `life-expectancy` | `$36C3` |
| `life-expectancy-basic` | `$38A1` |
| `life-expectancy-mono` | `$3663` |
| `life-expectancy-mono-basic` | `$3841` |
| `life-expectancy-sg6` | `$364C` |
| `life-expectancy-sg6-basic` | `$382A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a posição do cartão certo, move a escolha pelos 4
  cartões, erra de propósito (confere os −3 anos), fecha
  a cota de 8 pelo teclado (com bônus de sequência, +2
  anos por acerto e vida extra na metade), confere
  pausa, cota 12, tempo de cada nível, a rodada
  invertida e o tempo esgotado no difícil, acerta pelo
  joystick 1 e perde zerando as vidas:
  - CG6: **117/117**;
  - RG6: **118/118** (checagem extra preto sobre branco);
  - SG6: **117/117**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
