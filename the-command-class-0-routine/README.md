# The 'Command Class 0' Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 487 da frente ZX 81 - MC 1000.
A rotina de uma só instrução que marca
os comandos sem operando no BASIC da
ROM do ZX81 vira quiz: diante de uma
pergunta sobre a rotina, escolhe-se,
entre quatro cartões, a resposta certa,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Brakemen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **The 'Command Class 0' Routine**,
  seção da **Parte A (0000H–0F54H)** de
  **The Complete Timex TS1000/Sinclair
  ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): **CLASS-0** fica em
  **0D2D** e é uma só instrução,
  **CP A**, que liga o **flag zero**
  antes da chamada a **CHECK-END**
  (0D1D); cai em seguida na **CLASS-5**
  (0D2E), que chama CHECK-END se zero
  e salta à rotina do comando via
  **T-ADDR**; comandos como **STOP**,
  **CLS** e **COPY** são de classe 0,
  sem operando; a **tabela das sete
  classes** fica em **0D16**
  (deslocamento 17 até 0D2D);
- o sumário e o corpo da edição
  conferem: a Parte A lista THE
  'COMMAND CLASS 0' ROUTINE entre as
  rotinas de classes de comando, e o
  corpo traz a rotina em 0D2D com os
  fatos acima. É material do
  ZX81/TS1000, não de Spectrum nem de
  ZX80.

Anti-duplicado: slug
`the-command-class-0-routine`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 487 —
livres. A pasta reservada
`cogitado-brakemen-apprentice-rat/` foi
renomeada para
`the-command-class-0-routine/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem
foi copiada: a mecânica foi recriada a
partir do título e da descrição
pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível
  (fácil/normal/difícil), **B** alterna
  a cota (6 ou 10 acertos), **H** abre
  a ajuda com as 7 perguntas e
  **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7
  perguntas**, em ciclo, tiradas da
  rotina: **ONDE?** (CLASS-0 em 0D2D),
  **INSTR?** (a única instrução é CP A),
  **FLAG?** (CP A liga o flag zero),
  **SEGUE?** (cai na CLASS-5),
  **CHAMA?** (CHECK-END em 0D1D se
  zero), **COMANDO?** (STOP/CLS/COPY
  são classe 0) e **TABELA?** (tabela
  das classes em 0D16).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos da própria rotina
  (0D28/0D2E/0D92, CP 76/RET NZ/
  POP BC, CARRY/SINAL/PARID,
  CLASS-3/6/1, 0F55/111C/0DA6,
  classes 3/5/6, 0D1D/0C58/0D92);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de INSTR e COMANDO. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta,
  **R** recomeça, **T** volta ao
  título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota
  e vidas; a linha de informação mostra
  rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de
  referência da desmontagem da ROM;
  virou partida solo curta: quiz de 4
  cartões sobre as 7 perguntas da
  rotina, com distratores vizinhos,
  níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente. Da seção
  vêm o tema, o título e os fatos
  (0D2D, CP A, flag zero, CLASS-5,
  CHECK-END em 0D1D, STOP/CLS/COPY
  classe 0 e tabela em 0D16).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-command-class-0-routine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-command-class-0-routine.wav` / `.cas` | `the-command-class-0-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-command-class-0-routine-mono.wav` / `.cas` | `the-command-class-0-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-command-class-0-routine-sg6.wav` / `.cas` | `the-command-class-0-routine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos
e destaques vermelhos. Na RG6,
desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto
  Freeway, `-Cz--audio -Cz--fast`;
  modo de jogo (gaming mode) e IRQ
  própria.
- Matriz de teclado direta via
  AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas
  alteradas (pergunta, cartões,
  placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido
  no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-command-class-0-routine` | `$351E` |
| `the-command-class-0-routine-basic` | `$36FC` |
| `the-command-class-0-routine-mono` | `$3541` |
| `the-command-class-0-routine-mono-basic` | `$371F` |
| `the-command-class-0-routine-sg6` | `$36C2` |
| `the-command-class-0-routine-sg6-basic` | `$38A0` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`,
  `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem
  pokes, com piloto que lê a pergunta
  da memória, confere a resposta certa
  da rotina, cartões distintos e
  resposta única, move o cursor 2×2
  nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra
    preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e
  desenho em simulação Z80; não prova
  carga de fita, som, teclado/joystick
  físicos nem temporização em hardware
  real.
- A SG6 é tela cheia em blocos: não
  mistura texto e blocos célula a
  célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa
  versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em
  hardware real pode ser necessário
  recompilar sem essa opção.
- Pasta completa com 40 itens.
