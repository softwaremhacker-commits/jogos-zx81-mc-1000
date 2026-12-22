# Large Letters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 560 da frente ZX 81 - MC 1000. A palavra aparece
em letras grandes de blocos, com uma letra faltando piscando
como “?” — ache a letra certa entre quatro cartões antes que
a borracha cruze o quadro e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Thedallesmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico/type-in ZX81
confirmado ainda não convertido:

- **Large Letters for the 8K, 2K Machine**, de **Joe
  Carroll**, type-in para **ZX81/TS1000**;
- publicado na ***SYNC***, volume **2**, número **6**,
  **novembro/dezembro de 1982**, pp. **65–70**;
- o corpo da edição confere a máquina e a mecânica: é uma
  rotina em código de máquina que expande caracteres para
  **letras grandes 4×4** a partir do gerador de caracteres da
  ROM 8K, trabalhando com 8 letras por vez para títulos e
  mensagens em destaque.

Anti-duplicado rigoroso: título, slug `large-letters` e
variantes com e sem hífen, e fonte+edição+página (SYNC v2 n6,
pp. 65–70) foram conferidos no `CATALOGO-ZX81.md`, em
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`, em `repo/` e em
todas as pastas `sequencia-*/` das faixas A/B/C — livres.
Candidatos descartados na varredura: Space Shootdown
(Sinclair Programs, maio/junho de 1982, p. 49) e Link 4
(Sinclair Programs, maio de 1983, p. 29), já convertidos;
Paintpad e Clearance (Sinclair Programs, set/out de 1982),
cujo corpo prova que são de Spectrum; Stopwatch, de ZX80;
Weights, de Spectrum. A pasta reservada
`cogitado-thedallesmen-apprentice-rat/` foi renomeada para
`large-letters/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma **palavra em letras grandes de
  blocos** no quadro, com uma letra faltando como **“?”**
  piscando, um **lápis** passeando no topo e **quatro cartões
  de letra** embaixo: uma certa e três erradas. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** palavras de 4 letras (CASA, BOLO, GATO,
  FLOR, VELA, MESA), 30 s por palavra. **Normal:** 5 letras
  (LIVRO, CHAVE, PORTA, TIGRE, ZEBRA, PEIXE), 25 s.
  **Difícil:** 6 letras (ABELHA, ESCOLA, JANELA, CANETA,
  BANANA, CAVALO), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa (“ERA …”).
- A **borracha** cruza o topo de tempos em tempos (aviso
  “BORRACHA VEM!”); se atravessar o quadro antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, o tamanho da
  palavra e o tempo (`TEMPO 25 PAL 2`).

## Adaptações declaradas

- A rotina utilitária de letras grandes vira jogo de achar a
  letra que falta; as palavras são próprias, em pt-BR sem
  acentos (6 por nível, 18 no total), desenhadas com a fonte
  3×5 própria do conjunto ampliada em blocos, no espírito das
  letras 4×4 do original. As letras erradas dos cartões são
  sorteadas de um conjunto fixo, sem repetir a certa.
- Lápis, borracha que rouba tempo, relógio por palavra,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/large-letters.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `large-letters.wav` / `large-letters.cas` | `large-letters-basic.wav` / `large-letters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `large-letters-mono.wav` / `large-letters-mono.cas` | `large-letters-mono-basic.wav` / `large-letters-mono-basic.cas` |
| SG6 em blocos | `large-letters-sg6.wav` / `large-letters-sg6.cas` | `large-letters-sg6-basic.wav` / `large-letters-sg6-basic.cas` |

Na CG6, quadro azul, letras amarelas com a primeira e o “?”
vermelhos, chão verde. Na RG6, letras pretas sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos e os cartões em fonte de
blocos 3×5.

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
| `large-letters` | `$3908` |
| `large-letters-basic` | `$3AE6` |
| `large-letters-mono` | `$3897` |
| `large-letters-mono-basic` | `$3A75` |
| `large-letters-sg6` | `$389B` |
| `large-letters-sg6-basic` | `$3A79` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a borracha cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  palavras pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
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
