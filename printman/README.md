# Printman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 383 da frente ZX 81 - MC 1000. Você é o
encarregado do depósito de letras: a prensa pede seis
letras por requisição, elas aparecem por poucos segundos
e somem — memorize e selecione na ordem certa no
alfabeto, antes que cinco erros demitam você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cook and
the Rat”** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Printman**, de **Justin Perry**, type-in **1K ZX81**
  da seção *The 1K Corral*;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, página **29** (a seção
  começa na p. 26);
- o corpo da edição confirma a mecânica: o jogador é o
  encarregado do depósito de letras; a prensa envia uma
  requisição de **seis letras**, vistas por **dois
  segundos**; depois, com o cursor “O” sob o alfabeto no
  topo da tela, seleciona-se cada letra na sequência
  mostrada; **cinco entradas erradas** e o jogador é
  demitido (“sacked”), com “W” marcando cada erro; os
  pontos das letras crescem da esquerda para a direita
  do alfabeto.

Anti-duplicado: slug `printman`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`print-man`,
`print man`) — livres. Candidatos descartados: Tourist
Trap (ZX80 na edição de 1982 e Spectrum na de 1983),
Four in a Row (variante do Connect Four já convertido),
3-Dimensional Cubes (já convertido como
Three-Dimensional Cubes), Pit with Monsters (já
convertido como Monster Pit), Pot Shot (o corpo da
edição prova que é Spectrum) e Maths Maze (colide com
Math Maze). A pasta reservada `cogitado-cook-rat/` foi
renomeada para `printman/` só após confirmar que o
destino não existia e que nenhum irmão da sequência 383
reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 requisições), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada requisição mostra **6 letras** por tempo limitado
  e depois as esconde atrás de “?”. O alfabeto fica em
  duas fileiras de 13 (A–M, N–Z); **O/P** move o cursor
  para a esquerda/direita, **A/Z** sobe/desce entre as
  fileiras e **M** (ou fogo) seleciona a letra. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Letra certa na ordem preenche a casa da requisição e
  vale **10 + índice da letra** (A vale 10, Z vale 35),
  como no original, em que os pontos crescem da esquerda
  para a direita. Completar as 6 vale ainda **50 mais o
  tempo restante dividido por 10**.
- Letra errada marca um **W**: **5 erros numa mesma
  requisição custam uma vida** (a demissão do original),
  assim como deixar o relógio de resposta zerar.
- **Nível:** tempo de vista das letras de **3 s**
  (fácil), **2 s** (normal, o do original) ou **1,3 s**
  (difícil); relógio de resposta de 30/25/20 s.
- **Cota:** 6 requisições (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, requisições/cota e vidas; as
  linhas de informação mostram o pedido e a letra atual
  com os erros (`LETRA 3/6 W0/5`), e a barra mostra o
  tempo restante da vista ou da resposta.

## Adaptações declaradas

- O alfabeto em fileira única do original virou **duas
  fileiras de 13**, com cursor nas quatro direções; os
  controles são os do MC-1000 (O/P, A/Z, M ou joystick 1).
- Tempos de vista por nível, relógio de resposta, cota
  de 6/10 requisições, vidas, vida extra na metade,
  bônus de conclusão e de cota são acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  depósito de letras, a requisição de 6 letras vista por
  2 segundos, a seleção na sequência sob o alfabeto, os
  5 erros com marca “W” e demissão e os pontos crescentes
  da esquerda para a direita.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/printman.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `printman.wav` / `printman.cas` | `printman-basic.wav` / `printman-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `printman-mono.wav` / `printman-mono.cas` | `printman-mono-basic.wav` / `printman-mono-basic.cas` |
| SG6 em blocos | `printman-sg6.wav` / `printman-sg6.cas` | `printman-sg6-basic.wav` / `printman-sg6-basic.cas` |

Na CG6, fundo verde, letras e textos amarelos, destaques
e cursor vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o cursor, as casas da
  requisição e as linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `printman` | `$372F` |
| `printman-basic` | `$390D` |
| `printman-mono` | `$36D8` |
| `printman-mono-basic` | `$38B6` |
| `printman-sg6` | `$34D1` |
| `printman-sg6-basic` | `$36AF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as letras da requisição, move o cursor no alfabeto
  e seleciona na ordem — fecha a cota de 6 requisições
  pelo teclado (com vida extra na metade), perde vida
  com cinco erros, pausa/recomeça/título, cota 10, nível
  difícil, completa uma requisição pelo joystick 1 e
  perde por vidas zeradas:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
