# Beasts on the Steps — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 307 da frente ZX 81 - MC 1000. Gatos e cães
alternados numa escada, com dois degraus vazios no fim:
mova um par vizinho para os vazios, de novo e de novo,
até uma espécie ficar toda no topo e a outra depois dela.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kid and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Beasts on the Steps**, de **Ian Stewart e Robin
  Jones**, type-in ZX81 em ***Computer Puzzles for
  Spectrum & ZX81*** (Shiva, 1982), capítulo 15,
  página 43;
- o corpo da edição confere a mecânica: cinco gatos e
  cinco cães sentados numa escada de 12 degraus,
  alternados, com os dois últimos degraus vazios;
  move-se qualquer par vizinho para o espaço vazio,
  repetindo até os cinco gatos ficarem no topo, depois
  os cinco cães, e os dois últimos degraus vazios. A
  versão ZX81 vem antes da seção só-Spectrum do livro
  (capítulos 16–19), que não foi usada.

Anti-duplicado: slug `beasts-on-the-steps`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. O primeiro
substituto cogitado, Ecological Chain (capítulo 12 do
mesmo livro), já estava reivindicado por outro conversor
da mesma sequência e foi abandonado. A pasta reservada
`the-kid-and-the-wolf/` foi renomeada para
`beasts-on-the-steps/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 escadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o cursor do par (as setas sobre dois
  degraus vizinhos), **A/Z** salta ao par válido vizinho
  (dois animais, dando a volta na escada) e **M** (ou
  fogo) move o par para os dois degraus vazios, na mesma
  ordem. No joystick 1, as direções e o fogo fazem o
  mesmo. Par com degrau vazio não move (“PAR COM
  VAZIO!”) e não gasta movimento.
- **Nível:** fácil 3 gatos e 3 cães em 8 degraus, limite
  de **7 movimentos** (mínimo 4); normal 4 e 4 em 10
  degraus, limite **8** (mínimo 5); difícil 5 e 5 em 12
  degraus, como no original, limite **9** (mínimo 6).
- A espécie do topo **alterna** a cada escada: na
  primeira os gatos vão ao topo, na segunda os cães, e
  assim por diante — a linha de informação mostra a meta
  (`3 GATOS NO TOPO`) e movimentos/par (`MOV 2/7 PAR 6`).
- Animal que chega à zona certa rende 20 pontos (só
  recorde novo de animais certos, para não farmar
  indo e voltando). Escada certa vale 300 mais 50 por
  movimento restante. Estourar o limite custa uma vida.
  São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **Cota:** 2 escadas (padrão) ou 3.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, escadas/cota e vidas.

## Adaptações declaradas

- No original são sempre 5 gatos e 5 cães, gatos no topo
  e sem limite de movimentos; aqui o nível varia o
  tamanho da escada, há limite de movimentos (mínimo
  conhecido mais 3), a espécie do topo alterna, e entram
  cursor de par, salto ao par válido, níveis, vidas,
  pontos, cota e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm a escada, os
  animais alternados, os dois degraus vazios no fim, o
  movimento do par vizinho para os vazios e a meta de
  separar as espécies com os vazios de volta ao fim.
- O número do degrau digitado do original virou cursor
  O/P+A/Z ou joystick 1, com as setas sobre o par.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/beasts-on-the-steps.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `beasts-on-the-steps.wav` / `beasts-on-the-steps.cas` | `beasts-on-the-steps-basic.wav` / `beasts-on-the-steps-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `beasts-on-the-steps-mono.wav` / `beasts-on-the-steps-mono.cas` | `beasts-on-the-steps-mono-basic.wav` / `beasts-on-the-steps-mono-basic.cas` |
| SG6 em blocos | `beasts-on-the-steps-sg6.wav` / `beasts-on-the-steps-sg6.cas` | `beasts-on-the-steps-sg6-basic.wav` / `beasts-on-the-steps-sg6-basic.cas` |

Na CG6, céu azul, gatos, nuvens, sol e textos amarelos,
cães, setas e casinha vermelhos, degraus e solo verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `beasts-on-the-steps` | `$375E` |
| `beasts-on-the-steps-basic` | `$393C` |
| `beasts-on-the-steps-mono` | `$36BF` |
| `beasts-on-the-steps-mono-basic` | `$389D` |
| `beasts-on-the-steps-sg6` | `$34E0` |
| `beasts-on-the-steps-sg6-basic` | `$36BE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve a escada por busca em largura (BFS) sobre os
  degraus lidos da memória — fecha a cota de 2 escadas
  pelo teclado (gatos e depois cães no topo) e uma
  escada pelo joystick 1, além de cursor nos limites,
  par com vazio, salto ao par válido, pausa, cota 3 e
  derrota por limite de movimentos:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
