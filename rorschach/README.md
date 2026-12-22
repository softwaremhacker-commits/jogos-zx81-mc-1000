# Rorschach — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 612 da frente ZX 81 - MC 1000, fila A. A mancha
de tinta nasce à esquerda: espelhe a tinta na metade
direita antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Centralcitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda não
convertido:

- **Rorschach**, programa **nº 6 do lado 1K** da fita da
  revista-cassete ***Synchro-Sette***, **vol. 1, nº 1,
  abril de 1982**, seção **This Month's Cassette Programs**,
  páginas **3–4** (revista de assinatura para o ZX-81; cada
  programa vinha gravado duas vezes na fita do mês);
- o corpo da edição confere a mecânica: é a versão de
  computador do velho **teste da mancha de tinta** — olhar o
  padrão desenhado na tela e determinar o que ele parece; o
  padrão continua se desenhando até o computador ficar sem
  memória, como exemplo da capacidade do ZX-81 em gráficos
  aleatórios. Não é Spectrum nem ZX80.

Anti-duplicado: slug `rorschach`, título e fonte
revista+edição+seção foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 611 e 612 do lote,
reconferidas logo após renomear a pasta reservada para
`rorschach/` e antes de finalizar — livres.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 manchas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A mancha aparece na **metade esquerda** de uma grade
  12×8 (10 a 20 células de tinta, mais densa perto do
  centro). A linha de informação mostra a tinta certa sobre
  o alvo e os erros (`TINTA 4/20 E0` — erro é tinta posta
  onde o espelho não tem), e embaixo a rodada e o tempo
  (`R1 T57`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  na metade direita; **M** (ou fogo) põe/tira tinta.
  Completar o espelho sem erros fecha a mancha: **+100**
  mais **+2 por segundo restante**. O tempo acabar custa
  uma vida.
- Nível (A): tempo de **60/45/30 segundos** conforme
  fácil/normal/difícil.
- **Cota:** 6 manchas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm a mancha de tinta aleatória desenhada na
  tela e o tema do teste. Para virar partida jogável, a
  mancha nasce só na metade esquerda e o jogador a espelha
  na direita contra o relógio, em vez de apenas olhar o
  padrão se desenhar e dizer o que parece; níveis, vidas,
  cota, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/rorschach.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rorschach.wav` / `rorschach.cas` | `rorschach-basic.wav` / `rorschach-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rorschach-mono.wav` / `rorschach-mono.cas` | `rorschach-mono-basic.wav` / `rorschach-mono-basic.cas` |
| SG6 em blocos | `rorschach-sg6.wav` / `rorschach-sg6.cas` | `rorschach-sg6-basic.wav` / `rorschach-sg6-basic.cas` |

Na CG6, fundo azul, tinta e linha de informação em vermelho,
cursor, textos e eixo do espelho em amarelo. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a célula anterior e a nova do
  cursor, a célula alternada e as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rorschach` | `$2B85` |
| `rorschach-basic` | `$2D63` |
| `rorschach-mono` | `$2BAC` |
| `rorschach-mono-basic` | `$2D8A` |
| `rorschach-sg6` | `$2C25` |
| `rorschach-sg6-basic` | `$2E03` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  mancha e a tinta da grade, move o cursor e espelha as
  células certas — fecha a cota de 6 manchas pelo teclado e
  uma mancha pelo joystick 1, além de Q inerte, pausa, cota
  10 e derrota pelo tempo esgotado:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
