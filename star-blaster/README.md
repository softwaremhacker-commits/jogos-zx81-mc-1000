# Star Blaster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 559 da frente ZX 81 - MC 1000. As estrelas rolam
da direita para a esquerda: mova a base para a frente delas
e intercepte antes que passem, sem deixar a carga acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Medfordmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um jogo ZX81/TS1000 confirmado ainda não
convertido:

- **Star Blaster**, jogo da fita **2K Games Pack**,
  **Softsync, 1982**, para **TS1000 sem expansão** (2K): seis
  jogos numa fita, todos em gráficos de blocos e cabendo sem
  RAM pack (os outros cinco são Copter Patrol, Astrowalk,
  Killer Whale e Monster Masher, já convertidos na frente, e
  Dragon Slayer, já reservado na sequência 560 e não usado
  aqui);
- a descrição pública confere a mecânica: resenha no *Timex
  Sinclair User* descreve estrelas rolando da direita para a
  esquerda em código de máquina e pontos ao mover a base
  para a frente das estrelas (a resenha nota que as
  instruções impressas traziam os controles errados).

Anti-duplicado: slug `star-blaster`, título e variantes
(`starblaster`) e a fonte fita+edição foram conferidos no
catálogo, nos catálogos das faixas B/C, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as paralelas da
559 — livres (**Starblasters**, da sequência 276, é outro
jogo). A pasta reservada `cogitado-medfordmen-apprentice-rat/`
foi renomeada para `star-blaster/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 estrelas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move a base na arena 20×10 (ou direções do
  joystick 1). **Encostar numa estrela coleta** (a base na
  frente dela, como na descrição original); **M** (ou fogo)
  dispara o raio e acerta a estrela mais perto a até 2 casas
  na horizontal e 1 na vertical. Cada estrela vale **50
  pontos** e repõe carga; uma nova entra pela direita.
- As estrelas avançam para a esquerda. Estrela que passa da
  base ou carga zerada custa uma vida. A **carga** (40) drena
  sempre e só repõe coletando/acertando (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade das
  estrelas e do dreno da carga; no difícil são **4 estrelas**
  em campo (3 nos demais).
- **Cota:** 6 estrelas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas; as linhas de
  informação mostram estrelas e carga/quedas.

## Adaptações declaradas

- Da descrição pública vêm as estrelas rolando da direita
  para a esquerda, a base móvel pontuando ao ficar na frente
  delas e o contexto da fita (TS1000 sem expansão, gráficos
  de blocos). A estação à esquerda, o raio com alcance de 2
  casas, a carga que drena e repõe ao coletar, as 3/4
  estrelas em campo, a cota de 6/10, os níveis, as vidas, os
  pontos e o bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-blaster.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-blaster.wav` / `star-blaster.cas` | `star-blaster-basic.wav` / `star-blaster-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-blaster-mono.wav` / `star-blaster-mono.cas` | `star-blaster-mono-basic.wav` / `star-blaster-mono-basic.cas` |
| SG6 em blocos | `star-blaster-sg6.wav` / `star-blaster-sg6.cas` | `star-blaster-sg6-basic.wav` / `star-blaster-sg6-basic.cas` |

Na CG6, campo azul, estrelas e textos amarelos, base e
estação vermelhas, chão verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada quando
  algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `star-blaster` | `$2EDC` |
| `star-blaster-basic` | `$30BA` |
| `star-blaster-mono` | `$2EFF` |
| `star-blaster-mono-basic` | `$30DD` |
| `star-blaster-sg6` | `$2EFC` |
| `star-blaster-sg6-basic` | `$30DA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  base/estrelas, encosta a 2 casas e dispara — fecha a cota
  de 6 pelo teclado e acerta pelo joystick 1, além de carga
  drenando, Q inerte, pausa, cota 10 e derrota por vidas
  zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
