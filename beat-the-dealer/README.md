# Beat the Dealer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 292 da frente ZX 81 - MC 1000. A banca de chapéu
rola os dados na mesa do cassino e você escolhe o par que a
vence por pouco, enquanto o fiscal cruza o topo para roubar
seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Lion and the
Frog"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Beat the Dealer**, listagem ZX81 de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, **1982**; copyright UK 1981), p. **5**;
- a descrição pública confere a mecânica: a banca (o ZX81)
  rola dois dados e registra o total; o jogador rola os seus
  e, com total maior, vence a aposta; com total igual ou
  menor, a banca fica com o dinheiro.

Anti-duplicado: slug `beat-the-dealer`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Um primeiro substituto, **Toying with the Muse** (Making the
Most of Your ZX81, 1981, p. 36), foi abandonado porque uma
pasta com o mesmo slug de outro conversor surgiu na mesma
sequência; nada dele foi aproveitado. A pasta reservada
`the-lion-and-the-frog/` foi renomeada para
`beat-the-dealer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mesas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada mesa, a banca mostra os dois dados e o total (4 a 9) e
  quatro **cartões de pares de dados** aparecem embaixo: só um
  **vence por pouco**, o menor total acima do da banca. Os
  outros empatam, ficam abaixo ou vencem por muito — e nesta
  mesa vencer por muito não paga. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo. A banca fica
  no centro, entre a pilha de dados e as fichas, com uma ficha
  passeando no topo.
- **Nível fácil:** a soma vem escrita nos cartões, 30 s por
  mesa. **Normal:** sem soma nos cartões, 25 s. **Difícil:**
  total da banca oculto ("BANCA ?"), só os dados à vista,
  20 s.
- Mesa vencida vale **50 + 25 por nível + segundos
  restantes**. Errar ou deixar o tempo acabar custa uma vida
  e mostra o par certo ("ERA …").
- O **fiscal** cruza o topo de tempos em tempos (aviso
  "FISCAL VEM!"); se chegar ao outro lado antes da mesa
  fechar, rouba **5 s** do relógio.
- **Cota:** 6 mesas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o "baixo"
  do joystick 1.
- O placar mostra pontos, mesas/cota e vidas, o total e os
  dados da banca e o tempo restante.

## Adaptações declaradas

- Do original vêm o duelo de dois dados contra a banca e a
  regra de que empate ou total menor perde. Aqui o lance do
  jogador virou escolha entre quatro pares, e só paga a
  vitória por pouco (menor total acima da banca) — adaptação
  declarada para dar decisão ao lance, que no original era
  só sorte. A aposta em dinheiro virou pontos, vidas e cota.
- O fiscal que rouba tempo, o relógio por mesa, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/beat-the-dealer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `beat-the-dealer.wav` / `beat-the-dealer.cas` | `beat-the-dealer-basic.wav` / `beat-the-dealer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `beat-the-dealer-mono.wav` / `beat-the-dealer-mono.cas` | `beat-the-dealer-mono-basic.wav` / `beat-the-dealer-mono-basic.cas` |
| SG6 em blocos | `beat-the-dealer-sg6.wav` / `beat-the-dealer-sg6.cas` | `beat-the-dealer-sg6-basic.wav` / `beat-the-dealer-sg6-basic.cas` |

Na CG6, fundo azul, banca e fiscal vermelhos, dados e
cartões amarelos, mesa verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `beat-the-dealer` | `$358D` |
| `beat-the-dealer-basic` | `$376B` |
| `beat-the-dealer-mono` | `$351C` |
| `beat-the-dealer-mono-basic` | `$36FA` |
| `beat-the-dealer-sg6` | `$3520` |
| `beat-the-dealer-sg6-basic` | `$36FE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, vence as mesas pelo par certo, espera
  o fiscal cruzar e roubar tempo, acerta e erra de propósito,
  fecha a cota de 6 mesas pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil e derrota
  pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
