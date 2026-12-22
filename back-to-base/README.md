# Back to Base — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 347 da frente ZX 81 - MC 1000. A nave voa de volta
para a cúpula da base lunar enquanto você converte o número
decimal do centro da tela para a base pedida — e um asteroide
cruza o céu para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bee and the
Ant”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Back to Base**, de **David Webber**, type-in ZX81 1K na
  seção **The 1K Corral** da ***ZX Computing***,
  **junho/julho de 1984**, **p. 39**;
- o corpo da edição confere o programa: é um conversor de
  bases para ZX81 (“NUMBER TO CONVERT”, “BASE?”, “TO BASE”),
  na página de programas de 1K da revista — não é Spectrum
  nem ZX80.

Anti-duplicado: slug `back-to-base`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Ants** e
**Spelling Bee**, já convertidos, são outros títulos, de
outras fontes e outras mecânicas. A pasta reservada
`cogitado-bee-ant/` foi renomeada para `back-to-base/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra um **número decimal** grande no centro,
  com a **base pedida** embaixo, a nave voando para a cúpula
  da base e **quatro cartões** com a conversão: uma certa e
  três de valores vizinhos. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** decimal para **binário** (base 2), 30 s por
  pergunta. **Normal:** **octal** (base 8) e **hexadecimal**
  (base 16, com dígitos A–F) alternados, 25 s. **Difícil:**
  bases **3, 5, 6, 7, 9 e 12**, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  conversão certa (“ERA …”).
- O **asteroide** cruza o topo de tempos em tempos (aviso
  “ASTEROIDE VEM!”); se chegar à base antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e a nave alcança a base.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta
  (“27 PARA BASE 2”) e o tempo com os retornos
  (`TEMPO 25 NAVE 2`).

## Adaptações declaradas

- Do original vêm o título e a conversão de um número para
  outra base. O conversor utilitário de 1K virou jogo: a nave
  voltando à base, os quatro cartões (erradas geradas das
  conversões de n+1, n+base e n−2), os três níveis de bases,
  o asteroide que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/back-to-base.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `back-to-base.wav` / `back-to-base.cas` | `back-to-base-basic.wav` / `back-to-base-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `back-to-base-mono.wav` / `back-to-base-mono.cas` | `back-to-base-mono-basic.wav` / `back-to-base-mono-basic.cas` |
| SG6 em blocos | `back-to-base-sg6.wav` / `back-to-base-sg6.cas` | `back-to-base-sg6-basic.wav` / `back-to-base-sg6-basic.cas` |

Na CG6, céu azul, nave/cúpula/solo amarelos, asteroide e
cursor vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos e os cartões em fonte de blocos 3×5.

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
| `back-to-base` | `$3495` |
| `back-to-base-basic` | `$3673` |
| `back-to-base-mono` | `$3421` |
| `back-to-base-mono-basic` | `$35FF` |
| `back-to-base-sg6` | `$339B` |
| `back-to-base-sg6-basic` | `$3579` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o asteroide cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
