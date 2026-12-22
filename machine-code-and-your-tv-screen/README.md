# Machine Code and Your TV Screen — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 552 da frente ZX 81 - MC 1000. Uma pergunta
sobre o arquivo de tela do ZX81 aparece com 4 cartões:
acerte a resposta antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Gladstonemen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
artigo ZX81/TS1000 confirmado ainda não convertido:

- **Machine Code and Your TV Screen**, de **Harry
  Doakes**, artigo na revista *SYNC* vol. 3 n. 4,
  julho/agosto de 1983, p. 86 (introdução ao código de
  máquina, parte 3);
- o corpo da edição foi conferido: é TS1000/ZX81
  (variável D-FILE em 16396/16397, arquivo de tela,
  código ENTER 118, POKE no arquivo de tela), não
  Spectrum nem ZX80.

Anti-duplicado: slug `machine-code-and-your-tv-screen`, título, variantes com e
sem hífen e fonte+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
552 (Oregoncitymen, Canbymen e Auroramen Apprentice
Rat) — livres. A pasta reservada
`cogitado-gladstonemen-apprentice-rat/` foi renomeada
para `machine-code-and-your-tv-screen/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com um exemplo,
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada mostra uma pergunta e **4 cartões**; um
  só é a resposta certa. São 7 perguntas do artigo:
  endereço do D-FILE (16396), onde o arquivo de tela
  começa sem programa (16509), código do ENTER (118),
  faixa dos códigos normais (0 a 63), faixa dos
  invertidos (128-191), o que muda com POKE DFILE+1,A
  (a primeira casa) e o que LD HL,(16396) carrega
  (o D-FILE). Mova o cursor com **O/P/A/Z** (ou as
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

- O artigo virou quiz de 4 cartões sobre o arquivo de
  tela, com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm os fatos perguntados
  (D-FILE, ENTER 118, faixas de códigos, POKE e
  LD HL,(16396)).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/machine-code-and-your-tv-screen.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `machine-code-and-your-tv-screen.wav` / `machine-code-and-your-tv-screen.cas` | `machine-code-and-your-tv-screen-basic.wav` / `machine-code-and-your-tv-screen-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `machine-code-and-your-tv-screen-mono.wav` / `machine-code-and-your-tv-screen-mono.cas` | `machine-code-and-your-tv-screen-mono-basic.wav` / `machine-code-and-your-tv-screen-mono-basic.cas` |
| SG6 em blocos | `machine-code-and-your-tv-screen-sg6.wav` / `machine-code-and-your-tv-screen-sg6.cas` | `machine-code-and-your-tv-screen-sg6-basic.wav` / `machine-code-and-your-tv-screen-sg6-basic.cas` |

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
| `machine-code-and-your-tv-screen` | `$3197` |
| `machine-code-and-your-tv-screen-basic` | `$3375` |
| `machine-code-and-your-tv-screen-mono` | `$31BA` |
| `machine-code-and-your-tv-screen-mono-basic` | `$3398` |
| `machine-code-and-your-tv-screen-sg6` | `$333B` |
| `machine-code-and-your-tv-screen-sg6-basic` | `$3519` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere as
  7 perguntas, os 4 cartões e a resposta certa de cada
  uma, joga pelo teclado até cumprir a cota de 6 (com
  vida extra na metade), testa pausa/R/T, cota 10, Q
  inerte, e pelo joystick 1 acerta e depois erra até
  perder as vidas:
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
