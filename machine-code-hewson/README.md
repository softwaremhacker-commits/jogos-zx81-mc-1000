# Machine Code (Hewson) — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 642 da frente ZX 81 - MC 1000.
O capítulo de código de máquina do livro da
Hewson vira quiz: diante de uma pergunta
sobre o capítulo Machine Code e o livro que
o traz, o jogador escolhe, entre quatro
cartões, o número certo, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"Ignacio Men / Apprentice Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas — é conto/fábula
clássica, sem jogo ZX81 localizado com esse
nome. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Machine Code**, capítulo de **Hints and
  Tips for the ZX81**, de **Andrew Hewson**
  (Hewson Consultants Ltd, **1982**, 76
  páginas, conforme a Sinclair Library);
- o corpo da edição confere o tema: a resenha
  de Graham Charlton em *ZX Computing* n. 1
  (junho de 1982), p. 113, lista os capítulos
  do livro — Saving Space; Understanding the
  Display File; Converting ZX80 Programs;
  Chaining Programs; Machine Code — mais um
  pacote misto de doze programas de 1K, e diz
  que o capítulo de código de máquina é
  extenso, de **27 páginas**, sem dar a lista
  completa de op codes (a Hewson vendia a
  lista à parte, por £1,45). É material do
  ZX81, não de Spectrum nem de ZX80. O preço
  do livro citado na resenha é £4,25. Os
  capítulos Saving Space e Understanding the
  Display File já foram convertidos nas
  sequências 626 e 628; os opcodes de um byte
  do capítulo 8 de *Mastering Machine Code on
  Your ZX81* (Toni Baker, Interface, 1981),
  fonte predominante recente da frente, já
  estavam todos convertidos ou reservados no
  lote 641/642 (prefixos DD/ED/FD), daí este
  capítulo da Hewson.

Anti-duplicado rigoroso: slug
`machine-code-hewson`, título, variantes com
e sem hífen (`machinecodehewson`) e fonte
livro+capítulo foram conferidos em
`CATALOGO-ZX81.md`, em `catalogo-faixa-b.md`,
em `catalogo-faixa-c.md`, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as
sequências 641 e 642 do lote — livres.
Distinto de **Machine Code Tutor**, **Machine
Code Plotter**, **Machine Code Words**,
**Using Machine Code** e **What is Machine
Code?**, já convertidos de outras fontes, e
dos prefixos DD/ED/FD reservados por outros
conversores do lote. A pasta reservada
`cogitado-ignaciomen-apprentice-rat/` foi
renomeada para `machine-code-hewson/` só após
confirmar que o destino não existia, e o slug
foi reconferido nas sequências 641/642 antes
de finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 respostas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo: páginas do capítulo Machine Code
  (**27**); páginas do livro (**76**); ano do
  livro na Sinclair Library (**1982**);
  programas 1K no pacote misto final (**12**);
  capítulos nomeados na resenha (**5**); preço
  do livro na resenha da *ZX Computing*, em
  pence (**425**); e preço da lista completa
  de op codes da Hewson, em pence (**145**).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e três
  distratores vizinhos; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas 5 (capítulos) e 7
  (op codes). **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina código de máquina
  no ZX81; virou partida solo curta: quiz de
  4 cartões sobre o capítulo e o livro
  (páginas do capítulo e do livro, ano,
  programas 1K, capítulos, preço e lista de
  op codes), com distratores, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Do original vêm o tema do código de
  máquina, o título e os dados da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/machine-code-hewson.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `machine-code-hewson.wav` / `.cas` | `machine-code-hewson-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `machine-code-hewson-mono.wav` / `.cas` | `machine-code-hewson-mono-basic.wav` / `.cas` |
| SG6 em blocos | `machine-code-hewson-sg6.wav` / `.cas` | `machine-code-hewson-sg6-basic.wav` / `.cas` |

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
| `machine-code-hewson` | `$3352` |
| `machine-code-hewson-basic` | `$3530` |
| `machine-code-hewson-mono` | `$3375` |
| `machine-code-hewson-mono-basic` | `$3553` |
| `machine-code-hewson-sg6` | `$34F6` |
| `machine-code-hewson-sg6-basic` | `$36D4` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula a
  resposta certa, confere distratores distintos
  e na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota
  por erros:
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
