# 3D Hunt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 280 da frente ZX 81 - MC 1000. Um fugitivo se
esconde dentro de um cubo de 9×9×9: palpite linha, coluna e
profundidade, leia o relatório de letras e capture-o antes
que os palpites acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Shadow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **3-D Hunt**, type-in **ZX81 1K** de **Paul Allen**, de
  Wigan (Greater Manchester);
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **20**;
- o corpo da edição confere a mecânica: o mostrador é um
  tabuleiro numerado 9×9 representando a frente do cubo, com
  uma faixa embaixo para a profundidade (a ponta direita é a
  frente do cubo); são 729 posições possíveis; entra-se um
  número para a linha, outro para a coluna e um terceiro para
  a profundidade, e três letras mostram a posição relativa do
  fugitivo — um relatório **NWF**, por exemplo, indica que
  linha e coluna devem ser menores e a profundidade maior
  (o F final é “na frente”); letra que não aparece significa
  eixo já certo; um quadrado preto mostra que o fugitivo foi
  achado, com o número de tentativas usadas.

Anti-duplicado: slug `3d-hunt`, variantes `3-d-hunt`/`hunt*`,
título e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres (distinto de Hunt the Thimble, Memory Game e
Concentration, já convertidos). A pasta reservada
`the-dog-and-the-shadow/` foi renomeada para `3d-hunt/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 capturas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe o eixo (**LINHA**, **COLUNA** ou **PROF**),
  **A/Z** muda o valor de 1 a 9 e **M** (ou fogo) dá o
  palpite. No joystick 1, as direções e o fogo fazem o mesmo.
  O marcador cruza o tabuleiro 9×9 da frente do cubo e a
  faixa de profundidade embaixo (esquerda = fundo, direita =
  frente); palpites anteriores ficam marcados no tabuleiro.
- Depois de cada palpite, o **relatório** diz para onde
  corrigir: **N/S** linha menor/maior, **W/E** coluna
  menor/maior, **B/F** profundidade menor (fundo)/maior
  (frente). Letra ausente = aquele eixo já está certo, como
  no original. Cada eixo certo vale 10 pontos.
- **Limite de palpites** por fugitivo conforme o nível:
  **9** (fácil), **7** (normal) ou **5** (difícil). Capturar
  vale 200 mais 50 por palpite restante; estourar o limite
  faz o fugitivo escapar e custa uma vida.
- **Cota:** 2 capturas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, capturas/cota e vidas; as linhas
  de informação mostram o palpite atual (`LIN5 COL5 PROF5`)
  e palpites/restantes com o relatório (`PALP1 REST8 SF`).

## Adaptações declaradas

- No original digitam-se os três números; aqui usam-se
  seletores de eixo/valor (O/P/A/Z, M ou joystick 1), com o
  marcador no tabuleiro e na faixa de profundidade.
- Limite de palpites por nível, cota de 2/3 capturas, vidas,
  pontos por eixo certo, bônus, histórico de palpites no
  tabuleiro e o cubo decorativo são acréscimos do padrão da
  frente para partida solo curta. Do original vêm o cubo
  9×9×9 de 729 posições, o tabuleiro da frente com a faixa
  de profundidade, o relatório de três letras com a letra
  ausente indicando eixo certo e a contagem de tentativas.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/3d-hunt.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `3d-hunt.wav` / `3d-hunt.cas` | `3d-hunt-basic.wav` / `3d-hunt-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `3d-hunt-mono.wav` / `3d-hunt-mono.cas` | `3d-hunt-mono-basic.wav` / `3d-hunt-mono-basic.cas` |
| SG6 em blocos | `3d-hunt-sg6.wav` / `3d-hunt-sg6.cas` | `3d-hunt-sg6-basic.wav` / `3d-hunt-sg6-basic.cas` |

Na CG6, fundo azul, casas do tabuleiro verdes e amarelas,
moldura do cubo vermelha e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `3d-hunt` | `$331E` |
| `3d-hunt-basic` | `$34FC` |
| `3d-hunt-mono` | `$32BE` |
| `3d-hunt-mono-basic` | `$349C` |
| `3d-hunt-sg6` | `$32B0` |
| `3d-hunt-sg6-basic` | `$348E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que faz
  busca binária nos três eixos usando só o relatório de
  letras — fecha a cota de 2 capturas pelo teclado e uma
  captura pelo joystick 1, além de troca de eixo/valor, Q
  inerte, pausa, cota 3 e derrota repetindo palpite provado
  errado até o fugitivo escapar de todas as vidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
