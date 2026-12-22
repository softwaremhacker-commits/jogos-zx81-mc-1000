# The 'Organization of Memory Chapter' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 805 da frente ZX 81 - MC 1000. Quiz de
4 cartões sobre a seção: quiz de 4 cartoes sobre 7 perguntas do capitulo 27 (pagina 169, numero, seguinte, total de 28, titulo, autor e ano), cursor O/P/A/Z ou joystick 1, M/fogo confirma.

## Origem e troca declarada

O cogitado reservado da sequência era **“Marbleharbourkeepers Apprentice and the Cat”**.
Não foi localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por uma seção ZX81
confirmada ainda não convertida:

- **The 'Organization of Memory Chapter' Section, capitulo 27 (Organization of Memory, p. 169) do manual ZX81 BASIC Programming, de Steven Vickers, Sinclair Research, 2a edicao, 1981**;
- corpo/índice conferidos: é material ZX81, não
  Spectrum nem ZX80.

Anti-duplicado: slug `the-organization-of-memory-chapter-section`, título, variantes com
e sem hífen e fonte+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as faixas paralelas —
livres. A pasta foi reservada criando
`sequencia-805/the-organization-of-memory-chapter-section/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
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

O mesmo fonte C (`src/the-organization-of-memory-chapter-section.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-organization-of-memory-chapter-section.wav` / `the-organization-of-memory-chapter-section.cas` | `the-organization-of-memory-chapter-section-basic.wav` / `the-organization-of-memory-chapter-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-organization-of-memory-chapter-section-mono.wav` / `the-organization-of-memory-chapter-section-mono.cas` | `the-organization-of-memory-chapter-section-mono-basic.wav` / `the-organization-of-memory-chapter-section-mono-basic.cas` |
| SG6 em blocos | `the-organization-of-memory-chapter-section-sg6.wav` / `the-organization-of-memory-chapter-section-sg6.cas` | `the-organization-of-memory-chapter-section-sg6-basic.wav` / `the-organization-of-memory-chapter-section-sg6-basic.cas` |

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
| `the-organization-of-memory-chapter-section` | `$30A0` |
| `the-organization-of-memory-chapter-section-basic` | `$327E` |
| `the-organization-of-memory-chapter-section-mono` | `$30C3` |
| `the-organization-of-memory-chapter-section-mono-basic` | `$32A1` |
| `the-organization-of-memory-chapter-section-sg6` | `$3244` |
| `the-organization-of-memory-chapter-section-sg6-basic` | `$3422` |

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
