# Searching for Strings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 287 da frente ZX 81 - MC 1000. A sub-rotina de
busca de strings vira jogo: ache onde W começa dentro da
fita de letras A e confirme o X da primeira ocorrência,
como o INSTR de outros BASICs.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Foxes and the
River”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Searching for Strings**, programa/rotina ZX81 de ***The
  ZX81 Pocket Book***, de **Trevor Toms**, **Phipps
  Associates**, **1981**, **pp. 10–11**: sub-rotina que procura
  W$ dentro de A$ e devolve em X a posição da primeira
  ocorrência, ou 0 se não houver.

Anti-duplicado: slug `searching-for-strings`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `the-foxes-and-the-river/` foi
renomeada para `searching-for-strings/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 buscas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- A tela mostra **ACHE W=...** e a **fita A** de letras, com
  uma **janela destacada** do tamanho de W. **O/P** move a
  janela, **M** (ou fogo) **confirma o X** da janela
  (posição a partir de 1), **A** (ou cima) pede **dica**
  (X maior/menor/certo) custando **5 s** e **Z** (ou baixo)
  volta a janela ao início. No joystick 1, as direções e o
  fogo fazem o mesmo.
- Só vale a **primeira ocorrência** de W em A, como na rotina
  original: confirmar uma repetição posterior também custa
  vida (“NAO E A 1A!”), assim como confirmar X errado ou
  deixar o tempo acabar.
- **Nível fácil:** fita de 12 letras, W de 3, números de
  posição sob a fita, 45 s por busca. **Normal:** fita de 16,
  W de 3, 35 s. **Difícil:** fita de 16, W de 4 e alfabeto
  curto (mais repetições), 25 s.
- Confirmar certo vale **50 + 25 por nível + segundos
  restantes**.
- O **erro** cruza o fio de cima de tempos em tempos
  (aviso “ERRO VEM!”); se chegar ao fim antes da sua
  confirmação, rouba **5 s** do relógio.
- **Cota:** 6 buscas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, buscas/cota e vidas, o W procurado,
  o X atual da janela e o tempo.

## Adaptações declaradas

- Do original vêm o tema e a regra do INSTR (primeira
  ocorrência, X a partir de 1); a fita de letras, a janela
  móvel, a dica maior/menor, o erro que rouba tempo, o
  relógio por busca, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente, com desenhos próprios.
- Na SG6 os números de posição não cabem sob a fita: a janela
  vai sublinhada em vermelho e o X atual aparece no topo.
- Controles do MC-1000 (O/P, M, A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/searching-for-strings.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `searching-for-strings.wav` / `searching-for-strings.cas` | `searching-for-strings-basic.wav` / `searching-for-strings-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `searching-for-strings-mono.wav` / `searching-for-strings-mono.cas` | `searching-for-strings-mono-basic.wav` / `searching-for-strings-mono-basic.cas` |
| SG6 em blocos | `searching-for-strings-sg6.wav` / `searching-for-strings-sg6.cas` | `searching-for-strings-sg6-basic.wav` / `searching-for-strings-sg6-basic.cas` |

Na CG6, fundo azul, fita amarela com a janela em vermelho e
base verde. Na RG6, desenhos pretos sobre fundo branco, com a
janela em preto e letras brancas. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  e a faixa da fita quando a janela se move são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `searching-for-strings` | `$32DC` |
| `searching-for-strings-basic` | `$34BA` |
| `searching-for-strings-mono` | `$32CF` |
| `searching-for-strings-mono-basic` | `$34AD` |
| `searching-for-strings-sg6` | `$316A` |
| `searching-for-strings-sg6-basic` | `$3348` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  fita A, o W e a primeira posição e confere que W ocorre
  primeiro exatamente nela nos três níveis, espera o erro
  cruzar e roubar tempo, pede dica, move a janela e confirma
  certo e errado de propósito, fecha a cota de 6 buscas pelo
  teclado, além de pausa, cota 10, acerto no normal, tempo
  esgotado no difícil e derrota pelo joystick 1:
  - CG6: **114/114**;
  - RG6: **115/115** (checagem extra preto sobre branco);
  - SG6: **114/114**.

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
