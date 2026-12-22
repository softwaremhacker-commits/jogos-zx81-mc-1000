# Alphabetical Sorting — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 313 da frente ZX 81 - MC 1000. A rotina de
ordenação alfabética vira jogo: uma lista de palavras
embaralhada, trocas de pares vizinhos e um orçamento de
movimentos para deixar tudo em ordem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man, the Boy
and the Donkey”** (fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Alphabetical Sorting**, de **Michael Horton**
  (St Edmond's Junior School, Canterbury);
- revista ***Sinclair Programs***, edição de
  **setembro/outubro de 1982**, página **46** (no sumário,
  “Alphabet Sort”);
- o corpo da edição confere: é uma rotina de ordenação
  alfabética do vetor `A$`, ajustável ao número de
  elementos, apresentada pelo autor como a ordenação mais
  rápida que ele conhecia para o ZX-81.

Anti-duplicado: slug `alphabetical-sorting`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo a
variante `alphabet-sort` do sumário — livres.
**Alphabetical Disorder**, **Alphabet Game**, **Alphabet
Chart**, **Alphabet Timer** e **Alphabet Invaders** são
outros programas, já convertidos. Candidatos descartados na
varredura da mesma edição: Clearance, Generate/Graphic
Generator, Amaze/Maze e Rocket Attack (o corpo da edição
prova que são de Spectrum, apesar do sumário). A pasta
reservada `the-man-the-boy-and-the-donkey/` foi renomeada
para `alphabetical-sorting/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 listas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A lista tem **6** palavras (fácil), **7** (normal) ou
  **8** (difícil), com iniciais distintas, embaralhadas.
  **A/Z** (ou cima/baixo do joystick 1) escolhe o **par
  vizinho** marcado com `>` em vermelho; **M** (ou fogo)
  **troca** o par. Palavra já no lugar certo ganha `*`.
- **O/P** (ou esquerda/direita do joystick 1) é a **dica**:
  o cursor pula para um par invertido, ao custo de **1
  movimento**, com recarga curta.
- O orçamento de movimentos é o número de **inversões**
  da lista mais a folga do nível (**8** fácil, **5**
  normal, **3** difícil) — ordenar só com trocas boas
  sempre cabe. Troca que reduz as inversões vale **+10**;
  troca ruim só gasta movimento. A linha de informação
  mostra inversões e movimentos restantes
  (`INV 9 MOV 16`).
- Lista ordenada vale **100 + 10 por movimento que
  sobrou**. Sem movimentos antes de ordenar, perde-se uma
  vida.
- **Cota:** 4 listas (padrão) ou 6, com conjuntos de
  palavras que giram a cada rodada. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, listas/cota e vidas.

## Adaptações declaradas

- Do original vêm a ordenação alfabética de uma lista de
  textos e a ideia de ajustar o tamanho da lista. As
  palavras em português, o embaralhamento, as trocas de
  pares vizinhos, a contagem de inversões, o orçamento de
  movimentos com folga por nível, a dica paga, os níveis,
  a cota de 4/6 listas, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/alphabetical-sorting.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabetical-sorting.wav` / `alphabetical-sorting.cas` | `alphabetical-sorting-basic.wav` / `alphabetical-sorting-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alphabetical-sorting-mono.wav` / `alphabetical-sorting-mono.cas` | `alphabetical-sorting-mono-basic.wav` / `alphabetical-sorting-mono-basic.cas` |
| SG6 em blocos | `alphabetical-sorting-sg6.wav` / `alphabetical-sorting-sg6.cas` | `alphabetical-sorting-sg6-basic.wav` / `alphabetical-sorting-sg6-basic.cas` |

Na CG6, papel azul, textos amarelos e par escolhido
vermelho. Na RG6, textos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas da lista alteradas
  (troca, cursor ou dica) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alphabetical-sorting` | `$307F` |
| `alphabetical-sorting-basic` | `$325D` |
| `alphabetical-sorting-mono` | `$30A2` |
| `alphabetical-sorting-mono-basic` | `$3280` |
| `alphabetical-sorting-sg6` | `$31AB` |
| `alphabetical-sorting-sg6-basic` | `$3389` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  ordena a lista trocando pares vizinhos invertidos —
  fecha a cota de 4 listas pelo teclado e ordena pelo
  joystick 1, além de dica paga apontando par invertido,
  pausa, cota 6 e derrota por movimentos zerados:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
