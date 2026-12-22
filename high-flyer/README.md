# High-Flyer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 389 da frente ZX 81 - MC 1000. Um caça-níqueis de
**quatro rolos**: gire, pare cada rolo no instante certo e
tente fechar o **4 4 4 4** — o jackpot — antes que a banca
quebre você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bricklayer and
the Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um programa
ZX81/TS1000 confirmado ainda não convertido:

- **High-Flyer**, programa do livro **Getting Acquainted With
  Your ZX81**, de Tim Hartnell (Creative Computing Press,
  **1982**), páginas **44–45**;
- o corpo da edição confere a mecânica: é um caça-níqueis
  **automático**, sem interação do jogador, com quatro
  símbolos sorteados, **jackpot** para os quatro iguais e
  prêmio para **três iguais**; o texto brinca que espera
  bons reflexos do jogador, embora baste sentar e assistir.

Anti-duplicado: slug `high-flyer`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as variantes
`highflyer` e `high flyer` — livres (*Bandit*, *Fruit
Machine* e *One-Arm Bandit* são outros programas já
convertidos). A pasta reservada `cogitado-bricklayer-rat/`
foi renomeada para `high-flyer/` só após confirmar que o
destino não existia e que as pastas irmãs da sequência 389
reivindicavam outros títulos (*racer*, *sine-cos* e
*spiral-plot-unplot*). Um primeiro substituto cogitado,
*Spiral Plot/Unplot*, colidiu com a reivindicação de uma
irmã e foi abandonado, conforme a regra da frente.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A/Z** muda a aposta (**$5/$10/$15**), **O/P** escolhe o
  rolo a segurar (nenhum, 1, 2, 3 ou 4) e **M** (ou fogo)
  gira. Com os rolos girando, **M** para um rolo de cada
  vez, da esquerda para a direita: o destaque marca o
  próximo rolo a parar. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Os símbolos vão de **1 a 4** e ciclam em ordem; o ritmo
  depende do nível. **Jackpot** (quatro iguais) paga a
  aposta vezes (10 + símbolo) — o 4 4 4 4 com aposta $15
  paga $210. **Trinca** (três iguais) paga a aposta vezes
  (3 + símbolo). Prêmio também dá uma **ficha de segurar**
  (máximo 3; começa com 1): segurar um rolo gasta uma ficha
  e ele fica parado no símbolo atual enquanto os outros
  giram.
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

- No original a máquina joga sozinha, sem interação; aqui os
  “reflexos” que o texto do livro menciona viram a
  habilidade do jogo: parar cada um dos quatro rolos no
  instante certo, com ficha para segurar um rolo.
- Aposta variável de $5/$10/$15, meta de banca, limite de
  giros, níveis, cota de 2/3 bancas, vidas, pontos e bônus
  são acréscimos do padrão da frente para partida solo
  curta. Do original vêm os quatro símbolos, o jackpot dos
  quatro iguais e o prêmio dos três iguais.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/high-flyer.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `high-flyer.wav` / `high-flyer.cas` | `high-flyer-basic.wav` / `high-flyer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `high-flyer-mono.wav` / `high-flyer-mono.cas` | `high-flyer-mono-basic.wav` / `high-flyer-mono-basic.cas` |
| SG6 em blocos | `high-flyer-sg6.wav` / `high-flyer-sg6.cas` | `high-flyer-sg6-basic.wav` / `high-flyer-sg6-basic.cas` |

Na CG6, fundo azul, máquina vermelha, dígitos dos rolos,
luzes e textos amarelos, base verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `high-flyer` | `$3B20` |
| `high-flyer-basic` | `$3CFE` |
| `high-flyer-mono` | `$3AC0` |
| `high-flyer-mono-basic` | `$3C9E` |
| `high-flyer-sg6` | `$3BB3` |
| `high-flyer-sg6-basic` | `$3D91` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  rolos e para cada um ao entrar no 4 — fecha a cota de 2
  bancas pelo teclado (incluindo trinca 1 1 1 2 com o
  primeiro rolo segurado por ficha), uma banca pelo joystick
  1 no nível normal e a derrota por falência parando os
  rolos em 1 2 3 4, além de aposta, pausa, cota 3 e Q
  inerte:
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
