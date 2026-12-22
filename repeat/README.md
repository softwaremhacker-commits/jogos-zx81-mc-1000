# Repeat — TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 593 da frente ZX 81 - MC 1000, fila A. Uma
letra da fileira superior do teclado surge grande no
centro da tela: digite essa letra antes que o tempo
acabe. A cada acerto, o tempo permitido encurta.

## Origem e troca declarada

O cogitado reservado da sequência era **“Boisemen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in TS1000 confirmado ainda não convertido:

- **Repeat**, Programa 4 do livro *Munchers: The
  Ultimate Timex/Sinclair Games Book*, de **Yin Chiu e
  Henry Mullish**, McGraw-Hill, 1984, Parte I (jogos
  para o Timex/Sinclair 1000), capítulo 4, pp. 30–32;
- o corpo do livro foi conferido: o objetivo é digitar
  a letra que aparece no meio da tela o quanto antes
  depois de exibida; acertando dentro do tempo, soma-se
  um ponto e a próxima letra é apresentada, mas o tempo
  permitido encurta a cada tentativa seguinte; erro ou
  atraso encerra a partida indicando a letra perdida,
  com as mensagens de acerto e de erro piscando na tela;
  o conjunto de letras vem da fileira superior do
  teclado (QWERTYUIOP) — não é Spectrum nem ZX80.
  Candidato descartado no corpo da edição: “Bip”, do
  sumário de *70 Games for the Timex/Sinclair 1000 and
  1500* (Tim Hartnell, Addison-Wesley, 1983, p. 131), é
  na verdade **Flip**, já convertido.

Anti-duplicado: slug `repeat`, título, variantes com e
sem hífen e fonte+edição+página foram conferidos nos
três catálogos (principal e faixas B e C), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas
paralelas, incluindo as sequências 593 e 594
reconferidas antes de finalizar — livres. A pasta
reservada `cogitado-boisemen-apprentice-rat/` foi
renomeada para `repeat/` logo após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo inicial para digitar a
  letra: 10, 7 ou 5 segundos), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com um exemplo,
  e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle,
  sem misturar.
- A letra surge grande no centro, com a fileira
  **WERTYUIOP** embaixo e a barra de tempo. No teclado,
  digite direto a letra mostrada. No joystick 1, mova o
  cursor pela fileira com esquerda/direita e confirme
  com fogo. Acerto vale 100 pontos, mais bônus pelo
  tempo que sobrou.
- O tempo encurta 0,5 segundo a cada acerto (e um pouco
  mais a cada subida de nível, a cada 4 acertos), até o
  mínimo de 2 segundos. Errar a letra ou deixar o tempo
  acabar custa uma vida e mostra qual era a letra.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1 — por isso ele não entra na
  fileira de letras.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra nível, rodada e tempo
  restante.

## Adaptações declaradas

- A fileira original é QWERTYUIOP; aqui ela é
  WERTYUIOP (9 letras), sem o Q, que no MC-1000 é o
  “baixo” do joystick 1 e fica inerte no teclado.
- No original, um erro ou atraso encerra a partida na
  hora. Aqui custa 1 das 3 vidas, no padrão da frente
  para partida solo curta. No joystick 1, responde-se
  com cursor e fogo em vez de digitar a letra.
- Níveis de tempo inicial, encurtamento de 0,5 segundo
  por acerto com mínimo de 2 segundos, cota 6/10, vidas
  e bônus são acréscimos do padrão da frente. Do
  original vêm a letra no centro da tela, a fileira
  superior do teclado, o tempo que encurta a cada
  acerto e a indicação da letra perdida.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (letra direta no teclado ou
  cursor e fogo no joystick 1).

## Versões e fitas

O mesmo fonte C (`src/repeat.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `repeat.wav` / `repeat.cas` | `repeat-basic.wav` / `repeat-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `repeat-mono.wav` / `repeat-mono.cas` | `repeat-mono-basic.wav` / `repeat-mono-basic.cas` |
| SG6 em blocos | `repeat-sg6.wav` / `repeat-sg6.cas` | `repeat-sg6-basic.wav` / `repeat-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho (a letra grande e o cursor da fileira). Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a letra grande, o cursor da
  fileira, a barra de tempo e as linhas alteradas são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `repeat` | `$2DB2` |
| `repeat-basic` | `$2F90` |
| `repeat-mono` | `$2DD5` |
| `repeat-mono-basic` | `$2FB3` |
| `repeat-sg6` | `$2F4A` |
| `repeat-sg6-basic` | `$3128` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  letra alvo, o tempo da rodada e o encurtamento, joga
  pelo teclado digitando a letra certa até cumprir a
  cota de 6 acertos (com vida extra na metade e subida
  de nível), testa pausa/R/T, cota 10 e Q inerte, e pelo
  joystick 1 acerta uma letra com cursor e fogo e depois
  erra de propósito até perder as vidas:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
