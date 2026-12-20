# Queens Dominant — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 305 da frente ZX 81 - MC 1000. Ponha damas no
tabuleiro de modo que toda casa fique sob ataque de alguma
dama — mesma linha, mesma coluna ou mesma diagonal — usando
no máximo o orçamento de damas da rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Ass”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Queens Dominant**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **7**, página
  **24**;
- o sumário da edição confere o capítulo entre os programas
  do livro, que traz as listagens primeiro para o ZX81 e
  depois para o Spectrum; a mecânica é a clássica das damas
  dominantes: cobrir o tabuleiro inteiro com o menor número
  de damas, cada uma atacando linha, coluna e diagonais.

Anti-duplicado: slug `queens-dominant`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `queensdominant` e `queens dominant` —
livres (há `knights-tour`, `monkey-kong` e afins, outros
jogos). A pasta reservada `the-horse-and-the-ass/` foi
renomeada para `queens-dominant/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 tabuleiros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pelo tabuleiro (moldura
  de duas cores sobre a casa) e **M** (ou fogo) põe uma dama
  na casa do cursor, ou retira a dama que já estiver lá.
  Casa coberta ganha um ponto no centro e muda de cor; a
  dama aparece como coroa. No joystick 1, as quatro direções
  e o fogo fazem o mesmo.
- O nível muda o tamanho do tabuleiro, o orçamento de damas
  e o limite de toques (pôr ou tirar dama conta um toque):
  **fácil 5×5, 4 damas, 24 toques**; **normal 6×6, 5 damas,
  30 toques**; **difícil 8×8, 6 damas, 40 toques**. Da
  segunda rodada em diante o orçamento aperta uma dama
  (3/4/5 — o mínimo que domina cada tabuleiro). Tentar pôr
  dama sem orçamento não gasta toque. Estourar o limite de
  toques custa uma vida e recomeça o tabuleiro.
- Casa recém-coberta vale **2 pontos** (pelo recorde de
  cobertura da rodada). Dominar o tabuleiro vale **300
  pontos**, mais **5 por toque** que sobrou do limite e
  **100 por dama** que sobrou do orçamento.
- **Cota:** 2 tabuleiros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tabuleiros/cota e vidas; as linhas
  de informação mostram casas cobertas/total, damas postas/
  orçamento (e o número do tabuleiro) e toques/limite.

## Adaptações declaradas

- Cursor O/P+A/Z (ou joystick 1) com M/fogo pondo e tirando
  a dama é o padrão de controle da frente; o original é
  programa de quebra-cabeça do livro, sem essa interface.
- Níveis com tabuleiros 5×5/6×6/8×8, orçamento de damas
  apertando da segunda rodada, limite de toques, cota de
  tabuleiros, vidas, pontos e bônus são acréscimos do padrão
  da frente para partida solo curta. Do original vem o
  problema das damas dominantes: cobrir todas as casas com
  poucas damas atacando linha, coluna e diagonais.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/queens-dominant.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `queens-dominant.wav` / `queens-dominant.cas` | `queens-dominant-basic.wav` / `queens-dominant-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `queens-dominant-mono.wav` / `queens-dominant-mono.cas` | `queens-dominant-mono-basic.wav` / `queens-dominant-mono-basic.cas` |
| SG6 em blocos | `queens-dominant-sg6.wav` / `queens-dominant-sg6.cas` | `queens-dominant-sg6-basic.wav` / `queens-dominant-sg6-basic.cas` |

Na CG6, fundo azul, casas claras amarelas e escuras verdes,
casa coberta vermelha ou azul com ponto amarelo, coroa
amarela e cursor de moldura vermelha com filete amarelo. Na
RG6, desenhos pretos sobre fundo branco, com a cobertura
invertendo a casa. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: ao pôr ou tirar uma dama, só as casas
  cuja cobertura mudou (e a do cursor) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `queens-dominant` | `$307E` |
| `queens-dominant-basic` | `$325C` |
| `queens-dominant-mono` | `$30BA` |
| `queens-dominant-mono-basic` | `$3298` |
| `queens-dominant-sg6` | `$30ED` |
| `queens-dominant-sg6-basic` | `$32CB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que põe
  as damas de uma solução mínima conhecida de cada
  tabuleiro (3 damas no 5×5, 4 no 6×6) — fecha a cota de 2
  tabuleiros pelo teclado (a segunda rodada já com o
  orçamento apertado) e um tabuleiro pelo joystick 1, além
  de pôr e tirar dama, cursor inválido na borda, pausa, cota
  3 e derrota estourando o limite de toques:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
