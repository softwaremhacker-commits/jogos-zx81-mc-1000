# Cave Master — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 288 da frente ZX 81 - MC 1000. Entre na caverna,
atravesse as passagens até o ouro falso no fundo e fuja do
horror que ronda o escuro: cada passo gasta magia, e quando
ela acaba, a caverna vence.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Donkey”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Cave Master**, listagem **ZX81** de Tim Hartnell;
- livro ***Making the Most of Your ZX81*** (Reston, 1981),
  página **73**;
- o corpo da edição confere a mecânica: variante de Time
  Warp em que um horror — mago enlouquecido ou bruxa
  malvada — ronda a caverna, o nível de magia cai a cada
  passo, o tom da aura avisa o perigo e o objetivo é chegar
  ao ouro falso antes que a magia acabe, zapando o horror
  pelo caminho.

Anti-duplicado: slug `cave-master`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. Candidato descartado: Lunar
Landing, do mesmo livro, por colidir com o Lunar Lander já
convertido. A pasta reservada `the-goat-and-the-donkey/` foi
renomeada para `cave-master/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 cavernas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) solta o zap. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A caverna é uma grade 20×10 com paredes e duas passagens
  que mudam de lugar a cada caverna. Você entra embaixo, à
  esquerda; o **ouro falso** fica no fundo, em cima, à
  direita. Pegá-lo fecha a caverna (+500 mais 10 por magia
  restante).
- **Magia é o relógio:** andar gasta 1. Começa com
  **44/40/32** conforme o nível; se zerar antes do ouro,
  perde uma vida. **Cristais** verdes repõem **+8** de magia
  (+20 pontos); são 3 por caverna.
- O **horror** persegue você pelas passagens: **mago** nas
  cavernas ímpares, **bruxa** nas pares, andando a cada
  18/16/10 quadros conforme o nível. Se ele encostar, é
  zonk: perde uma vida e tenta a mesma caverna de novo.
- **Zap (M/fogo):** custa **3 de magia**, alcança distância
  até **4**, manda o horror para longe, atordoado (+30
  pontos). Longe demais, não gasta nada. A linha **AURA**
  mostra a distância até o horror — é o tom da aura do
  original.
- **Cota:** 4 cavernas (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cavernas/cota e vidas; as linhas
  de informação mostram caverna e magia (`CAV 1 MAGIA 38`) e
  aura e horror (`AURA 13 MAGO`).

## Adaptações declaradas

- O original é um jogo de sorte e tempo de tecla, quase sem
  tela; aqui a caverna virou grade explorável 20×10 com
  paredes, passagens móveis, cristais e perseguição — a
  magia que cai a cada passo, o tom da aura, o mago/bruxa
  alternando, o zap e o ouro falso vêm do corpo da edição.
- Cota de 4/6 cavernas, níveis, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cave-master.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cave-master.wav` / `cave-master.cas` | `cave-master-basic.wav` / `cave-master-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cave-master-mono.wav` / `cave-master-mono.cas` | `cave-master-mono-basic.wav` / `cave-master-mono-basic.cas` |
| SG6 em blocos | `cave-master-sg6.wav` / `cave-master-sg6.cas` | `cave-master-sg6-basic.wav` / `cave-master-sg6-basic.cas` |

Na CG6, caverna azul, paredes vermelhas, jogador e ouro
amarelos, cristais, entrada e mago verdes, bruxa vermelha.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da caverna
  20×10 são redesenhadas; a base da caverna é cacheada por
  rodada.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cave-master` | `$37CF` |
| `cave-master-basic` | `$39AD` |
| `cave-master-mono` | `$3773` |
| `cave-master-mono-basic` | `$3951` |
| `cave-master-sg6` | `$3735` |
| `cave-master-sg6-basic` | `$3913` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve a caverna por busca em largura sobre a grade,
  desvia do horror, zapa quando ele se aproxima e busca
  cristal com a magia baixa — fecha a cota de 4 cavernas pelo
  teclado e uma caverna pelo joystick 1, além de passo que
  gasta magia, zap longe sem custo, pausa, cota 6 e derrota
  por zonks repetidos:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
