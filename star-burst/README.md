# Star-Burst — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 300 da frente ZX 81 - MC 1000. Um botão só:
soltar deriva a nave para a esquerda, segurar empurra
para a direita — desvie das estrelas que rolam, passe
raspando para pontuar e colete o cristal.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Star-Burst**, de **Tim Hartnell**, listagem **ZX81**
  (1K) em ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, **1982**; copyright UK
  1981), **pp. 60–61**, capítulo Arcade Games;
- o corpo do livro confere a mecânica: é o **Swarm II**,
  ainda em 1K, com detecção de colisão, trava nas bordas
  e placar; a tecla **M** é o único controle — solta, a
  nave deriva para a esquerda; segurada, move para a
  direita (+2); as estrelas rolam com `SCROLL`, bater
  numa estrela encerra o jogo e mostra o placar, e
  **acima de 300 é bom**.

Anti-duplicado: slug `star-burst`, título e fonte
livro+ano+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (**Swarm** e
**Swarm-Storm**, do mesmo capítulo, são outros programas;
**Starblasters** e **Starbuster**, já convertidos, são
outros jogos). A pasta reservada `the-cat-and-the-dog/`
foi renomeada para `star-burst/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (300 ou 500 de distância), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **Um botão só**, como no original: **soltar** deriva a
  nave **1 casa para a esquerda** a cada passo;
  **segurar M** (ou o fogo do joystick 1) empurra
  **2 casas para a direita**. As bordas de nebulosa travam
  a nave. As **estrelas** descem rolando; bater numa custa
  uma vida (com breve invulnerabilidade piscando).
- A **distância** sobe **5 por passo** e vale o mesmo em
  pontos. Passar **raspando** numa estrela (casa ao lado)
  vale **+10**; o **cristal** que desce de tempos em
  tempos vale **+50** ao ser coletado; a **estrela
  explosiva** vermelha, de tempos em tempos, ocupa
  **duas casas** — desvie mais largo.
- **Nível fácil:** 1 estrela por linha, passo mais lento.
  **Normal:** 2 por linha. **Difícil:** 3 por linha e
  passo mais rápido.
- **Cota:** 300 (padrão, o “acima de 300 é bom” do livro)
  ou 500 de distância. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, distância/cota e vidas, o nível
  com o lembrete do botão e `DIST … RAS …` (rasantes),
  com barra de progresso e marca da metade.

## Adaptações declaradas

- Do original vêm o botão único **M** (soltar deriva à
  esquerda, segurar +2 à direita), as estrelas rolando,
  a trava nas bordas, a colisão que encerra a tentativa
  e o placar com a marca dos 300 — aqui, a cota padrão.
- Cristal coletável (+50, nasce alinhado à classe de
  casas alcançável pela nave, pois −1 e +2 são o mesmo
  passo módulo 3), rasante (+10), estrela explosiva
  larga, distância em pontos, vidas, cota 300/500 e
  níveis são acréscimos do padrão da frente.
- Controles do MC-1000 (M ou fogo do joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-burst.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-burst.wav` / `star-burst.cas` | `star-burst-basic.wav` / `star-burst-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-burst-mono.wav` / `star-burst-mono.cas` | `star-burst-mono-basic.wav` / `star-burst-mono-basic.cas` |
| SG6 em blocos | `star-burst-sg6.wav` / `star-burst-sg6.cas` | `star-burst-sg6-basic.wav` / `star-burst-sg6-basic.cas` |

Na CG6, espaço azul, estrelas amarelas, nave e explosiva
vermelhas, cristal e nebulosas verdes. Na RG6, desenhos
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
| `star-burst` | `$3338` |
| `star-burst-basic` | `$3516` |
| `star-burst-mono` | `$330B` |
| `star-burst-mono-basic` | `$34E9` |
| `star-burst-sg6` | `$31B0` |
| `star-burst-sg6-basic` | `$338E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o campo de estrelas, deriva e empurra, desvia até fechar
  a cota de 300 pelo teclado (coletando o cristal e
  passando raspando), bate de propósito até a derrota no
  difícil, além de pausa, cota 500 e colisão pelo
  joystick 1:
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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
