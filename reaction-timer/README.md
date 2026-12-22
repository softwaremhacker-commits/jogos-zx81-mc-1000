# Reaction Timer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 382 da frente ZX 81 - MC 1000. Espere a
lâmpada acender — depois de uma espera aleatória — e
aperte o mais rápido que puder: o tempo sai numa
escala de 0 a 60, como no programa original. Apertar
antes é trapaça; demorar é lento. Os dois custam vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Driver and
the Rat”** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Reaction Timer**, programa **12 (1K)** do
  **Apêndice 3** (Programs for the ZX81) de
  ***ZX81 BASIC Book***, de **Robin Norman**,
  editora **Newnes**, **1982**, páginas **135–136**;
- o corpo do livro confirma o ZX81: após uma pausa
  aleatória a tela limpa, aperta-se qualquer tecla e o
  tempo de reação sai numa escala de 0 a 60, com
  “CHEAT” se apertar antes do início, “SLOW” se
  demorar, e a indicação de que 25 é a média.

Anti-duplicado: slug `reaction-timer`, título, variantes
(`reaction timer`, `reactiontimer`) e fonte
livro+página foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/` — livres. O
programa 3 do mesmo livro, Random Barchart, foi
evitado por já existir um Bar Chart convertido. A
pasta reservada `cogitado-driver-rat/` foi renomeada
para `reaction-timer/` só após confirmar que o destino
não existia e que nenhum outro conversor da sequência
382 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 reações),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada mostra “ESPERE...” com a lâmpada apagada
  por um tempo aleatório. Quando ela acende (“AGORA!”),
  aperte **M** (ou o fogo do joystick 1) o mais rápido
  possível. A barra da escala 0–60 sobe 2 por quadro,
  com a marca da meta e a marca da média 25 do
  original.
- Apertar durante a espera é **trapaça** (o “CHEAT” do
  original) e custa uma vida. Passar da meta — ou
  deixar a escala passar de 60, o “SLOW” do original —
  também custa uma vida.
- **Pontos:** 100 menos o tempo marcado, mais 25 de
  bônus se o tempo ficar até a média 25. São **4 tipos
  de sinal** em rodízio, um por rodada.
- **Níveis:** fácil, meta 36 e espera mais longa;
  normal, meta 30; difícil, meta 24 e espera mais
  curta.
- **Cota:** 6 reações dentro da meta (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, reações/cota e vidas; as
  linhas de informação mostram o sinal da rodada, a
  meta e o tempo correndo.

## Adaptações declaradas

- Do original vêm o título, a fonte, a espera
  aleatória, o sinal para apertar, a escala 0–60, a
  média 25 e as faltas de trapaça (“CHEAT”) e lentidão
  (“SLOW”). A lâmpada como sinal visual, os 4 tipos de
  sinal em rodízio, as metas por nível, os pontos, as
  vidas e a cota de 6/10 reações são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (M ou fogo do joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/reaction-timer.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `reaction-timer.wav` / `reaction-timer.cas` | `reaction-timer-basic.wav` / `reaction-timer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `reaction-timer-mono.wav` / `reaction-timer-mono.cas` | `reaction-timer-mono-basic.wav` / `reaction-timer-mono-basic.cas` |
| SG6 em blocos | `reaction-timer-sg6.wav` / `reaction-timer-sg6.cas` | `reaction-timer-sg6-basic.wav` / `reaction-timer-sg6-basic.cas` |

Na CG6, fundo verde, lâmpada e barra vermelhas, texto
e cruz amarelos, marcas azuis. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `reaction-timer` | `$32E2` |
| `reaction-timer-basic` | `$34C0` |
| `reaction-timer-mono` | `$328B` |
| `reaction-timer-mono-basic` | `$3469` |
| `reaction-timer-sg6` | `$31B4` |
| `reaction-timer-sg6-basic` | `$3392` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o sinal e aperta M até cumprir a cota de 6
  pelo teclado e reage com o fogo do joystick 1, além
  de trapaça apertando na espera, lentidão sem
  apertar, pausa, cota 10, nível difícil e derrota:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre
    branco);
  - SG6: **99/99**.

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
