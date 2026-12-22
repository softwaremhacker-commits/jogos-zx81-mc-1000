# The 'Nmi-Ret' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 577 da frente ZX 81 - MC 1000. Quiz sobre a
seção NMI-RET da ROM do ZX81/TS1000: leia a pergunta e
acerte o cartão com a resposta certa antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Elktonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por uma seção ZX81
confirmada ainda não convertida:

- **The 'Nmi-Ret' Section**, em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly* (Ian Logan e
  Frank O'Hara, Melbourne House, 1982), Parte A
  (0000H–0F54H), rotina The 'NMI' Routine, rótulo
  **NMI-RET (006D)**;
- o corpo da edição confere a mecânica: a rotina é
  entrada quando ocorre a interrupção NMI do modo
  SLOW; troca `EX AF,AF'`, faz `INC A` e salta
  `JP M` para NMI-RET (006D) ou `JR Z` para NMI-CONT
  (006F); em NMI-RET troca `EX AF,AF'` de volta e
  retorna com `RET`. É material ZX81/TS1000, não
  Spectrum nem ZX80, e é distinto da rotina NMI e do
  Prepare for 'Slow' Display, já convertidos.

Anti-duplicado: slug `the-nmi-ret-section`, título,
variantes com e sem hífen (`nmi-ret`, `nmi ret`,
`nmiret`) e fonte+edição+seção/rótulo (NMI-RET, 006D)
foram conferidos nos 3 catálogos, em `repo/` e em
todas as pastas `sequencia-*/` das três faixas —
livres. A pasta reservada
`cogitado-elktonmen-apprentice-rat/` foi renomeada
para `the-nmi-ret-section/` logo ao decidir o
substituto (reserva imediata), e as pastas de
`sequencia-577/` e `sequencia-578/` foram reconferidas
antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da seção, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por pergunta), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e respostas, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada traz uma das **7 perguntas** da seção
  (NMI-RET começa em 006D; salta para ele o `JP M`;
  antes do salto faz `INC A`; em NMI-RET troca
  `AF,AF'` — no cartão, `AF,AF`; depois da troca faz
  `RET`; a rotina é a NMI; entra no modo SLOW)
  e **4 cartões**; mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- A seção virou quiz de 4 cartões sobre 7 perguntas,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Da seção vêm o endereço 006D, o salto `JP M`,
  o `INC A` anterior, a troca `EX AF,AF'`, o `RET`, a
  rotina NMI e o modo SLOW.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-nmi-ret-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-nmi-ret-section.wav` / `the-nmi-ret-section.cas` | `the-nmi-ret-section-basic.wav` / `the-nmi-ret-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-nmi-ret-section-mono.wav` / `the-nmi-ret-section-mono.cas` | `the-nmi-ret-section-mono-basic.wav` / `the-nmi-ret-section-mono-basic.cas` |
| SG6 em blocos | `the-nmi-ret-section-sg6.wav` / `the-nmi-ret-section-sg6.cas` | `the-nmi-ret-section-sg6-basic.wav` / `the-nmi-ret-section-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-nmi-ret-section` | `$34DA` |
| `the-nmi-ret-section-basic` | `$36B8` |
| `the-nmi-ret-section-mono` | `$34FD` |
| `the-nmi-ret-section-mono-basic` | `$36DB` |
| `the-nmi-ret-section-sg6` | `$367E` |
| `the-nmi-ret-section-sg6-basic` | `$385C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que joga pelo
  teclado até cumprir a cota de 6 (com vida extra na
  metade), testa pausa/R/T, cota 10, Q inerte, e pelo
  joystick 1 acerta e depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
