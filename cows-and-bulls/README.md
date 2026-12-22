# Cows and Bulls — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 369 da frente ZX 81 - MC 1000. Quebre o código
secreto de 4 dígitos no pasto: touro é dígito certo no lugar
certo, vaca é dígito certo no lugar errado. Deduza pelas
pistas antes de acabarem as tentativas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Grasshopper
and the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Cows and Bulls**, programa **ZX81 1K** de **Robin
  Norman**;
- livro ***ZX81 BASIC Book*** (Newnes Microcomputer Books,
  **1982**), Appendix 3 — Programs for the ZX81, programa
  **10**, página **133**;
- o corpo do livro confere que os programas do apêndice são
  para o ZX81 (versões 1K e 16K); a mecânica clássica do
  título é a dedução do código por touros e vacas.

Anti-duplicado: título, slug `cows-and-bulls` e variantes
(`bulls-and-cows`, com/sem hífen, tudo junto) e a fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres. A pasta reservada
`cogitado-grasshopper-rat/` foi renomeada para
`cows-and-bulls/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da regra clássica, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 códigos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a posição do palpite, **A/Z** muda o
  dígito da posição e **M** (ou fogo) envia o palpite. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O código secreto tem **4 dígitos distintos**. Cada palpite
  responde **touros** (dígito certo no lugar certo) e
  **vacas** (dígito certo no lugar errado), mostrados na
  linha de informação junto do palpite atual. Palpite com
  dígito repetido é recusado (“SEM REPETIR!”) sem gastar
  tentativa.
- **Nível (A):** fácil usa dígitos 0–6 e **12 tentativas**;
  normal, dígitos 0–9 e **10 tentativas**; difícil, dígitos
  0–9 e **8 tentativas**. Os pinos verdes na cena contam as
  tentativas restantes.
- Quebrar o código vale **300 pontos mais 20 por tentativa
  restante**; cada palpite vale 5 por touro e 2 por vaca.
  Esgotar as tentativas revela o código (“ERA …”) e custa
  uma vida.
- **Cota:** 3 códigos (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, códigos/cota e vidas; as linhas
  de informação mostram o palpite (`PALPITE 0123`) e o
  retorno (`TOURO 0 VACA 3`).

## Adaptações declaradas

- Do programa do livro vêm o título e a regra touro/vaca
  sobre código de dígitos; são acréscimos do padrão da
  frente para partida solo curta: código fixo de 4 dígitos
  distintos, recusa de palpite repetido, níveis com faixa de
  dígitos e tentativas, cota de 3/5 códigos, vidas, pontos,
  bônus, cena do pasto com vaca, touro, cerca, cartões e
  pinos de tentativas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cows-and-bulls.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cows-and-bulls.wav` / `cows-and-bulls.cas` | `cows-and-bulls-basic.wav` / `cows-and-bulls-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cows-and-bulls-mono.wav` / `cows-and-bulls-mono.cas` | `cows-and-bulls-mono-basic.wav` / `cows-and-bulls-mono-basic.cas` |
| SG6 em blocos | `cows-and-bulls-sg6.wav` / `cows-and-bulls-sg6.cas` | `cows-and-bulls-sg6-basic.wav` / `cows-and-bulls-sg6-basic.cas` |

Na CG6, céu azul, vaca, nuvens, cartões e textos amarelos,
touro e cerca vermelhos, pasto e pinos verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cows-and-bulls` | `$330A` |
| `cows-and-bulls-basic` | `$34E8` |
| `cows-and-bulls-mono` | `$32AA` |
| `cows-and-bulls-mono-basic` | `$3488` |
| `cows-and-bulls-sg6` | `$329C` |
| `cows-and-bulls-sg6-basic` | `$347A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  deduz o código só pelo retorno touro/vaca, eliminando os
  candidatos compatíveis (não lê o segredo) — fecha a cota
  de 3 códigos pelo teclado e um código pelo joystick 1,
  além de palpite repetido recusado, pausa, cota 5 e derrota
  por tentativas esgotadas:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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
