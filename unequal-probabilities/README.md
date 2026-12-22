# Unequal Probabilities — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 411 da frente ZX 81 - MC 1000. Nem tudo é meio a
meio: com os pesos dados de um saco de bolas, de uma roleta
ou de um dado viciado, escolha entre quatro cartões a chance
certa em por cento (em cem).

## Origem e troca declarada

O cogitado reservado da sequência era **“The Slaters
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
um programa ZX81 confirmado ainda não convertido:

- **Unequal Probabilities**, de **M. James e S. M. Gee**, em
  **The Art of Programming the 1K ZX81** (Bernard Babani,
  **1982**), página **17**, capítulo *Randomness*;
- sumário e corpo da edição conferem: gerar resultados com
  chances desiguais, em vez de meio a meio.

Anti-duplicado: slug `unequal-probabilities`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres (a p. 29 do mesmo
livro, **Arrows Game**, é outra seção já convertida). As
irmãs da sequência 411 reivindicaram `converting-programs`,
`electronic-games` e `specifications`, sem colisão com este;
as da 410, `arrows-game`, `lunar-landing`,
`fitting-the-new-rom` e `character-set`. A pasta reservada
`cogitado-slaters-apprentice-rat/` foi renomeada para
`unequal-probabilities/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra os pesos (ex.: `3 VERM 1 AZUL`,
  `TOTAL 4 BOLAS`, `CHANCE VERM?`) e **quatro cartões** com
  números: um é a chance certa em cem e três são distratores.
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- São **7 rodadas** em ciclo: 3/4=75, 2/8=25, dado viciado
  3/5=60, roleta 2/5=40, 4/5=80, 1/5=20 e 2/4=50 (o caso
  igual, de controle). A conta é favorável/total × 100.
- **Nível fácil:** 20 s por rodada e distratores longe (±20).
  **Normal:** 15 s (±10). **Difícil:** 10 s e distratores
  perto (±5).
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (duas rodadas dão 50 a mais); errar ou deixar o
  tempo acabar custa uma vida e mostra a chance certa
  (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número da
  rodada, o tempo e a sequência (`PAR2 T19 SER1`).

## Adaptações declaradas

- Em vez de só gerar resultados com pesos desiguais, o jogador
  calcula a chance em por cento e escolhe o cartão certo; as
  sete rodadas, os pesos e os valores são próprios, em pt-BR
  sem acentos. Do programa original vêm o tema das chances
  desiguais e o capítulo de aleatoriedade.
- Cartões de valor, relógio por rodada, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/unequal-probabilities.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `unequal-probabilities.wav` / `.cas` | `unequal-probabilities-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `unequal-probabilities-mono.wav` / `.cas` | `unequal-probabilities-mono-basic.wav` / `.cas` |
| SG6 em blocos | `unequal-probabilities-sg6.wav` / `.cas` | `unequal-probabilities-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, pesos e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `unequal-probabilities` | `$328E` |
| `unequal-probabilities-basic` | `$346C` |
| `unequal-probabilities-mono` | `$32B1` |
| `unequal-probabilities-mono-basic` | `$348F` |
| `unequal-probabilities-sg6` | `$3432` |
| `unequal-probabilities-sg6-basic` | `$3610` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência favorável × 100 =
  chance × total de cada rodada, acerta até a cota de 6 pelo
  teclado, pausa/recomeça/título, cota 10, nível normal e
  derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
