# Space Age Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 390 da frente ZX 81 - MC 1000. Copie o
**modelo espacial** na sua tela: cada bloco é dividido
em **quatro quadrantes** sombreados, como nos caracteres
de bloco do ZX81 — gire os blocos até o desenho ficar
igual ao modelo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Turner and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Space Age Graphics**, de **Robert G. Boyer**, type-in
  **ZX81/TS1000** na coluna *Just For Fun* da revista
  **SYNC**, volume **3**, número **1**, janeiro/fevereiro
  de **1983**, páginas **16–19**;
- o corpo da edição confere o sistema: desenhar figuras
  com os caracteres de bloco do ZX81, cada bloco dividido
  em quatro quadrantes sombreados (preto/cinza/branco),
  com letras A–J e M–V para os caracteres e a figura
  guardada numa string; o autor diz que o leitor pode
  começar do zero no próprio ZX81 ou TS1000.

Anti-duplicado: slug `space-age-graphics`, título e fonte
revista+edição+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `spaceagegraphics` e `space age graphics` —
livres (os vizinhos de coluna *Bombsmash* e *Space Pirate
Attack*, da mesma SYNC v3n1 pp. 16–19, já foram
convertidos; este título não). Um primeiro substituto
cogitado, *Building a Library*, foi reivindicado por uma
irmã da sequência e abandonado, conforme a regra da
frente. A pasta reservada `cogitado-turner-rat/` foi
renomeada para `space-age-graphics/` só após confirmar
que o destino não existia; as irmãs da sequência 390
reivindicaram `outer-space`, `sine-curves` e
`pesky-piksy`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 desenhos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **modelo** (foguete, estrela, planeta, disco, cometa
  ou satélite) fica em cima e a **sua tela** embaixo, as
  duas com **8×3 blocos** de quatro quadrantes. **O/P**
  move o cursor para os lados, **A/Z** sobe/desce (ou o
  joystick 1); **M** ou o **fogo gira** o bloco pelos 12
  padrões de quadrantes e **N** volta um padrão (só no
  teclado). Cada giro gasta **tinta**.
- Bloco que fica igual ao do modelo vale **10 pontos**
  (sair do certo desconta 5). Desenho completo vale
  **100 pontos** mais o tempo e a tinta restantes.
  Estourar a **tinta** ou o **tempo** custa **uma vida**
  e limpa a sua tela para tentar de novo.
- **Nível (A):** tempo/tinta por desenho de 120 s/100,
  100 s/85 e 80 s/70 (fácil/normal/difícil); o nível
  também desloca qual desenho abre a partida.
- **Cota:** 3 desenhos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas; a linha
  de informação mostra o desenho, o tempo (T) e a tinta
  (I) restantes.

## Adaptações declaradas

- No original não havia jogo: era um sistema para o
  leitor desenhar as próprias figuras em blocos e
  guardá-las numa string. Copiar o modelo 8×3, o cursor,
  girar o bloco pelos 12 padrões, a tinta e o tempo por
  desenho, os seis desenhos espaciais, os níveis, as
  vidas, a cota de 3/5 desenhos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm os blocos de quatro quadrantes
  sombreados e o tema espacial do título.
- Na SG6 a tela vai em blocos, com modelo, sua tela e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/space-age-graphics.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-age-graphics.wav` / `space-age-graphics.cas` | `space-age-graphics-basic.wav` / `space-age-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-age-graphics-mono.wav` / `space-age-graphics-mono.cas` | `space-age-graphics-mono-basic.wav` / `space-age-graphics-mono-basic.cas` |
| SG6 em blocos | `space-age-graphics-sg6.wav` / `space-age-graphics-sg6.cas` | `space-age-graphics-sg6-basic.wav` / `space-age-graphics-sg6-basic.cas` |

Na CG6, fundo verde com células amarelas, modelo azul e
sua tela vermelha. Na RG6, tudo preto sobre fundo branco.
Na SG6, a tela em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a célula do cursor, a célula
  girada, a informação e o placar são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `space-age-graphics` | `$3060` |
| `space-age-graphics-basic` | `$323E` |
| `space-age-graphics-mono` | `$3085` |
| `space-age-graphics-mono-basic` | `$3263` |
| `space-age-graphics-sg6` | `$3126` |
| `space-age-graphics-sg6-basic` | `$3304` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê modelo, sua tela, cursor, tinta e tempo da memória e
  copia o desenho bloco a bloco — movimentos nos quatro
  sentidos, girar e voltar padrão, Q inerte no teclado,
  cota de 3 desenhos pelo teclado com vida extra na
  metade, pausa, cota 5, desenho pelo joystick 1 e
  derrota por falta de tinta:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
