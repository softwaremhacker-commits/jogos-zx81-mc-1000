# Word Puzzler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 329 da frente ZX 81 - MC 1000. A palavra-alvo está
escondida na grade de letras: marque o início e o fim dela
antes que o borrão de tinta roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bee-Keeper”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula; o **Beekeeper**
localizado nas buscas é type-in de VIC-20/C64 (COMPUTE!'s
Gazette, julho de 1984), não ZX81. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Word Puzzler**, de **Andrew Blackburn**, type-in
  **ZX81** em ***Sinclair Programs***, **julho/agosto de
  1982**, **pp. 26–27** (sumário p. 26, corpo conferido);
- o corpo da edição confere a mecânica: é um **gerador** de
  caça-palavras — o usuário entra com até 15 palavras de até
  12 letras, o programa as esconde numa grade **15×15** de
  letras ao acaso, na **vertical, invertidas ou na
  diagonal**, e mostra o puzzle com a lista de palavras ao
  lado da grade, pronto para imprimir e resolver.

Anti-duplicado: slug `word-puzzler`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. O **The
Puzzler** já convertido é outro título e outra fonte.
Candidatos descartados na conferência do corpo da mesma
edição: **Fire Brigade** do sumário (p. 28) é o **Fire
Escape** do corpo, já convertido; **Space Shootdown**
(Sinclair Programs, maio/junho de 1982, p. 49) já foi
convertido como **Space Shootdown**; **Wizard Wiz** foi
reivindicado por outro conversor da sequência 329. A pasta
reservada `cogitado-bee-keeper/` foi renomeada para
`word-puzzler/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras achadas), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma **grade 12×6 de letras** com uma
  **palavra-alvo** escondida (painel “ACHE …”). **O/P** e
  **A/Z** movem o cursor e **M** (ou fogo) marca o **início**
  da palavra; mova até a última letra e marque o **fim**.
  Vale nos dois sentidos — inclusive invertida. No joystick
  1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** palavra de 4 letras, só na horizontal,
  40 s por palavra. **Normal:** 5 letras, também na vertical
  e invertida, 35 s. **Difícil:** 6 letras, também na
  diagonal, 30 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  marcar um trecho errado ou deixar o tempo acabar custa uma
  vida e revela a palavra escondida (“ERA …”).
- O **borrão de tinta** cruza a primeira linha da grade de
  tempos em tempos (aviso “BORRAO VEM!”), tapando as letras
  por onde passa; se atravessar antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 palavras achadas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, achadas/cota e vidas, a
  palavra-alvo e o tempo com as achadas (`TEMPO 35 ACH 2`).

## Adaptações declaradas

- O original **gera** o puzzle 15×15 (até 15 palavras de até
  12 letras) para imprimir; aqui a grade virou **jogável**,
  12×6 com uma palavra-alvo por rodada, palavras próprias em
  pt-BR sem acentos (12 por nível, 36 no total) e marcação
  de início/fim com o cursor. Do original vêm a grade de
  letras ao acaso, a lista/palavra-alvo ao lado e as
  direções vertical, invertida e diagonal.
- O borrão que rouba tempo, o relógio por palavra, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/word-puzzler.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `word-puzzler.wav` / `word-puzzler.cas` | `word-puzzler-basic.wav` / `word-puzzler-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `word-puzzler-mono.wav` / `word-puzzler-mono.cas` | `word-puzzler-mono-basic.wav` / `word-puzzler-mono-basic.cas` |
| SG6 em blocos | `word-puzzler-sg6.wav` / `word-puzzler-sg6.cas` | `word-puzzler-sg6-basic.wav` / `word-puzzler-sg6-basic.cas` |

Na CG6, fundo azul, letras amarelas, palavra-alvo, cursor e
borrão vermelhos. Na RG6, letras pretas sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos e as letras da grade em fonte de
blocos 3×3.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade 12×6
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `word-puzzler` | `$33F5` |
| `word-puzzler-basic` | `$35D3` |
| `word-puzzler-mono` | `$341A` |
| `word-puzzler-mono-basic` | `$35F8` |
| `word-puzzler-sg6` | `$34B8` |
| `word-puzzler-sg6-basic` | `$3696` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e pontas da palavra escondida, espera o borrão
  cruzar e roubar tempo, acerta e erra de propósito, fecha a
  cota de 6 achadas pelo teclado, deixa o tempo esgotar,
  além de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
