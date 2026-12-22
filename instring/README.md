# Instring — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 615 da frente ZX 81 - MC 1000. Uma palavra está
escondida numa cadeia grande de letras: marque o primeiro e
o último caractere dela antes que o tempo — e a varredura do
buscador — acabem com você.

## Origem e troca declarada

O cogitado reservado da sequência era **“Granbymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Instring**, programa para **ZX81 1K** da revista-cassete
  ***Synchro-Sette***, vol. **1** nº **1**, **abril de
  1982**, seção This Month's Cassette Programs, pp. **3–4**,
  lado 1K, programa nº 7;
- o corpo da edição confere a mecânica: o usuário entra um
  grupo grande de caracteres e depois um grupo menor; o
  programa busca o menor dentro do grande e, ao encontrá-lo,
  localiza as posições do primeiro e do último caractere do
  grupo menor dentro do grande, com números no topo da tela
  servindo de referência para essas posições — rotina do tipo
  usada em processadores de texto para localizar e trocar
  palavras ou grupos de palavras num texto.

Anti-duplicado: slug `instring`, título e fonte foram
conferidos no catálogo, em `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`, em `repo/` e em todas as pastas
`sequencia-*/` (incluindo as reservadas das sequências 615 e
616), com variantes de grafia com e sem hífen — livres. Da
mesma edição da Synchro-Sette, Spider-Dan, Minefield, Rally,
Rorschach e Bouncing-Bombs já foram convertidos; Twodates e
Name Sort, também da mesma edição, estavam livres.
Candidatos descartados: African Seeds (ZX Computing,
ago/set 1985, p. 65) é de Spectrum, não ZX81, e
3-Dimensional Cubes (ZX Computing, dez/jan 1983, p. 37) já
foi convertido como **Three-Dimensional Cubes**. A pasta
reservada `cogitado-granbymen-apprentice-rat/` foi renomeada
para `instring/` só após confirmar que o destino não existia,
e reconferida depois da renomeação e antes de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 achados), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra a palavra procurada (`ACHE: VELA`) e uma
  **cadeia grande de letras** de 16 colunas, com **números de
  referência de 1 a 16 no topo** (CG6/RG6) e a **posição do
  cursor** no painel (`TEMPO 17 POS 30`), como os números de
  referência do original. **O/P** e **A/Z** movem o cursor
  pela cadeia e **M** (ou fogo) marca o **primeiro**
  caractere; mova até o **último** e marque de novo para
  confirmar — a faixa marcada fica destacada e o painel
  mostra `INIC 27 FIM 30`. Marcar de novo no mesmo lugar
  apaga a marca. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** palavra de 4 letras (CASA, GATO, BOLO,
  VELA, MESA, RATO) em 3 linhas, 35 s por rodada.
  **Normal:** 5 letras (LIVRO, PEIXE, CHAVE, PORTA, TIGRE,
  ZEBRA) em 4 linhas, 40 s. **Difícil:** 6 letras (JANELA,
  ESCOLA, BANANA, CAVALO, TOMATE, SAPATO) em 5 linhas, 45 s.
  A palavra aparece uma única vez na cadeia.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  marcar início/fim errados ou deixar o tempo acabar custa
  uma vida e mostra a posição certa (“ERA POS …”).
- A **varredura do buscador** cruza a cadeia de tempos em
  tempos (aviso “VARREDURA VEM!”); ao completar a travessia,
  rouba **3 s** do relógio.
- **Cota:** 6 achados (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, achados/cota e vidas, a palavra
  procurada, tempo e posição do cursor, e início/fim marcados.

## Adaptações declaradas

- No original o usuário digitava os dois grupos de
  caracteres e o programa localizava as posições; aqui a
  cadeia grande e a palavra são geradas pelo jogo (palavras
  próprias em pt-BR sem acentos, 6 por nível, 18 no total,
  embutidas uma única vez em letras aleatórias) e é o jogador
  quem localiza e marca o primeiro e o último caractere.
  Do original vêm a busca do grupo menor dentro do grande, as
  posições de início e fim e os números de referência no topo
  da tela.
- A varredura que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/instring.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `instring.wav` / `instring.cas` | `instring-basic.wav` / `instring-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `instring-mono.wav` / `instring-mono.cas` | `instring-mono-basic.wav` / `instring-mono-basic.cas` |
| SG6 em blocos | `instring-sg6.wav` / `instring-sg6.cas` | `instring-sg6-basic.wav` / `instring-sg6-basic.cas` |

Na CG6, fundo azul, letras amarelas, faixa marcada e números
de referência vermelhos, varredura verde. Na RG6, letras
pretas sobre fundo branco, faixa marcada preta com letras
brancas. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos, letras em fonte de
blocos 3×5 e faixa marcada vermelha com letras pretas; os
números de referência do topo não cabem na grade de blocos e
a posição vai no painel (`T17 POS30 IN27`).

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cadeia
  16×5 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `instring` | `$33A3` |
| `instring-basic` | `$3581` |
| `instring-mono` | `$33C5` |
| `instring-mono-basic` | `$35A3` |
| `instring-sg6` | `$33A3` |
| `instring-sg6-basic` | `$3581` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/início certo, marca e apaga a marca, espera a
  varredura cruzar e roubar tempo, acerta e erra de propósito,
  fecha a cota de 6 achados pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil e derrota
  pelo joystick 1:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
