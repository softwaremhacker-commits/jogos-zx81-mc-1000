# Multiples — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 377 da frente ZX 81 - MC 1000. O quadro de
números de 0 a 99 está na tela e o alvo é um número N:
leve o cursor de número em número e marque todos os
múltiplos de N — o marcado fica invertido, como no
original. Marcar quem não é múltiplo, ou deixar o tempo
esgotar, custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Soldier and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Multiples**, programa **ZX81 1K** número **6** do
  Apêndice 3 (*Programs for the ZX81*) de ***ZX81 BASIC
  Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  página **127**;
- o corpo do livro confere a mecânica: o programa imprime
  um quadro de números de **0 a 99** com os **múltiplos do
  número dado em vídeo inverso**, e o **0** sai sempre
  invertido, por ser múltiplo de qualquer número.

Anti-duplicado: slug `multiples`, título e fonte
livro+programa+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `multiple` e `multiplo` — livres. *Factors* e
*Monster Division*, já convertidos, são outros jogos. A
pasta reservada `cogitado-soldier-rat/` foi renomeada para
`multiples/` só após confirmar que o destino não existia e
que as pastas irmãs da sequência 377 não haviam
reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 quadros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **quadro 0–99** ocupa a tela: a linha é a dezena e a
  coluna é a unidade. **O/P/A/Z** (ou o joystick 1) move o
  cursor e **M** (ou fogo) **marca** o número. Múltiplo de
  N marcado fica **invertido** e vale **20 pontos**; o **0**
  já vem marcado, como no original, e marcá-lo de novo não
  pune. As linhas de informação mostram `MULTIPLOS DE N` e
  o número sob o cursor, quantos faltam e o tempo
  (`24 FALTA 9 T 86`).
- Marcar um número que **não é múltiplo** de N, ou deixar
  o **tempo esgotar**, custa **uma vida** e sorteia um N
  novo. Completar o quadro vale **100 pontos** mais o
  tempo restante dividido por 10.
- **Nível (A):** N sorteado entre 6–9 / 7–12 / 11–19 e
  tempo por quadro de 90/75/45 segundos
  (fácil/normal/difícil).
- **Cota:** 3 quadros (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas.

## Adaptações declaradas

- O original só imprimia o quadro com os múltiplos já
  invertidos, sem cursor nem pontuação. O cursor que marca
  os múltiplos, o erro que custa vida, o tempo por quadro,
  os níveis, as vidas, a cota de 3/5 quadros, os pontos e
  os bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm o quadro de 0 a 99, os
  múltiplos em vídeo inverso e o 0 sempre invertido.
- Na SG6 o quadro vai em blocos (ponto = número, bloco
  cheio = marcado, vermelho = cursor) e o número sob o
  cursor aparece na linha de informação, pois dígitos de
  dois algarismos não cabem legíveis em blocos 3×3.
- Controles do MC-1000 (O/P/A/Z + M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/multiples.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `multiples.wav` / `multiples.cas` | `multiples-basic.wav` / `multiples-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `multiples-mono.wav` / `multiples-mono.cas` | `multiples-mono-basic.wav` / `multiples-mono-basic.cas` |
| SG6 em blocos | `multiples-sg6.wav` / `multiples-sg6.cas` | `multiples-sg6-basic.wav` / `multiples-sg6-basic.cas` |

Na CG6, quadro azul com números amarelos, múltiplos
marcados invertidos em amarelo com dígitos azuis e cursor
emoldurado de vermelho. Na RG6, números pretos sobre fundo
branco, marcados invertidos em preto com dígitos brancos.
Na SG6, o quadro em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do quadro
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `multiples` | `$2DB7` |
| `multiples-basic` | `$2F95` |
| `multiples-mono` | `$2DD8` |
| `multiples-mono-basic` | `$2FB6` |
| `multiples-sg6` | `$2DDB` |
| `multiples-sg6-basic` | `$2FB9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  N e o cursor da memória, navega pelo quadro e marca os
  múltiplos com M/fogo — erro proposital, cota de 3 quadros
  pelo teclado com vida extra na metade, pausa, cota 5,
  marca pelo joystick 1 e derrota por erros:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
