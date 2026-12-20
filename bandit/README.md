# Bandit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 301 da frente ZX 81 - MC 1000. Um caça-níqueis de
três rolos: gire, pare cada rolo no instante certo e tente
fechar o 7 7 7 antes que a banca quebre você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Sheep”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Bandit**, listagem **ZX81 1K** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), páginas **108–109**, seção
  *1K Extra Games*;
- o corpo da edição confere a mecânica: cada tiro custa $5,
  começa-se com $50, os três rolos mostram símbolos de
  códigos 1 a 7 e pagam as combinações dos dois primeiros
  iguais, do primeiro e do último iguais e da trinca, com
  valor conforme o símbolo; de vez em quando a máquina
  oferece **HOLD**, para segurar um rolo no giro seguinte.

Anti-duplicado: slug `bandit`, título e fonte
livro+edição+página foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres; **Time Bandits** é outro
jogo, já convertido. Candidatos descartados por variante ou
já convertidos: Sheep Dog (= Sheepdog), Moon Lander
(= Moonlander), Rock Scissors Paper (= Scissors Paper Rock),
Zombie (= Zombies), Fruit Machine e Code-Breaker. A pasta
reservada `the-dog-and-the-sheep/` foi renomeada para
`bandit/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A/Z** muda a aposta (**$5/$10/$15**), **O/P** escolhe o
  rolo a segurar (nenhum, 1, 2 ou 3) e **M** (ou fogo) gira.
  Com os rolos girando, **M** para um rolo de cada vez, da
  esquerda para a direita: o destaque marca o próximo rolo
  a parar. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Os símbolos vão de **1 a 7** e ciclam em ordem; o ritmo
  depende do nível. **Trinca** paga a aposta vezes
  (4 + símbolo) — o 7 7 7 com aposta $15 paga $165. **Par**
  (dois primeiros iguais ou primeiro e último iguais) paga
  2× a aposta mais o símbolo. Par e trinca também dão uma
  **ficha de segurar** (máximo 3; começa com 1): segurar um
  rolo gasta uma ficha e ele fica parado no símbolo atual
  enquanto os outros giram.
- **Meta de banca** por nível: fácil começa com $60 e pede
  $130 em até 40 giros; normal, $50 → $150 em 30 giros;
  difícil, $40 → $180 em 24 giros, com rolos mais rápidos.
  Ficar com menos de $5 (falência) ou esgotar os giros sem
  bater a meta custa uma vida. A aposta é limitada à banca
  quando ela fica curta.
- **Cota:** 2 bancas quebradas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante. Quebrar uma
  banca vale 500 mais 10 por giro restante, e cada prêmio
  vale o seu valor em pontos.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota e vidas; as linhas de
  informação mostram banca/meta (`BANCA 45/130`) e aposta,
  rolo a segurar, fichas e giros restantes
  (`AP15 S0 F1 G39`).

## Adaptações declaradas

- No original os rolos param sozinhos e o HOLD é oferecido
  ao acaso; aqui parar cada rolo no instante certo é a
  habilidade do jogo, e segurar vira ficha ganha em par ou
  trinca, com o rolo escolhido pelo jogador.
- Aposta variável de $5/$10/$15 (o original é $5 fixo),
  meta de banca, limite de giros, níveis, cota de 2/3
  bancas, vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm os três
  rolos, os símbolos de 1 a 7, os $50 iniciais no nível
  normal, o tiro de $5 como aposta mínima, os prêmios de
  par e trinca conforme o símbolo e o segurar um rolo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bandit.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bandit.wav` / `bandit.cas` | `bandit-basic.wav` / `bandit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bandit-mono.wav` / `bandit-mono.cas` | `bandit-mono-basic.wav` / `bandit-mono-basic.cas` |
| SG6 em blocos | `bandit-sg6.wav` / `bandit-sg6.cas` | `bandit-sg6-basic.wav` / `bandit-sg6-basic.cas` |

Na CG6, fundo azul, máquina vermelha, dígitos dos rolos,
luzes e textos amarelos, base verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `bandit` | `$3A12` |
| `bandit-basic` | `$3BF0` |
| `bandit-mono` | `$39B2` |
| `bandit-mono-basic` | `$3B90` |
| `bandit-sg6` | `$3AA5` |
| `bandit-sg6-basic` | `$3C83` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  rolos e para cada um ao entrar no 7 — fecha a cota de 2
  bancas pelo teclado (incluindo par 1 1 2 com o primeiro
  rolo segurado por ficha), uma banca pelo joystick 1 no
  nível normal e a derrota por falência parando os rolos em
  1 2 3, além de aposta, pausa, cota 3 e Q inerte:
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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
