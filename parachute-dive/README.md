# Parachute Dive — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 569 da frente ZX 81 - MC 1000. O avião cruza o
topo rumo ao penhasco: salte, abra o paraquedas e guie até
pousar no bote salva-vidas — na água, o tubarão espera.

## Origem e troca declarada

O cogitado reservado da sequência era **“Prairiemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Parachute Dive**, de **Hung Ngo**, type-in para
  **ZX81 16K**;
- publicado na ***Sinclair Programs***, **março de 1984**,
  p. **44**;
- o corpo da edição confere a máquina e a mecânica:
  “Dive from the aeroplane, open your parachute and then
  make your way towards the lifeboat on the sea. If you
  fall into the water you will be eaten by sharks”, escrito
  para o ZX81 16K, com 10 saltos, penhasco à frente do
  avião e controles de saltar, abrir o paraquedas e guiar.
  Não é Spectrum nem ZX80.

Anti-duplicado: slug `parachute-dive`, título, autor e
fonte+edição+página foram conferidos nos 3 catálogos, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Parachute
Drop** (Sinclair Programs, outubro de 1983, p. 27), já
convertido, é outro programa, de outra edição e página.
A pasta reservada `cogitado-prairiemen-apprentice-rat/`
foi renomeada para `parachute-dive/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 pousos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O avião cruza o topo em direção ao **penhasco** da direita.
  **M** (ou fogo) salta do avião; **M** de novo abre o
  paraquedas; **O/P** (ou esquerda/direita do joystick 1)
  guia o saltador no ar, em queda livre e com o paraquedas
  aberto.
- Pouse no **bote salva-vidas**, que deriva devagar pelo mar.
  Cair na água é ser comido pelo **tubarão** que patrulha;
  chegar ao mar sem abrir o paraquedas também custa vida, e
  não saltar faz o avião bater no penhasco.
- **Nível fácil:** bote largo (5 casas), sem vento e 12
  saltos. **Normal:** bote de 4 casas, vento que empurra com
  o paraquedas aberto e 10 saltos — como no original de
  1984. **Difícil:** bote estreito (3 casas), avião e queda
  mais rápidos e 8 saltos.
- Pouso vale **100 + 25 por nível + 15 por casa de altura
  ganha ao abrir baixo**, mais **50** se pousar no centro do
  bote. Acabarem os saltos sem cumprir a cota encerra o jogo.
- **Cota:** 4 pousos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas, além de
  saltos restantes e vento (`SALTOS 11 VTO 0`).

## Adaptações declaradas

- Do original vêm o salto do avião antes do penhasco, a
  abertura do paraquedas, a guia até o bote salva-vidas, os
  tubarões na água e os 10 saltos do nível normal.
- O bote derivando, o tubarão patrulhando visível, o vento
  nos níveis normal/difícil, os pontos por abrir baixo e
  pousar no centro, os níveis fácil/difícil, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/parachute-dive.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `parachute-dive.wav` / `parachute-dive.cas` | `parachute-dive-basic.wav` / `parachute-dive-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `parachute-dive-mono.wav` / `parachute-dive-mono.cas` | `parachute-dive-mono-basic.wav` / `parachute-dive-mono-basic.cas` |
| SG6 em blocos | `parachute-dive-sg6.wav` / `parachute-dive-sg6.cas` | `parachute-dive-sg6-basic.wav` / `parachute-dive-sg6-basic.cas` |

Na CG6, céu azul, avião, paraquedas e bote amarelos,
penhasco e saltador vermelhos, mar verde. Na RG6, desenho
preto sobre fundo branco. Na SG6, os mesmos elementos em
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
| `parachute-dive` | `$35A1` |
| `parachute-dive-basic` | `$377F` |
| `parachute-dive-mono` | `$352D` |
| `parachute-dive-mono-basic` | `$370B` |
| `parachute-dive-sg6` | `$3125` |
| `parachute-dive-sg6-basic` | `$3303` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que salta
  perto do bote, abre o paraquedas e pousa guiando, cai na
  água de propósito, fecha a cota de 4 pousos pelo teclado,
  bate no penhasco, cai sem paraquedas, além de pausa, cota
  6, nível difícil e derrota pelo joystick 1:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
