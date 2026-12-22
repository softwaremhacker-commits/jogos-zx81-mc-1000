# The 'Scroll' Command Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 486 da frente ZX 81 - MC 1000.
A rotina do comando SCROLL na ROM do
ZX81 vira quiz: diante de uma pergunta
sobre a rotina, escolhe-se, entre
quatro cartões, a resposta certa,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Roofmen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **The 'Scroll' Command Routine**,
  seção da **Parte A (0000H–0F54H)** de
  **The Complete Timex TS1000/Sinclair
  ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): **SCROLL** fica em
  **0C0E**, ajusta **DF-CC** e **S-POSN**
  para a próxima impressão ocorrer no
  início da linha de baixo + 1, abre
  com **LD B,(DF-SZ)** e **LD C,+21**,
  chama **LOC-ADDR** (0918) e
  **ONE-SPACE** (099B), move o arquivo
  de tela inteiro sobre a primeira
  linha e salta para **RECLAIM-1**
  (0A5D);
- o sumário e o corpo da edição
  conferem: a Parte A lista THE
  'SCROLL' COMMAND ROUTINE entre as
  rotinas de impressão, e o corpo traz
  a rotina em 0C0E com os fatos acima.
  É material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug
`the-scroll-command-routine`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 486 —
livres; distinto de Scroll, Scroll
Backwards, Scrolling That Screen
Window e Scrollvaders, já convertidos.
A pasta reservada
`cogitado-roofmen-apprentice-rat/` foi
renomeada para
`the-scroll-command-routine/` só após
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
  rotina: **ONDE?** (SCROLL em 0C0E),
  **AJUSTA?** (DF-CC e S-POSN),
  **ABRE?** (LD B,(DF-SZ)),
  **COLUNA?** (LD C,+21),
  **ESPACO?** (depois de LOC-ADDR,
  chama ONE-SPACE), **MOVE?** (a tela
  sobre a linha 1) e **SALTA?** (salta
  para RECLAIM).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos da própria rotina
  (0C29/0A2A/0A5D, DF-SZ/D-FILE/CH-ADD,
  DF-CC/S-POSN/D-FILE, +20/+22/+76,
  LOCADDR/RECLAIM/PRINT,
  ULTIMA/EDICAO/VARIAVE,
  CLS/PRINT/LPRINT);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de AJUSTA e MOVE. **Cota:** 6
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
  (0C0E, DF-CC/S-POSN, LD B,(DF-SZ),
  LD C,+21, LOC-ADDR, ONE-SPACE, tela
  sobre a primeira linha e RECLAIM-1).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-scroll-command-routine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-scroll-command-routine.wav` / `.cas` | `the-scroll-command-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-scroll-command-routine-mono.wav` / `.cas` | `the-scroll-command-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-scroll-command-routine-sg6.wav` / `.cas` | `the-scroll-command-routine-sg6-basic.wav` / `.cas` |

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
| `the-scroll-command-routine` | `$3515` |
| `the-scroll-command-routine-basic` | `$36F3` |
| `the-scroll-command-routine-mono` | `$3538` |
| `the-scroll-command-routine-mono-basic` | `$3716` |
| `the-scroll-command-routine-sg6` | `$36B9` |
| `the-scroll-command-routine-sg6-basic` | `$3897` |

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
