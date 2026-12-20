# Hunting on a Grid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 291 da frente ZX 81 - MC 1000. Uma aranha se
esconde num ponto da teia 10×10; você chuta com o cursor e,
a cada erro, recebe a direção a seguir — norte, sul, leste,
oeste — e, depois do terceiro erro, a pista da soma das
coordenadas, até achá-la antes de acabarem os chutes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Hunter”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Hunting on a Grid**, de **Tim Hartnell**;
- publicado em ***Making the Most of Your ZX81*** (Reston,
  **1981**), **pp. 40–42**: um ponto se esconde numa grade
  10×10 e o jogador chuta as coordenadas, com dez chutes na
  primeira versão; a seção acrescenta a pista de qual
  coordenada está certa, a pista da soma das coordenadas e a
  variante **Hunt the Spider**, em que a aranha se esconde na
  teia, são cinco chutes e cada erro diz a direção a seguir
  para fechar o cerco.

Anti-duplicado: slug `hunting-on-a-grid`, título e fonte
livro+ano+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-lion-and-the-hunter/` foi renomeada para
`hunting-on-a-grid/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 aranhas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A teia 10×10 fica no centro, entre os postes, com uma
  mosca passeando no topo. **O/P** e **A/Z** movem o cursor
  que pisca e **M** (ou fogo) chuta na casa. No joystick 1,
  as direções e o fogo fazem o mesmo. A linha de dica mostra
  a coordenada do cursor e a direção a seguir
  (“8 2 SUL LESTE”).
- **Nível fácil:** 10 chutes e 60 s por rodada (os dez
  chutes da caça original). **Normal:** 5 chutes e 45 s (os
  cinco da aranha). **Difícil:** 4 chutes e 35 s.
- Erro deixa uma **marca X** na casa e mostra a **dica** de
  direção; depois do **terceiro erro**, a dica ganha a pista
  da **soma** das coordenadas da aranha (“S12”); chutar de
  novo na mesma casa não gasta chute. Acertar vale
  **100 + 25 por nível + 20 por chute restante + segundos
  restantes**.
- Ficar sem chutes ou sem tempo custa uma vida e a aranha
  aparece na casa onde estava.
- **Cota:** 6 aranhas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, aranhas/cota e vidas, os chutes do
  nível e o tempo com os chutes restantes (`TEMPO 57/9`).

## Adaptações declaradas

- Do original vêm a grade 10×10, o ponto escondido, os dez
  chutes da primeira caça, os cinco da variante da aranha, a
  dica de direção e a pista da soma das coordenadas (aqui
  após o terceiro erro, em vez de na sexta tentativa).
- Cursor na teia em vez de coordenadas digitadas (a
  coordenada do cursor vai na linha de dica), marcas X dos
  chutes, postes e mosca, relógio por rodada, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente; o nível
  difícil (4 chutes) cerca os clássicos de dez e cinco.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hunting-on-a-grid.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hunting-on-a-grid.wav` / `hunting-on-a-grid.cas` | `hunting-on-a-grid-basic.wav` / `hunting-on-a-grid-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hunting-on-a-grid-mono.wav` / `hunting-on-a-grid-mono.cas` | `hunting-on-a-grid-mono-basic.wav` / `hunting-on-a-grid-mono-basic.cas` |
| SG6 em blocos | `hunting-on-a-grid-sg6.wav` / `hunting-on-a-grid-sg6.cas` | `hunting-on-a-grid-sg6-basic.wav` / `hunting-on-a-grid-sg6-basic.cas` |

Na CG6, noite azul, fios e postes verdes, aranha, cursor e
mosca amarelos, marcas X e dicas vermelhas. Na RG6, teia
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
| `hunting-on-a-grid` | `$33D2` |
| `hunting-on-a-grid-basic` | `$35B0` |
| `hunting-on-a-grid-mono` | `$3361` |
| `hunting-on-a-grid-mono-basic` | `$353F` |
| `hunting-on-a-grid-sg6` | `$306A` |
| `hunting-on-a-grid-sg6-basic` | `$3248` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e casa da aranha, chuta errado conferindo marca X e
  chutes restantes, esgota os chutes e perde vida, fecha a
  cota de 6 aranhas pelo teclado (com vida extra na metade),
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
