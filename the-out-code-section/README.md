# The 'Out-Code' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 559 da frente ZX 81 - MC 1000. Quiz sobre a
seção OUT-CODE da ROM do ZX81/TS1000: leia a pergunta e
acerte o cartão com a resposta certa antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Roseburgmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por uma seção ZX81
confirmada ainda não convertida:

- **The 'Out-Code' Section**, em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly* (Ian Logan e
  Frank O'Hara, Melbourne House, 1982), Parte A,
  subrotina PRINTING, item i) Printing digits, rótulo
  **OUT-CODE (07EB)**;
- o corpo da edição confere a mecânica: OUT-CODE faz
  `LD E,+1C` e `ADD A,E`, somando o dígito em A
  (0 a 9) ao código do zero no conjunto ZX81 (+1C)
  e caindo em OUT-CH (07EE), que imprime o dígito.
  É material ZX81/TS1000, não Spectrum nem ZX80, e
  é distinto de Out-Digit, Digit-Inc, Lead-Sp e
  Out-Ch, já convertidos (estes só citam OUT-CODE
  como destino/chamada, sem convertê-lo).

Anti-duplicado: slug `the-out-code-section`, título,
variantes com e sem hífen (`out-code`, `out code`,
`outcode`) e fonte+edição+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/` (incluindo as paralelas da 559) —
livres. A pasta reservada
`cogitado-roseburgmen-apprentice-rat/` foi renomeada
para `the-out-code-section/` só após confirmar que o
destino não existia.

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
  (início 07EB; primeiro `LD E,+1C`; +1C é o código
  do zero; depois `ADD A,E`; cai em OUT-CH 07EE;
  A vale 0 a 9; imprime o dígito)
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
  curta. Da seção vêm o endereço 07EB, o `LD E,+1C`,
  o +1C como código do zero, o `ADD A,E`, a queda
  em OUT-CH (07EE), o A de 0 a 9 e a impressão do
  dígito.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-out-code-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-out-code-section.wav` / `the-out-code-section.cas` | `the-out-code-section-basic.wav` / `the-out-code-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-out-code-section-mono.wav` / `the-out-code-section-mono.cas` | `the-out-code-section-mono-basic.wav` / `the-out-code-section-mono-basic.cas` |
| SG6 em blocos | `the-out-code-section-sg6.wav` / `the-out-code-section-sg6.cas` | `the-out-code-section-sg6-basic.wav` / `the-out-code-section-sg6-basic.cas` |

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
| `the-out-code-section` | `$348E` |
| `the-out-code-section-basic` | `$366C` |
| `the-out-code-section-mono` | `$34B1` |
| `the-out-code-section-mono-basic` | `$368F` |
| `the-out-code-section-sg6` | `$3632` |
| `the-out-code-section-sg6-basic` | `$3810` |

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
