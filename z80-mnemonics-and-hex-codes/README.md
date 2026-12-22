# Z80 Mnemonics and Hex Codes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 430 da frente ZX 81 - MC 1000. A
tabela de mnemônicos do Z80 e seus códigos
hexadecimais: dado o mnemônico, qual é o
código? Dado o código, qual é o mnemônico?
O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Sultans Apprentice and the Rat”**
(conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente,
ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **Z80 Mnemonics and Hex Codes**, capítulo de
  **Usborne Introduction to Machine Code for
  Beginners**, de **Lisa Watts** e **Mike
  Wharton**, **Usborne**, **1983**, páginas
  **42–44**;
- o sumário do livro foi conferido: o livro é
  para computadores Z80/6502 e cita o
  Spectrum e o ZX81; o capítulo traz a tabela
  de mnemônicos do Z80 com os códigos hex
  correspondentes (o capítulo seguinte, dos
  mnemônicos do 6502, não foi usado).

Anti-duplicado: slug
`z80-mnemonics-and-hex-codes`, título e fonte
livro+ano+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Os
capítulos vizinhos do mesmo livro não foram
reusados.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 formas**, em
  ciclo, sobre uma tabela de **46 opcodes Z80
  de 1 byte** (NOP, INC/DEC/LD de registrador,
  DJNZ, JR, DAA, CPL, SCF, CCF, HALT, ADD/SUB/
  AND/XOR/OR/CP, POP, PUSH, JP, RET, CALL, DI,
  EI, EXX, RST 38, EX DE HL, LD SP HL, JP HL,
  LD de par com NN, OUT e IN), com o enunciado
  no quadro (linhas 10–40): nas formas pares o
  mnemônico pede o código hex; nas ímpares o
  código hex pede o mnemônico. As formas 0–1
  usam a primeira metade da tabela, as 2–3 a
  segunda, as 4–6 a tabela toda; na forma 6 os
  distratores são vizinhos do código
  (+1/−1/+16/−16).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores de outros opcodes; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas formas 4 e 6. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo-tabela que lista os
  mnemônicos do Z80 e seus códigos hex para
  programar em código de máquina (com o ZX81
  entre os computadores do livro); virou
  partida solo curta: quiz de 4 cartões sobre
  a tabela, 46 opcodes de 1 byte sorteados,
  7 formas girando nos dois sentidos
  (mnemônico→hex e hex→mnemônico),
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema e o conteúdo
  perguntado (a correspondência mnemônico ×
  código hex do Z80).
- Mnemônicos escritos sem vírgula nem
  parênteses (`LD A N`, `JP HL`), pois a fonte
  3×5 do conjunto não tem esses sinais; nos
  cartões usa-se a forma curta (`LD A`, `POP`,
  `PUSH`, `RST38`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/z80-mnemonics-and-hex-codes.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `z80-mnemonics-and-hex-codes.wav` / `.cas` | `z80-mnemonics-and-hex-codes-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `z80-mnemonics-and-hex-codes-mono.wav` / `.cas` | `z80-mnemonics-and-hex-codes-mono-basic.wav` / `.cas` |
| SG6 em blocos | `z80-mnemonics-and-hex-codes-sg6.wav` / `.cas` | `z80-mnemonics-and-hex-codes-sg6-basic.wav` / `.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `z80-mnemonics-and-hex-codes` | `$3425` |
| `z80-mnemonics-and-hex-codes-basic` | `$3603` |
| `z80-mnemonics-and-hex-codes-mono` | `$3448` |
| `z80-mnemonics-and-hex-codes-mono-basic` | `$3626` |
| `z80-mnemonics-and-hex-codes-sg6` | `$35C9` |
| `z80-mnemonics-and-hex-codes-sg6-basic` | `$37A7` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e a entrada sorteada,
  recalcula a resposta certa pela tabela de
  opcodes (código hex nas formas pares, a
  própria entrada nas ímpares), confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
