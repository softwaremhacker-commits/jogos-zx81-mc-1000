# Blackboard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 345 da frente ZX 81 - MC 1000. A tela vira um
quadro negro: trace com o giz, nas oito direções, todos os
pontos do desenho modelo antes que a sineta toque — e sem
borrar o quadro além do limite.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Blackboard**, type-in **ZX81 16K** de **Ian Rodgers**;
- revista ***ZX Computing***, edição de **dezembro de
  1984/janeiro de 1985**, página **152**;
- o corpo da edição confere a mecânica: usar a tela da TV
  como quadro negro, com a tela invertida e o giz desenhando
  os quadros sobre ela; as oito direções são fornecidas com
  checagem das bordas da tela, há modo de apagar (rubout)
  seguindo a direção, parar de apagar, recomeçar do zero e
  parar o cursor piscante.

Anti-duplicado: slug `blackboard`, título, variantes com e
sem hífen (`black-board`) e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados: Match
Fishing (o corpo da *Sinclair Programs* de fevereiro de 1984,
p. 62, prova que é de Spectrum 16K, apesar do sumário) e
Caterpillar 2 (parente do Caterpillar já convertido). A pasta
reservada `cogitado-lion-horse/` foi renomeada para
`blackboard/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 quadros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o giz para a esquerda/direita e **A/Z** para
  cima/baixo; combinando as teclas, o giz anda nas **oito
  direções**, como no original. No joystick 1, as direções
  fazem o mesmo. **M** (ou fogo) alterna entre **giz** e
  **borracha**.
- Cada quadro traz um desenho modelo em pontos vermelhos —
  **casa, sol, barco, árvore, peixe, estrela, flor e trem**,
  nessa ordem. Passar o giz sobre um ponto do modelo o traça
  (+15 pontos); traçar todos fecha o quadro (+200 mais 2 por
  segundo restante).
- Giz fora do modelo vira **borrão** (−2 pontos). A borracha
  apaga só o borrão (+2 pontos), nunca o desenho traçado.
  Passar do limite de borrões do nível — **20/14/8** conforme
  fácil/normal/difícil — deixa o quadro sujo demais e custa
  uma vida.
- A **sineta** marca o tempo de cada quadro: **120/90/60
  segundos** conforme o nível. O tempo acabar também custa
  uma vida, e o mesmo desenho recomeça.
- **Cota:** 6 quadros (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as linhas de
  informação mostram o desenho e o traçado (`CASA 21/41`) e
  tempo, borrões e modo (`T115 B0/20 GIZ`).

## Adaptações declaradas

- O original é um programa de desenho livre; aqui ele virou
  partida solo curta: desenhos modelo de pontos para traçar,
  borrão fora do modelo com limite por nível, borracha que
  apaga só o borrão, sineta com tempo por nível, cota de 6/10
  quadros, níveis, vidas, pontos e bônus — acréscimos do
  padrão da frente. Do original vêm o quadro negro de tela
  invertida, o giz nas oito direções com checagem das bordas
  e o apagar seguindo a direção.
- Os oito desenhos são traçados próprios, feitos de segmentos
  retos sobre a grade 20×10.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/blackboard.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `blackboard.wav` / `blackboard.cas` | `blackboard-basic.wav` / `blackboard-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `blackboard-mono.wav` / `blackboard-mono.cas` | `blackboard-mono-basic.wav` / `blackboard-mono-basic.cas` |
| SG6 em blocos | `blackboard-sg6.wav` / `blackboard-sg6.cas` | `blackboard-sg6-basic.wav` / `blackboard-sg6-basic.cas` |

Na CG6, quadro verde, giz e textos amarelos, modelo e cursor
vermelhos, borracha e bandeja de giz azuis. Na RG6, desenhos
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
| `blackboard` | `$364B` |
| `blackboard-basic` | `$3829` |
| `blackboard-mono` | `$3604` |
| `blackboard-mono-basic` | `$37E2` |
| `blackboard-sg6` | `$36AE` |
| `blackboard-sg6-basic` | `$388C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade do quadro e traça o desenho modelo pelo caminho mais
  barato (evitando borrão) — fecha a cota de 6 quadros pelo
  teclado e um quadro pelo joystick 1, além de diagonal com
  borrão, borracha apagando o borrão, pausa, cota 10 e derrota
  por quadro sujo:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
