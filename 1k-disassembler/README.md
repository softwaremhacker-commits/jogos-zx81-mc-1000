# 1K Disassembler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 365 da frente ZX 81 - MC 1000. Os bytes em
hexadecimal aparecem no topo, o chip acende no centro da
cena entre a pilha de bytes e o terminal — e o ruído cruza
a tela para roubar seu tempo enquanto você lê o opcode e
escolhe o mnemônico Z80 certo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Rat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula;
**Wolfpack**, **Sea Wolf**, **Rat Race** e **Sewer Rat**,
já convertidos na frente, são outros títulos. Pela regra
de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **1K Disassembler**, de **Mike Biddell**, type-in ZX81
  na ***ZX Computing***, **agosto/setembro de 1982**,
  **p. 66**;
- o índice de type-ins da revista classifica o programa
  como utilitário ZX81 — não é type-in só de Spectrum nem
  de ZX80 (há outro programa homônimo, de H M Tucker, na
  mesma revista, junho/julho de 1984, p. 115, que não foi
  usado).

Anti-duplicado: slug `1k-disassembler`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`disassembler`,
`disassembly`, `1k-disasm`) — livres. Candidatos
descartados por colisão com títulos já convertidos:
Anagrams (já há **Anagram** e **Anagrams Against the
Clock**), Biorhythm Calculator (já há **Biorhythms**),
Chomp (é o **Dodgem Chomp**) e 3-Dimensional Cubes (já há
**Three-Dimensional Cubes**, mesma edição/página). A pasta
reservada `cogitado-wolf-rat/` foi renomeada para
`1k-disassembler/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título do utilitário,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra os **bytes em hexadecimal** de uma
  instrução Z80 (por exemplo `FB = ?`) e **quatro cartões
  de mnemônico** embaixo: um certo e três outros do mesmo
  nível. **O/P** e **A/Z** movem o cursor entre os cartões
  e **M** (ou fogo) confirma. No joystick 1, as direções e
  o fogo fazem o mesmo.
- **Nível fácil:** opcode de **1 byte** (NOP, RET, HALT,
  DI, EI, INC A, DEC A, LD A,B), 30 s por rodada.
  **Normal:** **2 bytes** com operando sorteado (LD A,N,
  LD B,N, CP N, JR E, DJNZ E, IN A,N, OUT N,A, ADD A,N),
  25 s. **Difícil:** **3 bytes** (LD HL,N, JP NN, CALL NN,
  LD A,NN, LD NN,A) e prefixo **CB** (BIT 7,A, SET 0,B,
  SLA B), 20 s. Nos cartões, **N** é o operando de 1 byte
  e **NN** o endereço/valor de 2 bytes.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- O **ruído** cruza o topo de tempos em tempos (aviso
  “RUIDO VEM!”); se chegar ao terminal antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; o chip
  acende no centro, com o cursor de leitura correndo entre
  a pilha de bytes e o terminal.

## Adaptações declaradas

- O utilitário original virou jogo de leitura de opcodes:
  o conjunto de 24 instruções, os operandos sorteados e os
  cartões errados (outros mnemônicos do mesmo nível) são
  próprios, em pt-BR sem acentos. Do original vêm o tema —
  desmontar código de máquina em 1K — e o título.
- O ruído que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/1k-disassembler.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `1k-disassembler.wav` / `1k-disassembler.cas` | `1k-disassembler-basic.wav` / `1k-disassembler-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `1k-disassembler-mono.wav` / `1k-disassembler-mono.cas` | `1k-disassembler-mono-basic.wav` / `1k-disassembler-mono-basic.cas` |
| SG6 em blocos | `1k-disassembler-sg6.wav` / `1k-disassembler-sg6.cas` | `1k-disassembler-sg6-basic.wav` / `1k-disassembler-sg6-basic.cas` |

Na CG6, fundo azul, chip/cursor/terminal amarelos e
vermelhos, pilha de bytes e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `1k-disassembler` | `$3787` |
| `1k-disassembler-basic` | `$3965` |
| `1k-disassembler-mono` | `$3716` |
| `1k-disassembler-mono-basic` | `$38F4` |
| `1k-disassembler-sg6` | `$371A` |
| `1k-disassembler-sg6-basic` | `$38F8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere opcode/tamanho/índice da
  primeira rodada, espera o ruído cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos
  pelo teclado, deixa o tempo esgotar, além de pausa, cota
  10, nível difícil e derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
