# Opcode 68: LD L,B — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 591 da frente ZX 81 - MC 1000, fila A.
Quiz de 4 cartões sobre a seção: 7 perguntas do
opcode 68h (hex, decimal 104, 1 byte, 4 T-states,
destino L, fonte B e próximo 69h), cursor O/P/A/Z
ou joystick 1, M/fogo confirma; cota de 6 ou 10
acertos.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Leaburgmen Apprentice Rat”**. Não foi localizada
edição ZX81/TS1000 confirmada desse título nas
buscas — nenhum jogo ZX81 com esse nome. Pela regra
de troca da frente, ele foi substituído por uma
seção ZX81 confirmada ainda não convertida:

- **Opcode 68: LD L,B**, seção do opcode 68h do
  capítulo 8, *A Dictionary of Machine Code*, de
  *Mastering Machine Code on Your ZX81*, de
  **Toni Baker** (Interface, 1981);
- o índice/corpo conferidos mostram o capítulo 8
  como o dicionário completo das instruções da
  máquina ZX81 — é material ZX81, não Spectrum
  nem ZX80. O 68h é o `LD L,B` da grade de cargas
  registrador→registrador: copia B para L, 1 byte,
  4 T-states, sem tocar nas flags.

Anti-duplicado: slug `opcode-68-ld-l-b`, título,
variantes com e sem hífen (`opcode 68`, `LD L,B`,
`68h`) e fonte+seção foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`
e `catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/` das três faixas paralelas —
livres, sem nenhuma ocorrência de “opcode 68”,
“LD L,B” ou “68h” nos três catálogos. Candidatos
descartados: **15 Puzzle**
(*Sinclair Programs*, janeiro/fevereiro de 1983,
p. 23 — o corpo/índice prova que é Spectrum, não
ZX81) e **opcode 67h LD H,A** (outro conversor da
própria sequência 591 reservou a pasta antes). A
pasta reservada `cogitado-leaburgmen-apprentice-rat/`
foi renomeada para `opcode-68-ld-l-b/` imediatamente
ao decidir o substituto, após confirmar que o
destino estava livre, sem aninhar em pasta alheia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública da seção, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo para responder: 20, 15
  ou 10 segundos), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com um exemplo, e
  **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe
  o controle, sem misturar.
- Cada rodada mostra a pergunta em 4 linhas e
  **4 cartões** abaixo; mova o cursor com
  **O/P/A/Z** (ou joystick 1) e confirme com **M**
  (ou fogo). Acerto vale pontos com bônus pelo
  tempo que sobrou e por acertos seguidos.
- Errar o cartão ou deixar o tempo acabar custa
  uma vida. São **3 vidas**; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- A seção original é referência técnica; aqui ela
  vira quiz de 4 cartões com 7 perguntas, no padrão
  da frente para partida solo curta: níveis de
  tempo, cota 6/10, 3 vidas, vida extra na metade,
  bônus 300 + 100/vida.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/opcode-68-ld-l-b.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `opcode-68-ld-l-b.wav` / `opcode-68-ld-l-b.cas` | `opcode-68-ld-l-b-basic.wav` / `opcode-68-ld-l-b-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `opcode-68-ld-l-b-mono.wav` / `opcode-68-ld-l-b-mono.cas` | `opcode-68-ld-l-b-mono-basic.wav` / `opcode-68-ld-l-b-mono-basic.cas` |
| SG6 em blocos | `opcode-68-ld-l-b-sg6.wav` / `opcode-68-ld-l-b-sg6.cas` | `opcode-68-ld-l-b-sg6-basic.wav` / `opcode-68-ld-l-b-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só cursor, cartões e linhas
  alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `opcode-68-ld-l-b` | `$2FED` |
| `opcode-68-ld-l-b-basic` | `$31CB` |
| `opcode-68-ld-l-b-mono` | `$3010` |
| `opcode-68-ld-l-b-mono-basic` | `$31EE` |
| `opcode-68-ld-l-b-sg6` | `$3191` |
| `opcode-68-ld-l-b-sg6-basic` | `$336F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  as 7 perguntas e os 4 cartões de cada rodada, joga
  pelo teclado até cumprir a cota de 6 acertos (com
  vida extra na metade), testa pausa/R/T, cota 10 e
  Q inerte, e pelo joystick 1 acerta e depois erra
  de propósito até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
