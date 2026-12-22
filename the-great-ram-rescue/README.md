# The Great RAM Rescue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 553 da frente ZX 81 - MC 1000. Uma pergunta
sobre o resgate da RAM interna do ZX81 aparece com 4 cartões:
acerte a resposta antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hubbardmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
artigo ZX81/TS1000 confirmado ainda não convertido:

- **The Great RAM Rescue**, de **Randall S.
  Glidden**, artigo de hardware na revista *SYNC*
  vol. 4 n. 2, março/abril de 1984, p. 64;
- o corpo da edição foi conferido: é ZX81/TS1000
  (RAM interna de 1K-2K em 16384, desativada pelo
  pacote de 16K e resgatada para a faixa
  8192-16383 com um NOR triplo 74LS27; RAM CS
  ativo em nível baixo, pino 18; chave RESET no
  pino 26 do Z80), não Spectrum nem ZX80.

Anti-duplicado: slug `the-great-ram-rescue`, título, variantes com e
sem hífen e fonte+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
553 (Woodburnmen, Gervaismen e Mountangelmen Apprentice
Rat) — livres. A pasta reservada
`cogitado-hubbardmen-apprentice-rat/` foi renomeada
para `the-great-ram-rescue/` só após confirmar que o destino não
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
  início da RAM interna (16384), faixa resgatada
  (8-16K, isto é, 8192-16383), chip NOR (74LS27),
  RAM CS ativo em nível baixo, pino do RAM CS
  (18), pino RESET do Z80 (26) e o que o código
  resgatado sobrevive (LOAD). Mova o cursor com **O/P/A/Z** (ou as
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

- O artigo virou quiz de 4 cartões sobre o resgate
  da RAM interna, com níveis, cota 6/10, vidas,
  pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm os
  fatos perguntados (16384, faixa 8192-16383,
  74LS27, RAM CS baixo no pino 18, RESET no
  pino 26 e a sobrevivência ao LOAD).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/the-great-ram-rescue.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-great-ram-rescue.wav` / `the-great-ram-rescue.cas` | `the-great-ram-rescue-basic.wav` / `the-great-ram-rescue-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-great-ram-rescue-mono.wav` / `the-great-ram-rescue-mono.cas` | `the-great-ram-rescue-mono-basic.wav` / `the-great-ram-rescue-mono-basic.cas` |
| SG6 em blocos | `the-great-ram-rescue-sg6.wav` / `the-great-ram-rescue-sg6.cas` | `the-great-ram-rescue-sg6-basic.wav` / `the-great-ram-rescue-sg6-basic.cas` |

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
| `the-great-ram-rescue` | `$318C` |
| `the-great-ram-rescue-basic` | `$336A` |
| `the-great-ram-rescue-mono` | `$31AF` |
| `the-great-ram-rescue-mono-basic` | `$338D` |
| `the-great-ram-rescue-sg6` | `$3330` |
| `the-great-ram-rescue-sg6-basic` | `$350E` |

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
