# Memory Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 557 da frente ZX 81 - MC 1000. Quiz sobre o
utilitário que mede a memória de um programa no ZX81:
leia a pergunta e acerte o cartão com a resposta certa
antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Monroemen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — é
conto/fábula clássica. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Memory Program**, de **T R Carey**, type-in para
  **ZX81** (mais adequado ao 16K) em ***Sinclair
  Programs***, edição de **junho de 1983**, página
  **38**;
- o corpo da edição confere a mecânica: o programa
  diz quanta memória um programa usa — total da
  máquina, programa, variáveis e sobra — em bytes
  (dividir por 1.024 para KB); digita-se o programa a
  medir, depois este, e roda-se com `RUN 9996`. É
  material ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `memory-program`, título,
variantes com e sem hífen e fonte+edição+página foram
conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 557 (Halseymen, Harrismen e Junctioncitymen
Apprentice Rat) — livres. É distinto de *Memory*,
*Memory Game* e *Memory Test*, já convertidos.
Candidatos descartados da mesma edição: ESP (p. 24) e
Moonshot (p. 39) são de Spectrum no corpo da edição,
apesar do sumário, e Planks (p. 39, ZX81 1K) já estava
convertido. A pasta reservada
`cogitado-monroemen-apprentice-rat/` foi renomeada
para `memory-program/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública da revista, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por pergunta), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e respostas, e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada traz uma das **7 perguntas** do
  utilitário (mede a **memória**; valores em
  **bytes**; para KB divide por **1024**; comando
  `RUN` **9996**; autor **Carey**; mais adequado ao
  ZX81 de **16K**; mostra também a **sobra**) e **4
  cartões**; mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- O utilitário virou quiz de 4 cartões sobre 7
  perguntas, com níveis, cota 6/10, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida
  solo curta. Do original vêm a medição de memória
  (total, programa, variáveis e sobra), os bytes, a
  divisão por 1.024, o `RUN 9996`, o autor e o ZX81
  16K.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/memory-program.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `memory-program.wav` / `memory-program.cas` | `memory-program-basic.wav` / `memory-program-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `memory-program-mono.wav` / `memory-program-mono.cas` | `memory-program-mono-basic.wav` / `memory-program-mono-basic.cas` |
| SG6 em blocos | `memory-program-sg6.wav` / `memory-program-sg6.cas` | `memory-program-sg6-basic.wav` / `memory-program-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `memory-program` | `$34EC` |
| `memory-program-basic` | `$36CA` |
| `memory-program-mono` | `$350F` |
| `memory-program-mono-basic` | `$36ED` |
| `memory-program-sg6` | `$3690` |
| `memory-program-sg6-basic` | `$386E` |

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
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
