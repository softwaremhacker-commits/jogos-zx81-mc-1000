# Screen Invert — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 326 da frente ZX 81 - MC 1000. A tela foi
embaralhada por inversões: restaure o negativo dela,
invertendo a linha e a coluna inteiras da casa do cursor —
enquanto um flash cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Goatherd”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (as
variantes “The Goat and the Goat-herd” e “The She-Goats and
the Goatherd” já serviram de cogitados em trocas anteriores
da frente). Pela regra de troca, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Screen Invert**, de **John Miller** (Farlington,
  Portsmouth), rotina curta para **ZX81**;
- publicado na ***Sinclair Programs***, **maio/junho de
  1982**, **página 33** — conferido no sumário e no corpo da
  edição, onde o título é “The ZX81 Screen Invert”;
- o corpo da edição confere a mecânica original: uma rotina
  em código de máquina que **inverte a tela inteira** do ZX81
  (1K ou mais, desde que 22 linhas tenham sido impressas),
  muito útil para explosões, letreiros e similares;
- na mesma edição, **Stopwatch** (p. 32) é programa de
  **ZX-80** no corpo da revista e foi descartado como
  substituto.

Anti-duplicado: slug `screen-invert`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Flip**, **Reversal** e **Pick Puzzle**, já
convertidos, são outros títulos, de outras fontes e outras
mecânicas. A pasta reservada `cogitado-goat-goatherd/` foi
renomeada para `screen-invert/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 telas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada tela mostra três quadros 5×4: à esquerda, a **tela
  original**; à direita, o **negativo** dela (casas acesas e
  escuras trocadas); no centro, a tela **embaralhada** por
  inversões. A barra embaixo conta as casas já certas e a
  linha `INV … CERTAS …` mostra as inversões restantes.
- **O/P** e **A/Z** movem o cursor no quadro central e **M**
  (ou fogo) **inverte a cruz inteira** da casa: a linha e a
  coluna completas trocam aceso↔escuro. No joystick 1, as
  direções e o fogo fazem o mesmo. A tela fecha quando o
  centro fica igual ao negativo da direita — sempre há
  solução, pois o embaralhamento parte do próprio negativo.
- **Nível fácil:** 3 embaralhos, 10 inversões, 60 s.
  **Normal:** 5 embaralhos, 11 inversões, 50 s.
  **Difícil:** 7 embaralhos, 12 inversões, 40 s.
- Restaurar a tela vale **100 + 25 por nível + segundos e
  inversões restantes**; estourar as inversões ou o tempo
  custa uma vida.
- O **flash** cruza o topo de tempos em tempos (aviso “FLASH
  VEM!”); se chegar ao fim antes de você fechar a tela, rouba
  **5 s** do relógio. Uma lâmpada anda sobre a moldura.
- **Cota:** 6 telas (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, telas/cota e vidas, o número de
  embaralhos do nível e o tempo com as telas fechadas
  (`TEMPO 34 TELAS 0`).

## Adaptações declaradas

- O original é um utilitário de inversão de tela, sem jogo:
  aqui a inversão vira o quebra-cabeça — restaurar o negativo
  invertendo cruzes (linha + coluna) dentro de um orçamento de
  inversões. As três miniaturas, as molduras, a barra de casas
  certas, as prateleiras e a lâmpada são desenhos próprios.
- Os embaralhos por nível, o flash que rouba tempo, o relógio
  por tela, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/screen-invert.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `screen-invert.wav` / `screen-invert.cas` | `screen-invert-basic.wav` / `screen-invert-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `screen-invert-mono.wav` / `screen-invert-mono.cas` | `screen-invert-mono-basic.wav` / `screen-invert-mono-basic.cas` |
| SG6 em blocos | `screen-invert-sg6.wav` / `screen-invert-sg6.cas` | `screen-invert-sg6-basic.wav` / `screen-invert-sg6-basic.cas` |

Na CG6, fundo azul, casas acesas amarelas, casas escuras
azuis com contorno vermelho, molduras vermelhas e cursor
verde/vermelho com miolo da cor contrária. Na RG6, casas
acesas pretas e escuras brancas com contorno, sobre fundo
branco. Na SG6, casas acesas e molduras amarelas e escuras
pretas em blocos sobre fundo preto (a cor SG6 é por byte,
então a casa escura preta não tinge as vizinhas), com o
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
| `screen-invert` | `$37B2` |
| `screen-invert-basic` | `$3990` |
| `screen-invert-mono` | `$375D` |
| `screen-invert-mono-basic` | `$393B` |
| `screen-invert-sg6` | `$35BB` |
| `screen-invert-sg6-basic` | `$3799` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  tabuleiro e o alvo publicados em memória, resolve cada tela
  por eliminação de Gauss em GF(2) e joga as inversões pelo
  teclado/joystick, espera o flash cruzar e roubar tempo,
  fecha a cota de 6 telas pelo teclado, gasta as inversões de
  propósito, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
