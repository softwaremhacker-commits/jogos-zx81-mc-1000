# The Unprintable Characters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 351 da frente ZX 81 - MC 1000. O painel mostra
`CHR$ NNN` e você escolhe, entre quatro cartões, o que esse
código imprime no ZX81 — enquanto o borrão cruza o topo para
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bee and the
Dove”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **The Unprintable Characters**, de **Michael W. Schultz**,
  type-in para **ZX81/TS1000**;
- publicado na ***SYNC***, vol. **3**, nº **1**,
  **janeiro/fevereiro de 1983**, **p. 48**;
- o corpo da edição confere o tema: o artigo ilustra o poder
  da função `CHR$`, cujo argumento é um código de 0 a 255 —
  todo o conjunto de caracteres, palavras-chave e tokens do
  ZX81. Os códigos não usados (67–111, 122–125 e 195) aparecem
  como `?`; os inversos de 128–191 não entram pelo teclado; e
  os códigos de cursor 112–115 servem para comparar teclas de
  cursor que não vão para a tela.

Anti-duplicado: slug `the-unprintable-characters`, título e
fonte (revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado por armadilha de sumário: **Fire Brigade**
(Sinclair Programs, julho/agosto de 1982, p. 28) é, no corpo
da edição, o **Fire Escape** já convertido. A pasta reservada
`cogitado-bee-dove/` foi renomeada para
`the-unprintable-characters/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo. Os códigos usados são os do
conjunto de caracteres do ZX81 (dígitos 28–37, letras 38–63,
símbolos, inversos 128–191, `RND` 64, cursor 112, `NEWLINE`
118, tokens como `CHR$` 211 e `PRINT` 245, não usado 70 = `?`).

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra **`CHR$ NNN`** no painel, uma
  interrogação grande entre a pilha de papel e a impressora,
  a cabeça de impressão andando no topo e **quatro cartões**
  com o que o código imprime: um certo e três de outros
  códigos do mesmo nível. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** letras e dígitos (38=A, 33=5, 50=M, 37=9,
  63=Z, 28=0), 30 s por pergunta. **Normal:** símbolos e
  inversos (21=+, 23=*, 13=$, 166=INV A, 20==, 178=INV M),
  25 s. **Difícil:** tokens, cursor e não usados (64=RND,
  70=?, 245=PRINT, 211=CHR$, 118=NEWLINE, 112=CIMA), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- O **borrão** cruza o topo de tempos em tempos (aviso
  “BORRAO VEM!”); se chegar à impressora antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; o painel
  mostra o código e `TEMPO n ACERT n`.

## Adaptações declaradas

- O artigo original é uma demonstração do `CHR$`, não um
  jogo: virar quiz de quatro cartões, com pilha de papel,
  impressora, cabeça de impressão, interrogação grande e
  borrão que rouba tempo, é adaptação declarada desta
  conversão. Do original vêm o `CHR$` de 0 a 255, os códigos
  não usados mostrados como `?`, os inversos que não entram
  pelo teclado e os códigos de cursor.
- Relógio por pergunta, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-unprintable-characters.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-unprintable-characters.wav` / `the-unprintable-characters.cas` | `the-unprintable-characters-basic.wav` / `the-unprintable-characters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-unprintable-characters-mono.wav` / `the-unprintable-characters-mono.cas` | `the-unprintable-characters-mono-basic.wav` / `the-unprintable-characters-mono-basic.cas` |
| SG6 em blocos | `the-unprintable-characters-sg6.wav` / `the-unprintable-characters-sg6.cas` | `the-unprintable-characters-sg6-basic.wav` / `the-unprintable-characters-sg6-basic.cas` |

Na CG6, sala azul, papel/impressora/cartões amarelos, pilha e
chão verdes, interrogação e borrão vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `the-unprintable-characters` | `$3379` |
| `the-unprintable-characters-basic` | `$3557` |
| `the-unprintable-characters-mono` | `$3308` |
| `the-unprintable-characters-mono-basic` | `$34E6` |
| `the-unprintable-characters-sg6` | `$330C` |
| `the-unprintable-characters-sg6-basic` | `$34EA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o borrão cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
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
