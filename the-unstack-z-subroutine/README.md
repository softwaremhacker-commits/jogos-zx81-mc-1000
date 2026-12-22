# The 'Unstack-Z' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 473 da frente ZX 81 - MC 1000.
A seção da subrotina que decide como
voltar da checagem de sintaxe vira quiz:
diante de uma pergunta sobre a
subrotina, escolhe-se, entre quatro
cartões, a resposta certa, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Zincmen Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Unstack-Z' Subroutine**, seção da
  listagem da **Parte A (0000H–0F54H)**,
  **p. 17**, de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**,
  de **Ian Logan** e **Frank O'Hara**
  (Melbourne House, **1982**): em **0AC5**,
  **UNSTACK-Z** chama **SYNTAX-Z**; o
  **bit 7 de FLAGS** fica ligado durante a
  execução de uma linha BASIC e apagado na
  checagem de sintaxe; executando, ela
  "volta" com **JP (HL)**; na sintaxe, volta
  com **RET Z** ao endereço acima na pilha.
  É chamada por **PRINT-STK**, **PRINT-END**
  e **FIELD**, peças da rotina do PRINT;
- o índice (UNSTACK-Z, p. 17) e o corpo da
  edição conferem: a Parte A cobre
  0000H–0F54H da ROM de 8K do ZX81/TS1000,
  e a seção fica dentro da rotina do PRINT,
  entre o tratamento do AT e o do TAB. É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80.

Anti-duplicado: slug
`the-unstack-z-subroutine`, título e fonte
livro+ano+parte+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen e as pastas criadas em paralelo
na sequência 473 — livres. Distinto das
demais rotinas já convertidas. Substituto
abandonado por colisão nesta tarefa:
**The 'Debounce' Subroutine**, já entregue
por outro conversor da própria sequência
473 (pasta `the-debounce-subroutine/`).
A pasta reservada
`cogitado-zincmen-apprentice-rat/` foi
renomeada para `the-unstack-z-subroutine/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da subrotina: **BIT 7?**
  (bit 7 de FLAGS é o da sintaxe), **ONDE?**
  (UNSTACK-Z fica em 0AC5), **QUEM CHAMA?**
  (peças do PRINT chamam), **CHAMA?** (ela
  chama SYNTAX), **EXECUTA?** (executando,
  volta com JP(HL)), **SINTAXE?** (na
  sintaxe, volta com RET Z) e **PARTE?**
  (Parte A do livro).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (TECLA/TELA/FITA,
  0F4B/0038/02E7, PAUSE/CLS/LIST,
  DISPLAY/SAVE/LOAD, RET/RST/HALT,
  JP(HL)/CALL/PUSH, B/C/D); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o valor
  certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de ONDE e SINTAXE.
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

- A seção original é texto de referência da
  desmontagem da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as 7
  perguntas da subrotina, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  subrotina vêm o tema, o título e os fatos
  (bit 7 de sintaxe em FLAGS, endereço
  0AC5, chamadas do PRINT, chamada a
  SYNTAX-Z, JP(HL) executando, RET Z na
  sintaxe, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-unstack-z-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-unstack-z-subroutine.wav` / `.cas` | `the-unstack-z-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-unstack-z-subroutine-mono.wav` / `.cas` | `the-unstack-z-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-unstack-z-subroutine-sg6.wav` / `.cas` | `the-unstack-z-subroutine-sg6-basic.wav` / `.cas` |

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
| `the-unstack-z-subroutine` | `$34F1` |
| `the-unstack-z-subroutine-basic` | `$36CF` |
| `the-unstack-z-subroutine-mono` | `$3514` |
| `the-unstack-z-subroutine-mono-basic` | `$36F2` |
| `the-unstack-z-subroutine-sg6` | `$3695` |
| `the-unstack-z-subroutine-sg6-basic` | `$3873` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da subrotina,
  cartões distintos e resposta única, move
  o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além
  de Q inerte, pausa, cota 10 e derrota por
  erros:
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
