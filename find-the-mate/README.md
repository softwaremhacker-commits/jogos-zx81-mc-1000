# Find the Mate — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 352 da frente ZX 81 - MC 1000. Jogo de pares:
memorize as cartas abertas no começo da mesa, depois vire
duas por vez e ache os 10 pares antes de estourar o limite
de erros.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pig and the
Goat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um jogo ZX81
confirmado ainda não convertido:

- **Find the Mate**, um dos cinco jogos da fita **Super
  Programs 5** (cassette G5) da **ICL** para **ZX81 + 16K
  RAM**, de 1981/82, ao lado de Martian Knock Out, Graffiti,
  Labyrinth e Drop a Brick, mais o utilitário Continental;
- a fita foi anunciada em ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, e em ***Your Computer***, edições
  de **julho e setembro de 1982**, com a lista completa de
  programas e o hardware exigido;
- o corpo da resenha em ***Popular Computing Weekly***,
  **17 de junho de 1982, p. 10**, confere a mecânica: a fita
  número 5 da ICL traz os cinco jogos e o utilitário, e
  “Find the Mate is a pretty standard pairs program” — um
  jogo de pares clássico.

Anti-duplicado: slug `find-the-mate`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Da mesma série já foram convertidos Train
Race, Mind That Meteor, Martian Knock Out e Labyrinth;
Secret Message, Character Doodle, Drop a Brick e Continental
são outros programas. A pasta reservada `cogitado-pig-goat/`
foi renomeada para `find-the-mate/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 mesas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada mesa tem **20 cartas (5×4) com 10 pares** de letras
  A–J embaralhadas. No começo, as cartas ficam **abertas para
  memorizar**: 10 segundos no fácil, 6 no normal e 4 no
  difícil. Depois viram de costas.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor,
  **M** (ou fogo) vira a carta. Par igual fica aberto e vale
  **100 pontos**, mais bônus de sequência de 20 por par
  seguido sem erro. Par errado conta **erro**, as cartas
  viram de costas de novo e a sequência zera.
- **Limite de erros por mesa:** 14 no fácil, 10 no normal e
  7 no difícil. Passar do limite custa uma vida. Fechar os
  10 pares fecha a mesa (+500, mais 10 por erro que ainda
  cabia).
- **Cota:** 2 mesas (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mesas/cota e vidas; as linhas de
  informação mostram mesa e pares (`MESA1 PAR 4/10`) e erros
  e limite (`ERROS 1 LIM 14`), e os pinos sob as cartas
  marcam os pares já feitos.

## Adaptações declaradas

- Do original vêm o título, a fita Super Programs 5 da ICL
  para ZX81 + 16K e a mecânica de jogo de pares descrita na
  resenha da época. A mesa 5×4 com 10 pares de letras A–J, a
  prévia cronometrada para memorizar, o limite de erros por
  nível, a cota de 2/3 mesas, os pontos com bônus de
  sequência, as vidas e os bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.
- Na SG6 as cartas são símbolos em blocos sobre fundo preto
  (a cor da SG6 é por byte de 2×3 elementos), em vez das
  letras das outras versões.

## Versões e fitas

O mesmo fonte C (`src/find-the-mate.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `find-the-mate.wav` / `find-the-mate.cas` | `find-the-mate-basic.wav` / `find-the-mate-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `find-the-mate-mono.wav` / `find-the-mate-mono.cas` | `find-the-mate-mono-basic.wav` / `find-the-mate-mono-basic.cas` |
| SG6 em blocos | `find-the-mate-sg6.wav` / `find-the-mate-sg6.cas` | `find-the-mate-sg6-basic.wav` / `find-the-mate-sg6-basic.cas` |

Na CG6, fundo azul, cartas de costas vermelhas com desenho
amarelo, cartas abertas amarelas com letra azul ou vermelha
e pares feitos verdes, com moldura vermelha no cursor. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, símbolos em
blocos sobre fundo preto — costas em cruz vermelha, carta
aberta amarela (vermelha sob o cursor) e par feito verde —
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as cartas alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `find-the-mate` | `$30CD` |
| `find-the-mate-basic` | `$32AB` |
| `find-the-mate-mono` | `$30DB` |
| `find-the-mate-mono-basic` | `$32B9` |
| `find-the-mate-sg6` | `$3415` |
| `find-the-mate-sg6-basic` | `$35F3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as
  cartas abertas na prévia (como o jogador vê), erra um par
  de propósito, resolve as 10 duplas de duas mesas pelo
  teclado fechando a cota de 2, e pelo joystick 1 resolve uma
  mesa e depois perde as vidas errando pares até estourar o
  limite, além de pausa, cota 3 e Q inerte no teclado:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
