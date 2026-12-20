# Chuck-a-Luck — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 297 da frente ZX 81 - MC 1000. A gaiola de arame
guarda três dados: aposte num número de 1 a 6 e cada dado
igual ao seu número devolve a aposta — um acerto empata,
dois ou três lucram. Quebre a banca antes de o saldo zerar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Woodcutter and
Mercury”** (fábula de Esopo, também em La Fontaine). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi substituído
por uma listagem ZX81 confirmada ainda não convertida:

- **Chuck-a-Luck**, listagem **ZX81** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982; copyright UK 1981), páginas
  **77–78**;
- o corpo do livro confere a mecânica: gaiola (“bird cage”)
  com três dados, saldo inicial de 30, aposta descontada do
  saldo num número de 1 a 6, e cada dado igual ao número
  devolve o valor da aposta — é preciso dois ou três para
  lucrar; sem saldo, fim de jogo.

Anti-duplicado: slug `chuck-a-luck`, título, variantes
(`chuckaluck`, “bird cage”) e fonte livro+páginas foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`the-woodcutter-and-mercury/` foi renomeada para
`chuck-a-luck/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada banca começa com **saldo 30**. **O/P** escolhe o
  número nas cartas de 1 a 6, **A/Z** ajusta a aposta
  (1/2/5/10, e 15 no difícil) e **M** (ou fogo) gira a
  gaiola. A aposta sai do saldo ao girar.
- A **sombra** na janela da gaiola mostra um dado certo
  antes do lance: apostar nela garante pelo menos a
  devolução. Cada dado igual ao número devolve a aposta:
  **1 acerto empata, 2 lucram uma aposta, 3 lucram duas**
  (“TRINCA!”). Nenhum acerto perde a aposta. Lucro vale
  10 pontos por unidade.
- **Alvo da banca:** saldo **60/75/90** conforme o nível,
  em **40/35/30 rodadas**. Atingir o alvo quebra a banca:
  **200 pontos** mais 5 por unidade acima do alvo, e uma
  nova banca começa com saldo 30. Saldo zerado ou rodadas
  acabadas custa uma vida; com saldo ≤ 5 vem o aviso
  **“SALDO BAIXO”**.
- **Cota:** 2 bancas quebradas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota e vidas; as linhas de
  informação mostram banca e alvo e saldo com aposta (ou o
  aviso de saldo); os quadros mostram número, aposta,
  sombra e nível. Os medidores laterais mostram saldo
  (esquerda) e rodadas (direita), e a barra sob a gaiola
  mostra as rodadas restantes.

## Adaptações declaradas

- Do original vêm a gaiola com três dados, o saldo inicial
  de 30, a aposta num número de 1 a 6 descontada do saldo e
  a devolução da aposta por dado igual ao número.
- São acréscimos do padrão da frente: a sombra de um dado
  certo na janela da gaiola, alvo e rodadas por banca
  conforme o nível, aposta máxima por nível, bancas
  quebradas como cota, saldo zero ou tempo custando vida,
  aviso de saldo baixo, medidores, níveis, vidas, pontos e
  bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/chuck-a-luck.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chuck-a-luck.wav` / `chuck-a-luck.cas` | `chuck-a-luck-basic.wav` / `chuck-a-luck-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chuck-a-luck-mono.wav` / `chuck-a-luck-mono.cas` | `chuck-a-luck-mono-basic.wav` / `chuck-a-luck-mono-basic.cas` |
| SG6 em blocos | `chuck-a-luck-sg6.wav` / `chuck-a-luck-sg6.cas` | `chuck-a-luck-sg6-basic.wav` / `chuck-a-luck-sg6-basic.cas` |

Na CG6, fundo azul, feltro verde, gaiola e dados amarelos,
cartas azuis com a escolhida vermelha e fichas vermelhas.
Na RG6, gaiola, dados e cartas pretos sobre fundo branco.
Na SG6, a cena vai em blocos sobre fundo preto, com o
placar também em blocos (uma cor por bloco 2×3, limitação
do modo).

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
| `chuck-a-luck` | `$3DAB` |
| `chuck-a-luck-basic` | `$3F89` |
| `chuck-a-luck-mono` | `$3DC9` |
| `chuck-a-luck-mono-basic` | `$3FA7` |
| `chuck-a-luck-sg6` | `$37FA` |
| `chuck-a-luck-sg6-basic` | `$39D8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  sombra, aposta o máximo no número dela e quebra as bancas
  pelo teclado, além de pausa, cota 3, alvo e aposta máxima
  do difícil, lance pelo joystick 1 e derrota apostando
  fora da sombra até zerar as vidas:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
