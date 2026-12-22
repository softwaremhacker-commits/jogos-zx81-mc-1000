# Tables of Z80 Machine Code Language Instructions — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 467 da frente ZX 81 - MC 1000.
As tabelas de instruções em código de
máquina do Z80 viram quiz: diante de uma
pergunta sobre um mnemônico, o jogador
escolhe, entre quatro cartões, o certo,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Watchmen Apprentice and the Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas — só conto/fábula
clássica. Pela regra de troca da frente, ele
foi substituído por um título ZX81
confirmado ainda não convertido.

**Primeiro substituto abandonado por
colisão:** "An Examination of the 8K Monitor
Program" (capítulo 6 de *Understanding Your
ZX81 ROM*, Ian Logan, 1981) foi escolhido
por dois conversores da mesma sequência
467. A pasta
`an-examination-of-the-8k-monitor-program/`
ficou com a versão do cogitado Firemen e
está fechada — não foi tocada aqui. O
conteúdo duplicado que estava na pasta do
cogitado Watchmen foi descartado e um
título diferente foi convertido:

- **Tables of Z80 Machine Code Language
  Instructions**, apêndice ii, p. 155, de
  **Understanding Your ZX81 ROM**, de
  **Ian Logan** (Melbourne House, **1981**);
- o corpo da edição confere: o apêndice ii
  traz as tabelas das instruções em código
  de máquina do Z80 do ZX81. É material do
  ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: slug `tables-of-z80-machine-code-language-instructions`,
título e fonte livro+ano+apêndice+página
foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres, inclusive
nas pastas atuais da sequência 467
(`an-examination-of-the-8k-monitor-program`,
`table-of-key-values` e a do cogitado
Lamplighters, que já criava
`extracts-from-the-8k-monitor-program`).
Candidatos descartados: **An Examination of
the 8K Monitor Program** (colisão acima),
**Extracts from the 8K Monitor Program**
(apêndice i — em conversão nesta sequência
pelo cogitado Lamplighters) e as suas
subseções SAVE/LOAD/Keyboard Scanning/
Keyboard Decode, por fazerem parte desse
apêndice. Distinto de **The Z80 Machine Code
Instruction Set** (capítulo 4) e de **Table
of Key Values** (apêndice iv, nesta
sequência). A pasta reservada
`cogitado-watchmen-apprentice-rat/` foi
renomeada para `tables-of-z80-machine-code-language-instructions/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 mnemônicos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre as tabelas: na tabela, o
  código 00 é o **NOP**; a instrução que
  carrega um valor é o **LD**; somar 1 a um
  registrador é o **INC**; subtrair 1 é o
  **DEC**; o salto relativo é o **JR**; parar
  a CPU e esperar é o **HALT**; e voltar de
  uma subrotina é o **RET**.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com os mnemônicos embaralhados e
  distratores vizinhos no tema; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o mnemônico
  certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de JR e RET.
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

- O apêndice original é tabela de referência
  das instruções do Z80; virou partida solo
  curta: quiz de 4 cartões sobre 7
  mnemônicos das tabelas, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Do apêndice vêm o tema,
  o título e os mnemônicos da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/tables-of-z80-machine-code-language-instructions.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tables-of-z80-machine-code-language-instructions.wav` / `.cas` | `tables-of-z80-machine-code-language-instructions-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tables-of-z80-machine-code-language-instructions-mono.wav` / `.cas` | `tables-of-z80-machine-code-language-instructions-mono-basic.wav` / `.cas` |
| SG6 em blocos | `tables-of-z80-machine-code-language-instructions-sg6.wav` / `.cas` | `tables-of-z80-machine-code-language-instructions-sg6-basic.wav` / `.cas` |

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
| `tables-of-z80-machine-code-language-instructions` | `$31E6` |
| `tables-of-z80-machine-code-language-instructions-basic` | `$33C4` |
| `tables-of-z80-machine-code-language-instructions-mono` | `$3209` |
| `tables-of-z80-machine-code-language-instructions-mono-basic` | `$33E7` |
| `tables-of-z80-machine-code-language-instructions-sg6` | `$338A` |
| `tables-of-z80-machine-code-language-instructions-sg6-basic` | `$3568` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o
  mnemônico certo, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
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
