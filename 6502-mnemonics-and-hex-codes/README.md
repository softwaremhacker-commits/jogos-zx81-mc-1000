# 6502 Mnemonics and Hex Codes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 431 da frente ZX 81 - MC 1000.
Mnemônicos do 6502 em hex: a tabela do livro
lista as instruções do 6502 e seus códigos.
O jogador escolhe o código hex certo entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Emirs Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica.
Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **6502 Mnemonics and Hex Codes**, tabela de
  **Usborne Introduction to Machine Code for
  Beginners**, de **Lisa Watts** e **Mike
  Wharton**, **Usborne**, **1983**, página
  **45**;
- o sumário do livro foi conferido: o livro é
  para computadores Z80/6502 (ZX81 entre eles),
  e a página 45 traz a tabela de mnemônicos
  do 6502 e seus códigos hexadecimais.

Anti-duplicado: slug
`6502-mnemonics-and-hex-codes`, título e fonte
livro+ano+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço
e tudo junto — livres. Os capítulos vizinhos do
mesmo livro não foram reusados; Going Further
(p. 40) foi reivindicado por outro conversor
desta mesma sequência e não foi tocado.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo. Os opcodes
usados são os códigos reais e clássicos do
6502 (LDA imediato = A9, STA página zero = 85,
JMP absoluto = 4C, RTS = 60 etc.).

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 grupos**, em
  ciclo, com um mnemônico sorteado do grupo e o
  enunciado no quadro (linhas 10–40): carrega
  (LDA/LDX/LDY imediato), guarda (STA/STX/STY
  página zero), conta (ADC/SBC/CMP imediato),
  lógica (AND/ORA/EOR imediato), salto (JMP/JSR
  absoluto, RTS), desvio (BEQ/BNE/BCC relativo)
  e registro (INX/DEX/NOP) — 21 mnemônicos
  reais, com modo e dica do que fazem.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os códigos hex embaralhados e
  distratores vizinhos em hex (mais/menos 1, 2,
  10 ou 16); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra o
  código certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos grupos do salto e do registro.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a tabela de mnemônicos do 6502
  do livro (com o ZX81 entre os computadores do
  livro); virou partida solo curta: quiz de 4
  cartões sobre os códigos hex, 7 grupos
  girando com mnemônicos sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema e os
  mnemônicos perguntados.
- Só 21 mnemônicos e modos usuais entraram, para
  caber na partida curta; os códigos são os
  reais do 6502.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/6502-mnemonics-and-hex-codes.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `6502-mnemonics-and-hex-codes.wav` / `.cas` | `6502-mnemonics-and-hex-codes-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `6502-mnemonics-and-hex-codes-mono.wav` / `.cas` | `6502-mnemonics-and-hex-codes-mono-basic.wav` / `.cas` |
| SG6 em blocos | `6502-mnemonics-and-hex-codes-sg6.wav` / `.cas` | `6502-mnemonics-and-hex-codes-sg6-basic.wav` / `.cas` |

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
| `6502-mnemonics-and-hex-codes` | `$3234` |
| `6502-mnemonics-and-hex-codes-basic` | `$3412` |
| `6502-mnemonics-and-hex-codes-mono` | `$3257` |
| `6502-mnemonics-and-hex-codes-mono-basic` | `$3435` |
| `6502-mnemonics-and-hex-codes-sg6` | `$33D8` |
| `6502-mnemonics-and-hex-codes-sg6-basic` | `$35B6` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê o grupo e o índice do
  mnemônico, recalcula o opcode certo da tabela
  clássica do 6502, confere distratores
  distintos e na faixa 0–255, move o cursor 2×2
  nos quatro sentidos, confirma o certo até
  fechar a cota de 6 pelo teclado e um acerto
  pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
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
