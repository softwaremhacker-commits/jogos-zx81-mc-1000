# The 'End-Calc' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 471 da frente ZX 81 - MC 1000.
A seção da sub-rotina End-Calc da ROM do
ZX81 vira quiz: diante de uma pergunta
sobre a sub-rotina, escolhe-se, entre
quatro cartões, a resposta certa, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Cornmen Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'End-Calc' Subroutine**, seção da
  listagem da **Parte A (0000H–0F54H)** de
  **The Complete Timex TS1000/Sinclair ZX81
  ROM Disassembly**, de **Ian Logan**
  (Melbourne House, **1982**; a Parte B é com
  Frank O'Hara): o byte 34 encerra a
  operação do restart 0028; a sub-rotina em
  002B faz POP AF, EXX, EX (SP),HL, EXX e
  RET;
- o sumário e o corpo da edição conferem:
  a Parte A cobre 0000H–0F54H da ROM de 8K
  do ZX81/TS1000, e a seção fica entre "The
  'FP-Calculator' Restart" e "The 'Make BC
  Spaces' Restart". É material do
  ZX81/TS1000, não de Spectrum nem de ZX80.

Um primeiro substituto, **The 'Collect Next
Character' Restart**, foi abandonado por
colisão: outro conversor da sequência 471
criou em paralelo a pasta com esse slug
antes da renomeação desta pasta.

Anti-duplicado: slug
`the-end-calc-subroutine`, título e fonte
livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen e as pastas criadas em paralelo
na sequência 471 — livres. A pasta reservada
`cogitado-cornmen-apprentice-rat/` foi
renomeada para `the-end-calc-subroutine/`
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
  em ciclo, tiradas da seção: **ENDERECO**
  (a sub-rotina fica em 002B), **BYTE** (o
  byte 34 encerra a operação), **ENCERRA**
  (encerra operação do restart 0028),
  **PRIMEIRA** (a primeira instrução é
  POP AF), **TROCA** (troca os conjuntos com
  EXX), **PILHA** (EX (SP) troca o topo com
  HL) e **ANO** (a Parte A da desmontagem é
  de 1982).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0028/0030/0038,
  01/28/38, 0018/0010/0020, EXX/RET/PUSH HL,
  HALT/NOP/DI, DE/BC/AF, 1981/1983/1980);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de TROCA e PILHA.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é comentário impresso de
  desmontagem da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as
  7 perguntas da seção, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (002B, byte 34, restart 0028, POP AF, EXX,
  EX (SP),HL, 1982).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-end-calc-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-end-calc-subroutine.wav` / `.cas` | `the-end-calc-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-end-calc-subroutine-mono.wav` / `.cas` | `the-end-calc-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-end-calc-subroutine-sg6.wav` / `.cas` | `the-end-calc-subroutine-sg6-basic.wav` / `.cas` |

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
| `the-end-calc-subroutine` | `$359D` |
| `the-end-calc-subroutine-basic` | `$377B` |
| `the-end-calc-subroutine-mono` | `$35C0` |
| `the-end-calc-subroutine-mono-basic` | `$379E` |
| `the-end-calc-subroutine-sg6` | `$3741` |
| `the-end-calc-subroutine-sg6-basic` | `$391F` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da seção,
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
