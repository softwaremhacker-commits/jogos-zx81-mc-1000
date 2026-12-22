# Bounce-a-Pic — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 315 da frente ZX 81 - MC 1000. Um cursor que nunca
para de quicar e dançar pela tela desenha com o próprio
rastro: guie a direção dele e pinte todas as casas da
figura-alvo antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Old Man and His
Sons”** (fábula de Esopo, o feixe de varas). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **Bounce-a-Pic**, type-in **ZX81 1K**, de *The Gateway
  Guide to the ZX-81 and ZX-80*, de **Mark Charlton**
  (Interface);
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **8**;
- o corpo da edição confere a mecânica: escrito para rodar
  num ZX81 de 1K, o programa desenha figuras com uma
  diferença — o cursor já está quicando e dançando pela tela
  antes de qualquer entrada, e a direção dele é guiada pelas
  teclas de cursor 5, 6, 7 e 8, deixando o rastro do desenho
  por onde passa.

Anti-duplicado: slug `bounce-a-pic`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo da edição: Climber (já convertido,
edição Unicorn), Ol' Faithful e Wizard Wiz (o corpo prova
que são programas de ZX80), Cover the Box (é o Shut the Box,
já convertido), Word Puzzler (caça-palavras, já convertido
como Wordsquare) e Fire Brigade (o título do sumário não
existe no corpo: a página 28 traz Memory e Fire Escape). A
pasta reservada `cogitado-old-man-sons/` foi renomeada para
`bounce-a-pic/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 figuras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O cursor **quica sozinho** pela tela de 20×10, rebatendo
  nas bordas, e pinta por onde passa. **O/P** fixa o sentido
  horizontal e **A/Z** o vertical (no joystick 1, as
  direções fazem o mesmo): guiar é escolher para onde ele
  quica, nunca pará-lo.
- **M** (ou fogo) levanta e abaixa a **caneta**: com ela
  levantada o cursor atravessa sem pintar, para reposicionar
  sem gastar rastro.
- **Figuras-alvo** próprias, nesta ordem: **casa** (38
  casas), **barco** (53) e **coração** (76), marcadas por
  pontinhos. Casa do alvo pintada vale **10 pontos**; rastro
  fora do alvo vale 1 na primeira passagem. Três **estrelas**
  sorteadas por figura valem **50 pontos e +60 de tempo**.
- O **tempo** por figura é 900/700/500 passos conforme o
  nível, e o cursor anda mais rápido nos níveis altos.
  Completar a figura vale **500 mais metade do tempo
  restante**; o tempo esgotar custa uma vida e a figura
  recomeça.
- **Cota:** 2 figuras (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, figuras/cota e vidas; as linhas
  de informação mostram a figura e o progresso
  (`CASA 12/38`) e o tempo com o estado da caneta
  (`TEMPO 883 CAN`).

## Adaptações declaradas

- O original é um programa de desenho livre; aqui ele virou
  partida solo curta do padrão da frente: figuras-alvo para
  pintar, tempo por figura, estrelas de bônus, caneta que
  levanta e abaixa, cota de 2/3 figuras, níveis, vidas,
  pontos e bônus são acréscimos declarados. Do original vêm
  o cursor que já quica e dança antes de qualquer entrada, a
  direção guiada pelas teclas de cursor e o desenho pelo
  rastro.
- As figuras casa/barco/coração são desenho próprio, assim
  como o cursor, as estrelas e os textos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bounce-a-pic.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bounce-a-pic.wav` / `bounce-a-pic.cas` | `bounce-a-pic-basic.wav` / `bounce-a-pic-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bounce-a-pic-mono.wav` / `bounce-a-pic-mono.cas` | `bounce-a-pic-mono-basic.wav` / `bounce-a-pic-mono-basic.cas` |
| SG6 em blocos | `bounce-a-pic-sg6.wav` / `bounce-a-pic-sg6.cas` | `bounce-a-pic-sg6-basic.wav` / `bounce-a-pic-sg6-basic.cas` |

Na CG6, fundo azul, alvos e cursor amarelos, casas pintadas
vermelhas, rastro e estrelas verdes. Na RG6, desenhos pretos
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
| `bounce-a-pic` | `$2ECF` |
| `bounce-a-pic-basic` | `$30AD` |
| `bounce-a-pic-mono` | `$2E90` |
| `bounce-a-pic-mono-basic` | `$306E` |
| `bounce-a-pic-sg6` | `$2F68` |
| `bounce-a-pic-sg6-basic` | `$3146` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, guia o cursor ao alvo não pintado mais próximo e
  fecha a cota de 2 figuras pelo teclado e uma figura pelo
  joystick 1, além de caneta que levanta/abaixa, Q inerte,
  pausa, cota 3 e derrota por tempo esgotado:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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
