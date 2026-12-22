# Swappo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 318 da frente ZX 81 - MC 1000. Nove cartões com os
dígitos de 1 a 9 embaralhados: marque um cartão, marque outro
e os dois trocam de lugar. Ordene a fila de 1 a 9 antes que o
tempo — ou o limite de trocas — acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Seagull and the
Kite”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Swappo**, type-in para **ZX81**;
- publicado na ***ZX Computing***, **vol. 1, nº 1, verão de
  1982**, **p. 61** (o sumário atribui o programa a Tim
  Hartnell);
- o corpo da edição foi conferido: o programa pede para pôr
  os dígitos em ordem (“get your digits into order”) e foi
  adaptado de um original de TRS-80; uma carta de leitor na
  *ZX Computing* de abril/maio de 1983 confirma o jogo e o
  placar pelo número de movimentos, com menor marca de 6.

Anti-duplicado: slug `swappo`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
e slug com e sem hífen — livres (`cat-swap` é outro jogo, de
outra fonte). Armadilha evitada na mesma edição: **Tourist
Trap**, do sumário, é no corpo um programa de **ZX80 4K**, não
de ZX81. A pasta reservada `cogitado-seagull-kite/` foi
renomeada para `swappo/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 filas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A fila de 9 cartões aparece embaralhada, com gaivotas, uma
  pipa e o mar ao fundo. **O/P** e **A/Z** movem o cursor
  (cartão vermelho; no joystick 1, as direções fazem o mesmo).
  **M** (ou fogo) marca um cartão (verde) e **M** de novo em
  outro cartão troca os dois de lugar; marcar o mesmo cartão
  desmarca. Dígito já no lugar certo ganha uma barrinha.
- Ordenar **1 2 3 4 5 6 7 8 9** fecha a fila e vale **100
  pontos + 2 por segundo restante + 10 por troca poupada** do
  limite — como no original, poucas trocas valem mais.
- **Nível fácil:** 60 s, até 14 trocas, de 2 a 4 dígitos já no
  lugar e um ponto vermelho de dica sob o primeiro dígito fora
  do lugar. **Normal:** 45 s e 11 trocas, sem dica.
  **Difícil:** 30 s, 9 trocas e no máximo 1 dígito já no
  lugar, sem dica.
- Tempo esgotado ou trocas esgotadas custam uma vida e começa
  outra fila, mantendo as já ordenadas para a cota.
- **Cota:** 3 filas (padrão) ou 5. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, filas/cota e vidas, a instrução do
  nível e tempo, trocas e dígitos certos (`T57 TR0/14 C2`).

## Adaptações declaradas

- Do original vêm pôr os dígitos em ordem trocando-os de lugar
  e o placar ligado ao número de movimentos. Aqui a fila é de
  9 cartões (1 a 9), a troca é feita marcando dois cartões com
  cursor e M/fogo, em vez de digitar posições, e o embaralho é
  sorteado a cada fila com a quantidade de dígitos já certos
  controlada pelo nível.
- A dica do fácil, o relógio, o limite de trocas, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/swappo.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `swappo.wav` / `swappo.cas` | `swappo-basic.wav` / `swappo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `swappo-mono.wav` / `swappo-mono.cas` | `swappo-mono-basic.wav` / `swappo-mono-basic.cas` |
| SG6 em blocos | `swappo-sg6.wav` / `swappo-sg6.cas` | `swappo-sg6-basic.wav` / `swappo-sg6-basic.cas` |

Na CG6, céu azul, cartões amarelos com dígitos azuis, cursor
vermelho, cartão marcado verde e barrinha verde nos dígitos
no lugar. Na RG6, cartões pretos com dígitos brancos sobre
fundo branco; cursor e marcado invertem para branco com
moldura/subtraço pretos. Na SG6, dígitos coloridos em blocos
sobre fundo preto, com moldura pela cor do estado e o placar
também em blocos.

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
| `swappo` | `$347E` |
| `swappo-basic` | `$365C` |
| `swappo-mono` | `$358F` |
| `swappo-mono-basic` | `$376D` |
| `swappo-sg6` | `$3613` |
| `swappo-sg6-basic` | `$37F1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  dígitos da fila, move o cursor com O/P, marca e troca com M
  resolvendo três filas até fechar a cota pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 5, nível difícil e
  derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
