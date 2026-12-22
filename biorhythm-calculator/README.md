# Biorhythm Calculator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 551 da frente ZX 81 - MC 1000. Os dias
vividos e um ciclo aparecem na tela: acerte o cartão
com o resto dos dias no ciclo antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Rivergrovemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Biorhythm Calculator** (no sumário, *Biorhythm
  Calculators*), de **Phil Lester**, type-in **ZX81**
  em *ZX Computing*, junho/julho de 1983, p. 36;
- o corpo da edição foi conferido (ZX81, não Spectrum
  nem ZX80): são programas para o ZX81 de 1K e de 16K
  para prever os altos e baixos dos ciclos físico (23
  dias), emocional (28) e intelectual (33) a partir dos
  dias vividos.

Anti-duplicado: slug `biorhythm-calculator`, título,
variantes com e sem hífen (`biorhythmcalculator`) e
fonte+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as paralelas da sequência 551 (Durhammen, Lakeoswegomen
e Westlinnmen Apprentice Rat) — livres. É distinto de
**Biorhythms** (*Sinclair Programs*, 1985), já
convertido: título, autor e fonte diferentes. A pasta
reservada `cogitado-rivergrovemen-apprentice-rat/` foi
renomeada para `biorhythm-calculator/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com os três
  ciclos, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra um ciclo (**FISICO 23**,
  **EMOCIONAL 28** ou **INTELECTUAL 33**), os **dias
  vividos** e a dica **q×período** (o maior múltiplo do
  período que não passa dos dias), com **4 cartões** de
  restos possíveis. O cartão certo é o **resto** dos
  dias divididos pelo período — o dia da fase no ciclo
  (resto 0 é o dia crítico). Os outros cartões trazem o
  resto acrescido de 1, 5 e 11, com volta ao início do
  ciclo. Mova o cursor com **O/P/A/Z** (ou as direções
  do joystick 1) e confirme com **M** (ou fogo). Acerto
  vale 100 pontos mais bônus de tempo e de sequência
  (e 50 a mais no ciclo intelectual); erro ou tempo
  esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O calculador de biorritmo virou quiz de 4 cartões
  sobre o resto dos dias no ciclo, com a dica
  q×período na tela, níveis, cota 6/10, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida
  solo curta. Do original vêm os três ciclos (23/28/33
  dias), os dias vividos e a previsão de altos e baixos
  pela posição no ciclo.
- Os dias são sorteados de modo que o resto seja
  sempre um dia válido do ciclo (0 até período−1).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/biorhythm-calculator.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `biorhythm-calculator.wav` / `biorhythm-calculator.cas` | `biorhythm-calculator-basic.wav` / `biorhythm-calculator-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `biorhythm-calculator-mono.wav` / `biorhythm-calculator-mono.cas` | `biorhythm-calculator-mono-basic.wav` / `biorhythm-calculator-mono-basic.cas` |
| SG6 em blocos | `biorhythm-calculator-sg6.wav` / `biorhythm-calculator-sg6.cas` | `biorhythm-calculator-sg6-basic.wav` / `biorhythm-calculator-sg6-basic.cas` |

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
| `biorhythm-calculator` | `$30E6` |
| `biorhythm-calculator-basic` | `$32C4` |
| `biorhythm-calculator-mono` | `$3109` |
| `biorhythm-calculator-mono-basic` | `$32E7` |
| `biorhythm-calculator-sg6` | `$328A` |
| `biorhythm-calculator-sg6-basic` | `$3468` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  conta dias/período/resto e os 4 cartões, joga pelo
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
