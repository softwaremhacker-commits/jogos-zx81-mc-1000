# Sketch Pad — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 376 da frente ZX 81 - MC 1000. Na prancheta, cada
desenho aparece só como pontos-guia: leve o lápis de ponto em
ponto e carimbe todos antes que o tempo e a tinta acabem,
enquanto a borracha cruza a tela roubando segundos. Completar
a cota de desenhos enche o caderno.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Princess and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Sketch Pad**, de **Daniel Haywood**, type-in **ZX81**;
- publicado na ***ZX Computing***, **outubro/novembro de
  1982**, **p. 115**;
- o índice de type-ins da revista (The Type Fantastic)
  classifica a entrada como utilitário ZX81 em BASIC
  (`[U/1/B]`, em que 1 = ZX81, distinto de 0 = ZX80 e
  S = Spectrum) — ou seja, há edição ZX81 confirmada.

Anti-duplicado: slug `sketch-pad`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
`sketch pad`, `sketch-pad` e `sketchpad` — livres
(**Etch-a-Sketch** e **Sketcher**, de outras fontes, são
jogos distintos). Candidatos descartados conferindo o corpo
e o índice da edição: **Tourist Trap** (ZX Computing, verão
de 1982, pp. 38-41) é aventura ZX80 de 4K, **Sketchpad**
(idem, p. 90) e **Shift** (idem, p. 103) são ZX80, e
**Colourthello** (agosto/setembro de 1982, p. 75) é
Spectrum. A pasta reservada `cogitado-princess-rat/` foi
renomeada para `sketch-pad/` só após confirmar que o destino
não existia; nenhum outro conversor da sequência 376
reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública
(prancheta de desenho), com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 desenhos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra o nome do desenho (`DESENHO CASA`), o
  tempo e a tinta (`TEMPO 45 TINTA 6`), a prancheta com os
  **pontos-guia** do desenho, o **lápis** (cursor), um
  pássaro voando no alto e, embaixo, as barras de **pontos**
  carimbados e de **tinta** restante.
- **O/P** e **A/Z** movem o lápis pela prancheta e **M** (ou
  fogo) **carimba** o ponto. Carimbar um guia vale **10
  pontos**; carimbar fora do guia gasta **1 de tinta**;
  carimbar ponto já pintado não gasta nada. Completar o
  desenho vale **50 + 25 por nível + segundos restantes**.
- **Nível A:** fácil tem **6 pontos**, 6 de tinta e 45 s;
  normal, **8 pontos**, 5 de tinta e 35 s; difícil, **10
  pontos**, 4 de tinta, 25 s e os guias piscando. As figuras
  rodam entre casa, barco, estrela, árvore, peixe e foguete.
- A **borracha** cruza o alto da tela de tempos em tempos e
  **rouba 5 segundos** ao chegar do outro lado. Ficar sem
  tinta ou sem tempo custa uma vida.
- **Cota:** 6 desenhos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas.

## Adaptações declaradas

- O original é uma prancheta livre de desenho; aqui ela
  virou jogo de carimbar pontos-guia de figuras, com tinta,
  tempo, borracha que rouba segundos, níveis, vidas, pontos,
  cota e bônus — acréscimos do padrão da frente para partida
  solo curta. Do original vêm a prancheta e o ato de desenhar
  ponto a ponto na tela do ZX81.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sketch-pad.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sketch-pad.wav` / `sketch-pad.cas` | `sketch-pad-basic.wav` / `sketch-pad-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sketch-pad-mono.wav` / `sketch-pad-mono.cas` | `sketch-pad-mono-basic.wav` / `sketch-pad-mono-basic.cas` |
| SG6 em blocos | `sketch-pad-sg6.wav` / `sketch-pad-sg6.cas` | `sketch-pad-sg6-basic.wav` / `sketch-pad-sg6-basic.cas` |

Na CG6, céu e papel azuis, moldura e lápis amarelos, guias
e borracha vermelhos, pontos pintados, colinas e chão
verdes. Na RG6, desenhos pretos sobre fundo branco, com o
papel branco dentro da moldura preta. Na SG6, os mesmos
elementos em blocos sobre fundo preto (papel preto, moldura
e lápis azuis, guias vermelhos, pintados verdes), com o
placar também em blocos.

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
| `sketch-pad` | `$34C2` |
| `sketch-pad-basic` | `$36A0` |
| `sketch-pad-mono` | `$3465` |
| `sketch-pad-mono-basic` | `$3643` |
| `sketch-pad-sg6` | `$34A7` |
| `sketch-pad-sg6-basic` | `$3685` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  pontos-guia da grade, leva o lápis a cada um e carimba —
  fecha a cota de 6 desenhos pelo teclado e um desenho pelo
  joystick 1, além de carimbo fora do guia gastando tinta,
  borracha roubando tempo, tempo esgotado, pausa, cota 10,
  difícil e derrota sem tinta:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
