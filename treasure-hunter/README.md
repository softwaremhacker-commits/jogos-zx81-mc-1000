# Treasure Hunter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 563 da frente ZX 81 - MC 1000. Numa ilha de
areia, o caçador procura o tesouro escondido guiado só
pelo quente-ou-frio de cada passo — sem estourar o
orçamento de passos.

## Origem e troca declarada

O cogitado reservado da sequência era **“Johnsonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Treasure Hunter**, de **P Brown**, type-in ZX81 em
  ***Sinclair Programs***, edição de **julho/agosto de
  1982**, página **19**;
- o corpo da edição foi conferido: o caçador, marcado
  por um asterisco, tem de achar o tesouro escondido em
  posição aleatória da tela, avisado apenas quando está
  esquentando; ao achar o ponto exato, a tela mostra os
  passos dados e o número ótimo do programa; o caçador
  anda pelas teclas de cursor e, ao bater na borda,
  rebate — esquerda/direita e cima/baixo podem ficar
  invertidos. A listagem usa `PI`/`VAL`/`INKEY$` da ROM
  de 8K, sem marca de ZX80 ou Spectrum no corpo.

Anti-duplicado: slug `treasure-hunter`, título, variante
sem hífen (`treasurehunter`) e fonte revista+edição+
página foram conferidos no catálogo, nos catálogos das
faixas B e C, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência 563
— livres. É distinto de *Treasure Hunt* (Sinclair
Programs, setembro/outubro de 1982, p. 14, cavernas de
Paul Sherwood), *Treasure Island*, *Treasure Quest*,
*Treasure Chase*, *Alien Treasure*, *Forest Treasure* e
*Hiding the Treasures*, já convertidos. Candidato
descartado: *Ol' Faithful* (p. 41 da mesma edição) é
programa de ZX80 no corpo da edição. A pasta reservada
`cogitado-johnsonmen-apprentice-rat/` foi renomeada para
`treasure-hunter/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o orçamento de passos), **B** alterna a cota
  (4 ou 6 tesouros), **H** abre a ajuda e **ENTER**
  começa no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** anda pela ilha 20×10 (ou direções do
  joystick 1). O tesouro fica **escondido**, a pelo
  menos 6 casas de distância; cada passo mostra
  **QUENTE!** (aproximou), **FRIO...** (afastou) ou
  **IGUAL**, e a barra ao pé da ilha enche conforme a
  distância diminui.
- **M** (ou fogo) é a **sonda**: mostra a distância
  exata em casas, mas custa **3 passos**.
- Bater na **borda** da ilha **inverte os comandos**
  (esquerda↔direita, cima↔baixo) até o próximo tesouro
  ou vida perdida — como o rebate do original.
- Cada tesouro achado vale **100** pontos, mais **2 por
  passo restante** e **+50** se os passos usados não
  passarem do ótimo (a distância inicial). Um tesouro
  novo é escondido e o orçamento repõe.
- **Nível:** orçamento de **60/45/30 passos** por
  tesouro (fácil/normal/difícil). Passos zerados custam
  uma vida.
- **Cota:** 4 tesouros (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, tesouros/cota e vidas; as
  linhas de informação mostram tesouros e passos
  restantes/perdas.

## Adaptações declaradas

- Do corpo da edição vêm o caçador, o tesouro escondido
  em posição aleatória, o aviso de esquentar, os passos
  comparados ao ótimo e o rebate na borda com teclas
  invertidas.
- A ilha 20×10 com palmeiras e barra de proximidade, a
  dica FRIO/IGUAL, a sonda de distância por 3 passos, o
  orçamento de passos por nível, a distância mínima de
  6 casas, a cota de 4/6 tesouros, os níveis, as vidas,
  os pontos e o bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/treasure-hunter.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `treasure-hunter.wav` / `treasure-hunter.cas` | `treasure-hunter-basic.wav` / `treasure-hunter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `treasure-hunter-mono.wav` / `treasure-hunter-mono.cas` | `treasure-hunter-mono-basic.wav` / `treasure-hunter-mono-basic.cas` |
| SG6 em blocos | `treasure-hunter-sg6.wav` / `treasure-hunter-sg6.cas` | `treasure-hunter-sg6-basic.wav` / `treasure-hunter-sg6-basic.cas` |

Na CG6, mar azul, areia e textos amarelos, caçador de
chapéu azul e roupa vermelha, palmeiras verdes e barra
de proximidade vermelha. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `treasure-hunter` | `$2EBD` |
| `treasure-hunter-basic` | `$309B` |
| `treasure-hunter-mono` | `$2EE6` |
| `treasure-hunter-mono-basic` | `$30C4` |
| `treasure-hunter-sg6` | `$2EB8` |
| `treasure-hunter-sg6-basic` | `$3096` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  caçador que lê a posição do tesouro, os passos e o
  estado de inversão, bate na borda para inverter e
  desinverte ao achar o tesouro — fecha a cota de 4 pelo
  teclado e um tesouro pelo joystick 1, além de sonda,
  pausa, cota 6 e derrota por passos zerados:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
- Pasta completa com 40 itens.
