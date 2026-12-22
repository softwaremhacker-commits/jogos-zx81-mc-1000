# Rounding Off — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 330 da frente ZX 81 - MC 1000. Cace as triplas de
Pitágoras num quadro de catetos: a célula certa é aquela em
que A²+B² é quadrado perfeito — a hipotenusa inteira que o
erro de arredondamento do SQR escondia no programa original.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Rounding Off with Conditional Tests**, de **James
  Stauffer**;
- revista ***SYNC***, volume 2, número 5, edição de
  **setembro/outubro de 1982**, página **69**;
- o corpo da edição confere a mecânica: um programa em ZX81
  BASIC procura triplas de Pitágoras (A²+B²=C² com lados
  inteiros, A e B até 20), mas o teste de igualdade
  `C<>INT C` perdia quase todas — para 3-4-5, `C-INT C`
  valia 1,86×10⁻⁹ pelo erro de arredondamento do SQR; a
  correção é testar com tolerância
  (`C-INT C>0.000001`). As triplas achadas são 3-4-5, 5-12-13,
  6-8-10, 8-15-17, 9-12-15, 12-16-20 e 15-20-25.

Anti-duplicado: slug `rounding-off`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Paintpad, Clearance e Cube Rotate (o corpo da
edição de setembro/outubro de 1982 da *Sinclair Programs*
prova que são de Spectrum, apesar do sumário),
Alphabetical Sorting (já convertido, mesma edição, p. 46) e
House of Horrors (só ZX80 no índice da SYNC). A pasta
reservada `cogitado-cock-cat/` foi renomeada para
`rounding-off/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro tem 20 colunas × 10 fileiras: a coluna é o cateto
  **B**, a fileira é o cateto **A**. **O/P/A/Z** (ou as
  direções do joystick 1) move o cursor, e o triângulo de
  catetos A e B é desenhado no quadro, com a hipotenusa em
  degraus. As linhas de informação mostram os catetos e a
  soma (`A4 B3 SOMA 25`) e o andamento (`TRI 2/3 T117 E1`:
  triplas achadas/meta, tempo restante e erros).
- **M** (ou fogo) testa a célula: se A²+B² for quadrado
  perfeito, é tripla inteira (**+100 pontos**, mensagem
  `4-3-5 TRIPLA!` e célula marcada); se não for, é erro
  (**−20 pontos**, célula riscada). Testar célula já testada
  só avisa. **3 erros** na rodada, ou o **tempo esgotado**,
  custa uma vida.
- **Meta da rodada:** achar **3 triplas** (fácil/normal) ou
  **4** (difícil) antes do tempo de **120/90/60** segundos
  conforme o nível; fechar a rodada vale 200 mais 2 por
  segundo restante. As janelas de catetos giram por rodada
  (A a partir de 1/5/9/3, B a partir de 1/5/9/13) e o nível
  desloca a janela (+0/+2/+4), sempre com triplas de sobra.
- **Cota:** 2 rodadas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- O programa original era uma listagem de busca das triplas
  com a lição do erro de arredondamento; aqui a busca virou
  caça no quadro de catetos, com o triângulo desenhado, meta
  de triplas por rodada, erros, tempo, janelas girando,
  níveis, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm as triplas
  de Pitágoras, o teste de quadrado perfeito e a história do
  SQR que escondia a tripla.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/rounding-off.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rounding-off.wav` / `rounding-off.cas` | `rounding-off-basic.wav` / `rounding-off-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rounding-off-mono.wav` / `rounding-off-mono.cas` | `rounding-off-mono-basic.wav` / `rounding-off-mono-basic.cas` |
| SG6 em blocos | `rounding-off-sg6.wav` / `rounding-off-sg6.cas` | `rounding-off-sg6-basic.wav` / `rounding-off-sg6-basic.cas` |

Na CG6, quadro azul com pontos verdes, cursor e triplas
amarelos, hipotenusa e erros vermelhos, catetos verdes e
textos amarelos/vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do quadro
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rounding-off` | `$2F6F` |
| `rounding-off-basic` | `$314D` |
| `rounding-off-mono` | `$2F3F` |
| `rounding-off-mono-basic` | `$311D` |
| `rounding-off-sg6` | `$3018` |
| `rounding-off-sg6-basic` | `$31F6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  janela de catetos, calcula as triplas do quadro, move o
  cursor até elas e testa — fecha a cota de 2 rodadas pelo
  teclado e uma rodada pelo joystick 1, além de erro,
  célula já testada, tripla 3-4-5, pausa, cota 3 e derrota
  por 3 erros repetidos:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
