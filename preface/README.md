# Preface — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 460 da frente ZX 81 - MC 1000.
O prefácio do livro de BASIC do ZX81 vira
quiz: diante de uma pergunta sobre o
prefácio, o jogador escolhe, entre quatro
cartões, o termo certo, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Stablehands Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Stablehands'" —
só conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Preface**, o prefácio de **ZX81 BASIC
  Book**, de **Robin Norman** (Newnes,
  **1982**), sem página numerada, antes do
  sumário (Contents) e da página 1;
- o corpo da edição confere a mecânica: no
  prefácio, o autor conta que em 1980 fez um
  livro para donos do ZX80 e que o ZX81 foi
  anunciado ao mesmo tempo; o leitor é novato
  em programação, com o ZX81 ligado na frente
  dele, querendo aprender todas as instruções
  do BASIC do ZX81 num curso estruturado de
  ritmo crescente; o ZX81 faz quase tudo por
  menos dinheiro; e o texto assina "R.N.".
  É material do ZX81, não de Spectrum nem de
  ZX80.

Anti-duplicado: slug `preface`, título e
fonte livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen — livres. Distinto de **Contents**
(o sumário do mesmo livro, já convertido) e
dos capítulos já convertidos um a um. A
pasta reservada
`cogitado-stablehands-apprentice-rat/` foi
renomeada para `preface/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 fatos do prefácio e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre os fatos do prefácio: o ano
  do livro do ZX80 (**1980**); a máquina
  anunciada na época (**ZX81**); o leitor que
  chega a programar (**NOVO**); o ZX81 na
  frente dele (**ACESO**); aprender tudo do
  BASIC em ritmo crescente num (**CURSO**);
  como o autor assina (**R.N.**); e o ZX81 faz
  quase tudo por (**MENOS**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os termos embaralhados e
  distratores do tema (1979, ZX80, VELHO,
  CARO, LENTO); **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida, e a
  mensagem mostra o termo certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos fatos 5 (curso) e 7 (menos).
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O prefácio original é a abertura do livro;
  virou partida solo curta: quiz de 4 cartões
  sobre 7 fatos dele, com distratores, níveis,
  tempo, vidas, cota, pontos e bônus do padrão
  da frente. Do prefácio vêm o tema, os fatos,
  a lista da ajuda e o título.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/preface.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `preface.wav` / `.cas` | `preface-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `preface-mono.wav` / `.cas` | `preface-mono-basic.wav` / `.cas` |
| SG6 em blocos | `preface-sg6.wav` / `.cas` | `preface-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `preface` | `$3231` |
| `preface-basic` | `$340F` |
| `preface-mono` | `$3254` |
| `preface-mono-basic` | `$3432` |
| `preface-sg6` | `$33D5` |
| `preface-sg6-basic` | `$35B3` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o termo
  certo do fato, confere distratores distintos
  e na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
