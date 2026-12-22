# Shy Ladies — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 307 da frente ZX 81 - MC 1000. Ponha todas as
damas no tabuleiro sem que nenhuma ataque outra — dama
ataca linha, coluna e diagonais, e as tímidas não brigam.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and
the Pigeons”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido. O primeiro
candidato, Rooks Rampant (capítulo 9 do mesmo livro), já
estava reivindicado por outro conversor da sequência, então
foi abandonado e entrou o capítulo seguinte:

- **Shy Ladies**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **10**, página
  **29**;
- o sumário da edição confere o capítulo entre Rooks
  Rampant (capítulo 9) e Monkey Puzzle (capítulo 11, já
  convertido na sequência 306); o livro traz as listagens
  primeiro para o ZX81 e depois para o Spectrum. A mecânica
  é a clássica das damas tímidas: dispor as damas de modo
  que nenhuma esteja sob ataque de outra.

Anti-duplicado: slug `shy-ladies`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `shyladies` e `shy ladies` — livres.
A pasta reservada `the-jackdaw-and-the-pigeons/` foi
renomeada para `shy-ladies/` só após confirmar que o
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
  de duas cores sobre a casa) e **M** (ou fogo) põe uma
  dama na casa do cursor, ou retira a dama que já estiver
  lá. Casa sob ataque de alguma dama ganha um ponto no
  centro e muda de cor; a dama aparece como coroa de três
  pontas, amarela quando tímida e verde quando em briga
  com outra. No joystick 1, as quatro direções e o fogo
  fazem o mesmo.
- O nível muda o tamanho do tabuleiro e o limite de toques
  (pôr ou tirar dama conta um toque): **fácil 5×5, 5 damas,
  30 toques**; **normal 6×6, 6 damas, 36 toques**;
  **difícil 8×8, 8 damas, 48 toques**. Da segunda rodada em
  diante uma **dama fixa** (coroa com filete na base), de
  uma solução conhecida do tabuleiro, já vem posta e não
  pode ser retirada — a solução tem de passar por ela.
  Tentar pôr dama além da meta ou tirar a fixa não gasta
  toque. Estourar o limite de toques custa uma vida e
  recomeça o tabuleiro.
- Dama tímida nova no recorde da rodada vale **25 pontos**.
  Fechar o tabuleiro sem brigas vale **300 pontos**, mais
  **5 por toque** que sobrou do limite e **100 de perfeição**
  se nenhuma dama foi retirada.
- **Cota:** 2 tabuleiros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tabuleiros/cota e vidas; as linhas
  de informação mostram damas tímidas/meta e quantas estão
  em briga (C), damas postas/meta (e o número do tabuleiro)
  e toques/limite.

## Adaptações declaradas

- Cursor O/P+A/Z (ou joystick 1) com M/fogo pondo e tirando
  a dama é o padrão de controle da frente; o original é
  programa de quebra-cabeça do livro, sem essa interface.
- Níveis com tabuleiros 5×5/6×6/8×8, dama fixa de uma
  solução conhecida da segunda rodada em diante, limite de
  toques, cota de tabuleiros, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vem o problema das damas tímidas: nenhuma
  dama atacando outra.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/shy-ladies.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shy-ladies.wav` / `shy-ladies.cas` | `shy-ladies-basic.wav` / `shy-ladies-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shy-ladies-mono.wav` / `shy-ladies-mono.cas` | `shy-ladies-mono-basic.wav` / `shy-ladies-mono-basic.cas` |
| SG6 em blocos | `shy-ladies-sg6.wav` / `shy-ladies-sg6.cas` | `shy-ladies-sg6-basic.wav` / `shy-ladies-sg6-basic.cas` |

Na CG6, fundo azul, casas livres amarelas e verdes, casa
sob ataque vermelha ou azul com ponto amarelo, coroa
amarela (verde em briga, filete vermelho na fixa) e cursor
de moldura vermelha com filete amarelo. Na RG6, desenhos
pretos sobre fundo branco, com o ataque invertendo a casa
e a briga invertendo a casa da dama. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: ao pôr ou tirar uma dama, só as casas
  cujo estado mudou (e a do cursor) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `shy-ladies` | `$3533` |
| `shy-ladies-basic` | `$3711` |
| `shy-ladies-mono` | `$3583` |
| `shy-ladies-mono-basic` | `$3761` |
| `shy-ladies-sg6` | `$34B4` |
| `shy-ladies-sg6-basic` | `$3692` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que põe
  as damas de uma solução conhecida de cada tabuleiro
  (5 damas no 5×5, 6 no 6×6) — fecha a cota de 2 tabuleiros
  pelo teclado (a segunda rodada já com a dama fixa posta,
  que o piloto respeita e tenta sem sucesso retirar) e um
  tabuleiro pelo joystick 1, além de pôr dama em briga e
  desfazer, pôr e tirar dama, cursor inválido na borda,
  pausa, cota 3 e derrota estourando o limite de toques:
  - CG6: **113/113**;
  - RG6: **114/114** (checagem extra preto sobre branco);
  - SG6: **113/113**.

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
