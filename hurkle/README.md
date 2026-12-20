# Hurkle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 289 da frente ZX 81 - MC 1000. O Hurkle se esconde
num ponto da grade 10×10; você chuta com o cursor e, a cada
erro, recebe a direção a seguir — norte, sul, leste, oeste —
até achá-lo antes de acabarem os chutes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Swallow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Hurkle**, clássico de caça ao monstro em grade 10×10;
- publicado na ***SYNC***, volume **2**, número **5**,
  **setembro/outubro de 1982**, **p. 90**, seção **8K ROM
  Updates** (Ahl, Horton, McGath e McLaughlin), atualização
  do programa para a ROM 8K do ZX80/**TS1000** (o ZX81
  norte-americano): o Hurkle se esconde num ponto da grade e,
  a cada chute de coordenadas, o computador diz em que
  direção seguir para fechar o cerco;
- conferência de corpo: o Hurkle homônimo da *Sinclair
  Programs* de setembro/outubro de 1982, p. 28, é de
  **Spectrum** (o texto fala em som e cor e a listagem usa
  `INK`/`PAPER`/`BEEP`), e o da *Sinclair Programs* de
  novembro de 1983 é de **ZX80** — nenhum dos dois foi usado
  como fonte; a edição usada é a da SYNC, para TS1000.

Anti-duplicado: slug `hurkle`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. A pasta reservada `the-hen-and-the-swallow/` foi
renomeada para `hurkle/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 achados), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A grade 10×10 fica no centro, entre árvores, com um
  vaga-lume passeando no topo. **O/P** e **A/Z** movem o
  cursor que pisca e **M** (ou fogo) chuta na casa. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** 7 chutes e 30 s por rodada. **Normal:**
  5 chutes e 25 s (os cinco chutes clássicos). **Difícil:**
  4 chutes e 20 s.
- Erro deixa uma **pegada** na casa e mostra a **dica** de
  direção (“DICA SUL LESTE”); chutar de novo na mesma casa
  não gasta chute. Acertar vale **50 + 25 por nível + 20 por
  chute restante + segundos restantes**.
- Ficar sem chutes ou sem tempo custa uma vida e o Hurkle
  aparece na casa onde estava.
- **Cota:** 6 achados (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, achados/cota e vidas, os chutes do
  nível e o tempo com os chutes restantes (`TEMPO 26/6`).

## Adaptações declaradas

- Do original vêm a grade 10×10, o Hurkle escondido e a dica
  de direção a cada chute, com cinco chutes no nível normal.
- Cursor na grade em vez de coordenadas digitadas, pegadas
  dos chutes, árvores e vaga-lume, relógio por rodada,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente; os níveis fácil (7 chutes) e difícil (4) cercam o
  clássico de cinco.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hurkle.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hurkle.wav` / `hurkle.cas` | `hurkle-basic.wav` / `hurkle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hurkle-mono.wav` / `hurkle-mono.cas` | `hurkle-mono-basic.wav` / `hurkle-mono-basic.cas` |
| SG6 em blocos | `hurkle-sg6.wav` / `hurkle-sg6.cas` | `hurkle-sg6-basic.wav` / `hurkle-sg6-basic.cas` |

Na CG6, céu azul, capim e árvores verdes, cursor e
vaga-lume amarelos, pegadas e dicas vermelhas. Na RG6, grade
preta sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hurkle` | `$3061` |
| `hurkle-basic` | `$323F` |
| `hurkle-mono` | `$2FF0` |
| `hurkle-mono-basic` | `$31CE` |
| `hurkle-sg6` | `$2FF8` |
| `hurkle-sg6-basic` | `$31D6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e casa do Hurkle, chuta errado conferindo pegada e
  chutes restantes, esgota os chutes e perde vida, fecha a
  cota de 6 achados pelo teclado (com vida extra na metade),
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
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
