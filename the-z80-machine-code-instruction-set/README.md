# The Z80 Machine Code Instruction Set — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 466 da frente ZX 81 - MC 1000.
O capítulo do conjunto de instruções do
Z80 vira quiz: diante de uma pergunta
sobre o que a instrução faz, escolhe-se,
entre quatro cartões, o mnemônico certo,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Stationmasters Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas — só conto/fábula clássica
e resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81/TS1000
confirmado ainda não convertido:

- **The Z80 Machine Code Instruction Set**,
  capítulo 4 de **Understanding Your ZX81
  ROM**, de **Ian Logan** (Melbourne House,
  **1981**);
- o sumário e o corpo da edição conferem:
  o capítulo 4 é "The Z80 Machine Code
  Instruction Set", entre "The Simple
  Mathematics" (capítulo 3) e "Demonstration
  Machine Code Program" (capítulo 5), e
  apresenta os grupos de instruções do Z80
  (NOP, RET, LD, JP, CALL, PUSH, POP...).
  É material do ZX81, não de Spectrum.

Substituto não usado por colisão: **Using
Machine Code Routines in BASIC Programs**
(capítulo 7 do mesmo livro) foi descartado
porque **Using Machine Code** já foi
convertido (The ZX81 Pocket Book, 1981).

Anti-duplicado: slug
`the-z80-machine-code-instruction-set`,
título e fonte livro+ano+capítulo foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 466 —
livres. Distinto dos capítulos 2 e 3 do
livro já convertidos na sequência 465
(The Z80 Microprocessor e The Simple
Mathematics). A pasta reservada
`cogitado-stationmasters-apprentice-rat/`
foi renomeada para
`the-z80-machine-code-instruction-set/` só
após confirmar que o destino não existia.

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
  em ciclo, sobre as instruções do Z80:
  **NOP** não faz nada, só espera; **RET**
  volta da sub-rotina; **LD** carrega valor
  no registrador; **JP** salta para um
  endereço; **CALL** chama uma sub-rotina;
  **PUSH** empilha o par na pilha; e **POP**
  retira o par da pilha.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com os mnemônicos embaralhados e
  distratores vizinhos no tema (JR, INC,
  DEC, ADD, SUB, AND, OR, XOR, CP); **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o mnemônico
  certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de PUSH e POP.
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

- O capítulo original ensina os grupos de
  instruções do Z80 no ZX81; virou partida
  solo curta: quiz de 4 cartões sobre os
  7 mnemônicos do tema, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Do capítulo vêm o
  tema, o título e os mnemônicos da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-z80-machine-code-instruction-set.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-z80-machine-code-instruction-set.wav` / `.cas` | `the-z80-machine-code-instruction-set-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-z80-machine-code-instruction-set-mono.wav` / `.cas` | `the-z80-machine-code-instruction-set-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-z80-machine-code-instruction-set-sg6.wav` / `.cas` | `the-z80-machine-code-instruction-set-sg6-basic.wav` / `.cas` |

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
| `the-z80-machine-code-instruction-set` | `$31DF` |
| `the-z80-machine-code-instruction-set-basic` | `$33BD` |
| `the-z80-machine-code-instruction-set-mono` | `$3202` |
| `the-z80-machine-code-instruction-set-mono-basic` | `$33E0` |
| `the-z80-machine-code-instruction-set-sg6` | `$3383` |
| `the-z80-machine-code-instruction-set-sg6-basic` | `$3561` |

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
