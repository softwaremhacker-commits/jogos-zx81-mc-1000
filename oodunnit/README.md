# Oodunnit? — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 375 da frente ZX 81 - MC 1000. Um crime na casa:
descubra quem fez, em que cômodo e com que arma, palpitando
contra o computador, que também palpita e aprende com as
suas cartas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boy and the
Rat”** (fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Oodunnit?**, de **S Greaves**, type-in **ZX81 16K**;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1985**, página **35**;
- o corpo da edição confere a mecânica: jogo baseado num
  jogo de tabuleiro popular, contra o computador, para
  descobrir “who done it”, onde e com o quê; o jogador
  recebe suas cartas (3 cômodos, 3 armas e 3 nomes), vê a
  planta da casa, move a peça e, ao entrar num cômodo,
  faz um palpite — o computador diz se tem alguma das
  cartas palpitadas; depois o computador se move, palpita
  e pergunta se o jogador tem as cartas dele, lembrando
  das respostas; o jogo segue até alguém acertar. Os
  nomes, cômodos e armas do original são 7 de cada:
  Paul, John, Mark, Pat, Steve, Sara e Tracy; kitchen,
  closet, bedroom, hall, lounge, stairs e bathroom;
  stick, hammer, axe, knife, gun, leadpipe e rope.

Anti-duplicado: slug `oodunnit`, título, variantes
(`oodunnit`/`whodunnit`/`whodunit`, com e sem hífen) e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/` — livres.
É distinto do Kludo comercial já convertido: este é o
type-in da ZX Computing. A pasta reservada
`cogitado-boy-rat/` foi renomeada para `oodunnit/` só após
confirmar que o destino não existia e que nenhum outro
conversor da sequência 375 reivindicara o mesmo
substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 casos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe o menu (**COMODO**, **SUSPEITO**,
  **ARMA**, **PALPITE**, **ACUSA**, **CARTA**), **A/Z**
  escolhe o item e **M** (ou fogo) confirma/executa. No
  joystick 1, as direções e o fogo fazem o mesmo. A linha
  de mensagem mostra a seleção (ex.: `COMODO SALA`,
  `CARTA MARTELO`).
- São **7 cômodos** (cozinha, armário, quarto, hall, sala,
  escada, banheiro), **7 suspeitos** (Paulo, João, Marcos,
  Pati, Estevão, Sara, Tracy) e **7 armas** (bastão,
  martelo, machado, faca, revólver, cano, corda). O
  segredo é 1 carta de cada categoria; você e o
  computador têm **9 cartas** cada (3 de cada categoria),
  vistas no menu **CARTA**.
- **Palpite** no cômodo escolhido: se o computador tiver
  alguma das 3 cartas, ele revela uma (`CARTA ...`, +25
  pontos). Se não tiver nenhuma, as cartas do palpite que
  não são suas são o segredo — pista forte (`SEM CARTA!
  PISTA`, +40), e o caderno elimina o resto da categoria.
  O placar de informação mostra quantas cartas restam
  desconhecidas por categoria (`COM4 SUS4 ARM4`).
- Depois do seu palpite, o **computador palpita** e aprende
  do mesmo jeito com as suas cartas; se ele souber as 3
  do segredo, acusa e você perde uma vida. No nível
  fácil ele palpita só em turnos alternados e ao acaso.
- **Acusação** certa fecha o caso (+500 mais 20 por
  palpite restante); errada custa uma vida. Palpites por
  caso: **14/11/8** conforme o nível; acabando, só resta
  acusar.
- **Cota:** 2 casos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, casos/cota e vidas; as linhas
  de informação mostram caso e palpites restantes
  (`CASO 1 PALP 14`) e as desconhecidas por categoria.

## Adaptações declaradas

- Nomes, cômodos e armas traduzidos para o português, sem
  acentos, como no padrão da frente.
- O dado e o cursor andando pela planta do original
  viraram o menu **O/P + A/Z + M** sobre a planta da casa
  desenhada na tela, com o detetive e o computador nos
  cômodos dos palpites.
- Caderno de cartas eliminadas automático, limite de
  palpites por caso conforme o nível, acusação final com
  custo de vida, computador que acusa ao saber o segredo,
  níveis, vidas, pontos, cota e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o segredo quem/onde/com o quê, as 7+7+7 cartas, as
  9 cartas de cada lado, a planta da casa, o palpite no
  cômodo, a revelação de carta e o computador que também
  palpita e lembra das respostas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/oodunnit.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `oodunnit.wav` / `oodunnit.cas` | `oodunnit-basic.wav` / `oodunnit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `oodunnit-mono.wav` / `oodunnit-mono.cas` | `oodunnit-mono-basic.wav` / `oodunnit-mono-basic.cas` |
| SG6 em blocos | `oodunnit-sg6.wav` / `oodunnit-sg6.cas` | `oodunnit-sg6-basic.wav` / `oodunnit-sg6-basic.cas` |

Na CG6, casa azul, paredes e móveis vermelhos, detetive,
luminárias e textos amarelos, tapetes e piso verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da planta
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `oodunnit` | `$3D76` |
| `oodunnit-basic` | `$3F54` |
| `oodunnit-mono` | `$3D16` |
| `oodunnit-mono-basic` | `$3EF4` |
| `oodunnit-sg6` | `$3D13` |
| `oodunnit-sg6-basic` | `$3EF1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  dedutivo que lê só o caderno do jogador (cartas
  conhecidas/desconhecidas), palpita o trio desconhecido,
  acusa quando resta 1 de cada categoria e fecha a cota
  de 2 casos pelo teclado e um caso pelo joystick 1, além
  de carta própria, pausa, cota 3 e derrota por acusações
  erradas:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
