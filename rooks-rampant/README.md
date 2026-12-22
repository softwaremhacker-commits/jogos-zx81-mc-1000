# Rooks Rampant — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 307 da frente ZX 81 - MC 1000. Ponha torres no
tabuleiro de modo que toda casa fique sob ataque de linha
ou coluna de alguma torre — torre ataca a linha e a
coluna inteiras — usando no máximo o orçamento de torres
da rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and
the Fox”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Rooks Rampant**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **9**, página
  **28**;
- o sumário da edição confere o capítulo entre os programas
  do livro (entre Bishops Blatant, capítulo 8, convertido
  na sequência 306, e Shy Ladies, capítulo 10), que traz as
  listagens primeiro para o ZX81 e depois para o Spectrum.
  A mecânica é a clássica das torres dominantes: cobrir o
  tabuleiro inteiro com o menor número de torres, cada uma
  atacando a linha e a coluna inteiras — o mínimo é o lado
  do tabuleiro, uma torre por linha.

Anti-duplicado: slug `rooks-rampant`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `rooksrampant` e `rooks rampant` —
livres. A pasta reservada `the-jackdaw-and-the-fox/` foi
renomeada para `rooks-rampant/` só após confirmar que o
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
  de duas cores sobre a casa) e **M** (ou fogo) põe uma torre
  na casa do cursor, ou retira a torre que já estiver lá.
  Casa coberta ganha um ponto no centro e muda de cor; a
  torre aparece ameada, com fresta no corpo. No joystick
  1, as quatro direções e o fogo fazem o mesmo.
- O nível muda o tamanho do tabuleiro, o orçamento de
  torres e o limite de toques (pôr ou tirar torre conta um
  toque): **fácil 5×5, 6 torres, 30 toques**; **normal
  6×6, 7 torres, 36 toques**; **difícil 8×8, 9 torres, 48
  toques**. Da segunda rodada em diante o orçamento aperta
  uma torre (5/6/8 — o mínimo que domina cada tabuleiro,
  o lado do tabuleiro: uma torre por linha). Tentar pôr
  torre sem orçamento não
  gasta toque. Estourar o limite de toques custa uma vida e
  recomeça o tabuleiro.
- Casa recém-coberta vale **2 pontos** (pelo recorde de
  cobertura da rodada). Dominar o tabuleiro vale **300
  pontos**, mais **5 por toque** que sobrou do limite e
  **100 por torre** que sobrou do orçamento.
- **Cota:** 2 tabuleiros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tabuleiros/cota e vidas; as linhas
  de informação mostram casas cobertas/total, torres
  postas/orçamento (e o número do tabuleiro) e
  toques/limite.

## Adaptações declaradas

- Cursor O/P+A/Z (ou joystick 1) com M/fogo pondo e tirando
  a torre é o padrão de controle da frente; o original é
  programa de quebra-cabeça do livro, sem essa interface.
- Níveis com tabuleiros 5×5/6×6/8×8, orçamento de torres
  apertando da segunda rodada até o mínimo, limite de
  toques, cota de tabuleiros, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vem o problema das torres dominantes: cobrir
  todas as casas com poucas torres atacando linha e
  coluna.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/rooks-rampant.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rooks-rampant.wav` / `rooks-rampant.cas` | `rooks-rampant-basic.wav` / `rooks-rampant-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rooks-rampant-mono.wav` / `rooks-rampant-mono.cas` | `rooks-rampant-mono-basic.wav` / `rooks-rampant-mono-basic.cas` |
| SG6 em blocos | `rooks-rampant-sg6.wav` / `rooks-rampant-sg6.cas` | `rooks-rampant-sg6-basic.wav` / `rooks-rampant-sg6-basic.cas` |

Na CG6, fundo azul, casas claras amarelas e escuras verdes,
casa coberta vermelha ou azul com ponto amarelo, torre
amarela ameada com fresta e cursor de moldura vermelha com
filete amarelo. Na RG6, desenhos pretos sobre fundo branco,
com a cobertura invertendo a casa. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: ao pôr ou tirar uma torre, só as casas
  cuja cobertura mudou (e a do cursor) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rooks-rampant` | `$30D4` |
| `rooks-rampant-basic` | `$32B2` |
| `rooks-rampant-mono` | `$3116` |
| `rooks-rampant-mono-basic` | `$32F4` |
| `rooks-rampant-sg6` | `$3057` |
| `rooks-rampant-sg6-basic` | `$3235` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que põe
  as torres de uma solução mínima conhecida de cada
  tabuleiro (uma torre por linha, na diagonal: 5 no 5×5,
  6 no 6×6)
  — fecha a cota de 2 tabuleiros pelo teclado (a segunda
  rodada já com o orçamento apertado ao mínimo) e um
  tabuleiro pelo joystick 1, além de pôr e tirar torre,
  cursor inválido na borda, pausa, cota 3 e derrota
  estourando o limite de toques:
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
- Pasta completa com 40 itens.
