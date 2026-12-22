# Artillery with Motion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 553 da frente ZX 81 - MC 1000. O alvo está
a milhares de jardas: acerte o cartão com a elevação
do impacto direto antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Mountangelmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Artillery with Motion**, de **Chuck Dawson**,
  type-in em *SYNC*, vol. 1, nº 6, novembro/dezembro
  de 1981, p. 39;
- o corpo da edição foi conferido (ZX81, não Spectrum
  nem ZX80): a listagem 2 é a versão **ZX81 SLOW mode**
  (adaptada por David Grosjean), 8K ROM e 1K RAM — a
  listagem 1, ZX80 8K ROM, não foi usada. O jogador
  recebe o alcance do alvo em jardas, entra a elevação
  de 0 a 90 graus e vê o projétil voar em arco até o
  impacto; continua atirando até o impacto direto.

Anti-duplicado: slug `artillery-with-motion`, título,
variantes com e sem hífen (`artillerywithmotion`) e
fonte+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as paralelas da sequência 553 (Hubbardmen, Woodburnmen
e Gervaismen Apprentice Rat) — livres. A pasta
reservada `cogitado-mountangelmen-apprentice-rat/` foi
renomeada para `artillery-with-motion/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com a tabela de
  alcance, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada é de um de três tipos, com **4 cartões**:
  **TIRO BAIXO** (alvo em jardas, elevação menor que
  45), **TIRO ALTO** (o mesmo alcance com elevação
  maior que 45, espelhada em 90−elevação) e **QUAL O
  ALCANCE** (dada a elevação, o alcance em jardas). A
  tabela é: 10 graus → 16000, 20 → 31000, 30 → 42000,
  40 → 47000 e 45 → 48000 jardas (o máximo). Mova o
  cursor com **O/P/A/Z** (ou as direções do joystick 1)
  e confirme com **M** (ou fogo). Acerto vale 100
  pontos mais bônus de tempo e de sequência (e 50 a
  mais na rodada de alcance); erro ou tempo esgotado
  custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O tiro com projétil em voo virou quiz de 4 cartões
  sobre elevação e alcance, com a dica do alcance
  máximo (48000 jardas a 45 graus) na tela, níveis,
  cota 6/10, vidas, pontos e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o alvo com alcance em jardas, a elevação de 0 a
  90 graus, o espelho acima de 45 graus e o impacto
  direto como objetivo.
- A tabela de alcance em cinco elevações (10/20/30/40/
  45 graus) resume a curva do tiro para os cartões.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/artillery-with-motion.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `artillery-with-motion.wav` / `artillery-with-motion.cas` | `artillery-with-motion-basic.wav` / `artillery-with-motion-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `artillery-with-motion-mono.wav` / `artillery-with-motion-mono.cas` | `artillery-with-motion-mono-basic.wav` / `artillery-with-motion-mono-basic.cas` |
| SG6 em blocos | `artillery-with-motion-sg6.wav` / `artillery-with-motion-sg6.cas` | `artillery-with-motion-sg6-basic.wav` / `artillery-with-motion-sg6-basic.cas` |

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
| `artillery-with-motion` | `$31C5` |
| `artillery-with-motion-basic` | `$33A3` |
| `artillery-with-motion-mono` | `$31E8` |
| `artillery-with-motion-mono-basic` | `$33C6` |
| `artillery-with-motion-sg6` | `$3369` |
| `artillery-with-motion-sg6-basic` | `$3547` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  tabela elevação/alcance e os 4 cartões, joga pelo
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
