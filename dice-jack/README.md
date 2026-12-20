# Dice-Jack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 297 da frente ZX 81 - MC 1000. Blackjack com um
dado só na mesa do cassino: trave a face girando no tempo
certo, some até perto de 21 sem estourar, pare quando
quiser e veja a banca rolar em seguida, enquanto o fiscal
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Vipers and
the File"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Dice-Jack**, listagem ZX81 de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981),
  pp. **80–81**;
- a descrição pública confere a mecânica: versão de
  blackjack com um dado só, em que jogador e computador
  rolam alternadamente somando o lance, tentando chegar
  o mais perto possível de 21 sem passar; quem está
  satisfeito para ("stand") e o computador rola; estourar
  os dois ou empatar era "dead heat" e encerrava o
  programa original.

Anti-duplicado: slug `dice-jack`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres; é distinto do **Blackjack** de cartas já
convertido (outro título, outra fonte, outra mecânica).
Um primeiro substituto, **Chemin de Fer** (mesmo livro,
p. 49), foi abandonado porque uma pasta com o mesmo slug
de outro conversor surgiu na mesma sequência; nada dele
foi aproveitado. A pasta reservada
`the-vipers-and-the-file/` foi renomeada para `dice-jack/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mãos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **face do dado gira** no cartão **FACE** embaixo da
  mesa. **O/P** e **A/Z** alternam entre os cartões
  **ROLA** e **PARA** e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
  **ROLA** trava a face que está girando e soma ao seu
  total; passar de 21 estoura ("ESTOUROU") e custa uma
  vida; **21 exato** para sozinho e paga bônus.
  **PARA** (só depois de pelo menos um dado) entrega a
  vez: a banca rola um dado por vez e para com **18 ou
  mais**. Banca estourada ou total menor que o seu fecha
  a mão; total maior da banca custa uma vida; **empate
  repete a mão** sem perder vida e vale 10 pontos.
- **Nível fácil:** face lenta e cartão **FALTA** mostrando
  quanto falta para 21, 30 s por mão. **Normal:** face
  média, cartão com seu total, 25 s. **Difícil:** face
  rápida e total da banca oculto ("BANCA ?"), 20 s.
- Mão vencida vale **50 + 25 por nível + segundos
  restantes**, mais **50** no 21 exato. Estourar, perder
  para a banca ou deixar o tempo acabar custa uma vida.
- O **fiscal** cruza o topo de tempos em tempos (aviso
  "FISCAL VEM!"); se chegar ao outro lado antes da mão
  fechar, rouba **5 s** do relógio.
- **Cota:** 6 mãos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, mãos/cota e vidas, o total da
  banca, seu total, os dados lançados e o tempo restante.
  A banca fica no centro da mesa, entre a pilha de dados
  e as fichas, com uma ficha passeando no topo.

## Adaptações declaradas

- Do original vêm o dado único somando até 21, a decisão
  de rolar ou parar e a banca rolando em seguida. Aqui a
  face gira na tela e o lance é travado no tempo certo —
  adaptação declarada para dar habilidade ao lance, que
  no original era só sorte somada à decisão rolar/parar.
- A banca para com 18 ou mais, o empate repete a mão sem
  perder vida (no original o "dead heat" encerrava o
  programa) e o 21 exato paga bônus de 50.
- O fiscal que rouba tempo, o relógio por mão, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dice-jack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dice-jack.wav` / `dice-jack.cas` | `dice-jack-basic.wav` / `dice-jack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dice-jack-mono.wav` / `dice-jack-mono.cas` | `dice-jack-mono-basic.wav` / `dice-jack-mono-basic.cas` |
| SG6 em blocos | `dice-jack-sg6.wav` / `dice-jack-sg6.cas` | `dice-jack-sg6-basic.wav` / `dice-jack-sg6-basic.cas` |

Na CG6, fundo azul, banca e fiscal vermelhos, dados e
cartões amarelos, mesa verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e a face girando redesenha só
  o cartão dela.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dice-jack` | `$3932` |
| `dice-jack-basic` | `$3B10` |
| `dice-jack-mono` | `$38C1` |
| `dice-jack-mono-basic` | `$3A9F` |
| `dice-jack-sg6` | `$38C5` |
| `dice-jack-sg6-basic` | `$3AA3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a face girando e trava 6+6+6+3=21 para vencer as
  mãos (empate repete), estoura com 6+6+6+6=24 de
  propósito, para com 18, espera o fiscal cruzar e
  roubar tempo, fecha a cota de 6 mãos pelo teclado,
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
