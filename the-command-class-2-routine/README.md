# The 'Command Class 2' Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 489 da frente ZX 81 - MC 1000.
A rotina da classe de comando 2 do
BASIC da ROM do ZX81 vira quiz: diante
de uma pergunta sobre a rotina,
escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Lampmen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **The 'Command Class 2' Routine**,
  seção da **Parte A (0000H–0F54H)** de
  **The Complete Timex TS1000/Sinclair
  ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): o valor atribuído
  a uma variável num **LET** ou em
  resposta a um **INPUT** é avaliado
  chamando **SCANNING** (**0F55**);
  **CLASS-2** fica em **0D6B**, confere
  o tipo pelo **bit 6** de **FLAGS**
  (tipo errado dá **REPORT-C**, em
  **0D9A**) e, se apropriado, salta
  indiretamente para a rotina **LET**
  em **1321**;
- o sumário e o corpo da edição
  conferem: a Parte A lista THE
  'COMMAND CLASS 2' ROUTINE entre as
  rotinas de classes de comando, e o
  corpo traz a rotina em 0D6B com os
  fatos acima. É material do
  ZX81/TS1000, não de Spectrum nem
  de ZX80.

Anti-duplicado: slug
`the-command-class-2-routine`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 489 —
livres. A pasta reservada
`cogitado-lampmen-apprentice-rat/` foi
renomeada para
`the-command-class-2-routine/` só após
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
  rotina: **ONDE?** (CLASS-2 em 0D6B),
  **SCAN?** (SCANNING em 0F55),
  **VALOR?** (valor avaliado por SCAN),
  **LET?** (salto para LET em 1321),
  **REPORT?** (REPORT-C em 0D9A),
  **BIT6?** (tipo é o bit 6 de FLAGS) e
  **BIT7?** (bit 7 salta a CLASS-END,
  em 0D3A).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos da própria rotina
  (0D3C/0D85/0D92, 0D6B/1321/0D9A,
  LET/INPUT/PRINT, 0D6B/0F55/0D3A,
  0D4B/0D22/0D3A, BIT7/BIT0/BIT1,
  0D22/0D9A/1321);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de SCAN e LET. **Cota:** 6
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
  (valor de LET/INPUT avaliado por
  SCANNING em 0F55, CLASS-2 em 0D6B,
  tipo no bit 6 de FLAGS, REPORT-C
  em 0D9A, salto para LET em 1321 e
  bit 7 para CLASS-END em 0D3A).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-command-class-2-routine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-command-class-2-routine.wav` / `.cas` | `the-command-class-2-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-command-class-2-routine-mono.wav` / `.cas` | `the-command-class-2-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-command-class-2-routine-sg6.wav` / `.cas` | `the-command-class-2-routine-sg6-basic.wav` / `.cas` |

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
| `the-command-class-2-routine` | `$34C5` |
| `the-command-class-2-routine-basic` | `$36A3` |
| `the-command-class-2-routine-mono` | `$34E8` |
| `the-command-class-2-routine-mono-basic` | `$36C6` |
| `the-command-class-2-routine-sg6` | `$3669` |
| `the-command-class-2-routine-sg6-basic` | `$3847` |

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
