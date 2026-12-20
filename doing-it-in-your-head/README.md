# Doing It in Your Head — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 301 da frente ZX 81 - MC 1000. Conta de cabeça
contra o relógio: soma, subtração, multiplicação e divisão
exata em rotação, com quatro cartões de resposta e uma
distração que cruza a tela e rouba seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Hare”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Doing It in Your Head**, programa ZX81 de **Tim
  Hartnell** em ***Making the Most of Your ZX81*** (Reston,
  1981), página **66** (título e página conferem no sumário
  do livro).

Anti-duplicado: slug `doing-it-in-your-head`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen — livres. A pasta reservada `the-dog-and-the-hare/` foi
renomeada para `doing-it-in-your-head/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 contas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra a conta (ex.: `70 - 30 = ?`), a **cena
  da operação** no centro — cabeça pensando, balão de
  pensamento, engrenagens ou lâmpada — entre o **ábaco** e a
  **calculadora**, com o **balão de pensamento** voando entre
  os dois, e **quatro cartões** embaixo: um certo e três
  próximos. **O/P** e **A/Z** movem o cursor entre os cartões
  e **M** (ou fogo) confirma. No joystick 1, as direções e o
  fogo fazem o mesmo.
- As operações giram a cada pergunta: **soma, subtração,
  multiplicação e divisão exata** (a divisão sempre fecha,
  sem resto).
- **Nível fácil:** contas redondas, 30 s por pergunta.
  **Normal:** contas maiores, 25 s. **Difícil:** distratores
  mais próximos, 20 s e distração mais cedo.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- A **distração** cruza o topo de tempos em tempos (aviso
  “DISTRAIU!”); se chegar à calculadora antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 contas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas de
  informação mostram a conta pedida e o tempo com o número da
  conta (`TEMPO 25 CONTA 2`).

## Adaptações declaradas

- A conta de cabeça do título virou quiz com quatro cartões,
  operações em rotação, cena conforme a operação e desenhos
  próprios. Do original vêm o título e o tema: fazer a conta
  de cabeça.
- A distração que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/doing-it-in-your-head.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `doing-it-in-your-head.wav` / `doing-it-in-your-head.cas` | `doing-it-in-your-head-basic.wav` / `doing-it-in-your-head-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `doing-it-in-your-head-mono.wav` / `doing-it-in-your-head-mono.cas` | `doing-it-in-your-head-mono-basic.wav` / `doing-it-in-your-head-mono-basic.cas` |
| SG6 em blocos | `doing-it-in-your-head-sg6.wav` / `doing-it-in-your-head-sg6.cas` | `doing-it-in-your-head-sg6-basic.wav` / `doing-it-in-your-head-sg6-basic.cas` |

Na CG6, céu azul, cena e calculadora amarelos, ábaco e chão
verdes, distração e cursor vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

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
| `doing-it-in-your-head` | `$3815` |
| `doing-it-in-your-head-basic` | `$39F3` |
| `doing-it-in-your-head-mono` | `$37A4` |
| `doing-it-in-your-head-mono-basic` | `$3982` |
| `doing-it-in-your-head-sg6` | `$37A8` |
| `doing-it-in-your-head-sg6-basic` | `$3986` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a distração cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6 contas
  pelo teclado, deixa o tempo esgotar, além de pausa, cota
  10, nível difícil e derrota pelo joystick 1:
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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
