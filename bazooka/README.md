# Bazooka — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 308 da frente ZX 81 - MC 1000. Um tanque avança
pelo campo atirando em você: manobre a bazuca, use os sacos
de areia como cobertura e derrube o tanque antes que ele
passe — ou acerte você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Bazooka**, de **A S Gale**, de Exeter, type-in
  **ZX81 1K**;
- revista ***Sinclair User***, edição de **agosto de 1982**,
  página **31**;
- o corpo da edição confere a mecânica: manobrar a bazuca
  com as teclas **1 e Q** e atirar com **0** no tanque que
  avança, antes que ele acerte você com a arma dele; o
  programa se destaca por gráficos sem cintilação e por um
  inimigo que revida, num ZX81 de 1K, com placar de tanques
  atingidos.

Anti-duplicado: slug `bazooka`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados da mesma edição e arredores: Helicopter Landing
(ZX80 no corpo da edição), Old Forty-Niner (é o Forty Niner
já convertido), Cover the Box (é o Shut the Box já
convertido) e Fire Brigade (é o Fire Escape do corpo, já
convertido). A pasta reservada `the-lion-and-the-ass/` foi
renomeada para `bazooka/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 tanques), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A/Z** sobe/desce entre as fileiras e **O/P** avança ou
  recua nas colunas da esquerda; **M** (ou fogo) dispara o
  foguete. No joystick 1, as direções e o fogo fazem o mesmo.
- O **tanque** entra pela direita e avança procurando a sua
  fileira, **atirando de volta** de tempos em tempos (mais
  rápido e com mais cadência nos níveis altos). Se o tiro
  dele acertar você, se ele atropelar você ou se passar da
  sua linha, perde uma vida. Desviar do tiro até ele sair da
  tela vale **+10**.
- Os **sacos de areia** na coluna do meio seguram tiros dos
  dois lados e aguentam **2 impactos** antes de cair
  (derrubar um com o foguete vale **+10**); o tanque esmaga
  o saco que estiver no caminho dele.
- Acerto no tanque vale **+50** e derrubá-lo, **+100** a
  mais. A cada **3 tanques** vem um **blindado** com 2 HP.
  Interceptar o tiro do tanque com o seu foguete vale **+25**.
  Um foguete por vez, com recarga curta entre tiros.
- **Cota:** 6 tanques (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tanques/cota e vidas; as linhas
  de informação mostram posição e HP do tanque
  (`TANQUE X17 HP1`) e o estado do foguete (`M FOGO T1`).

## Adaptações declaradas

- As teclas 1/Q/0 do original viraram o padrão da frente
  (A/Z/O/P e M, ou joystick 1), com avanço/recuo lateral
  além do sobe/desce.
- Sacos de areia como cobertura destrutível, blindado a cada
  3 tanques, interceptação, pontos por desvio, níveis, cota
  de 6/10 tanques, vidas e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a bazuca
  manobrável, o tanque que avança e revida e o placar de
  tanques atingidos.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bazooka.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bazooka.wav` / `bazooka.cas` | `bazooka-basic.wav` / `bazooka-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bazooka-mono.wav` / `bazooka-mono.cas` | `bazooka-mono-basic.wav` / `bazooka-mono-basic.cas` |
| SG6 em blocos | `bazooka-sg6.wav` / `bazooka-sg6.cas` | `bazooka-sg6-basic.wav` / `bazooka-sg6-basic.cas` |

Na CG6, campo verde, sacos de areia e textos amarelos,
tanque azul com torre e esteiras vermelhas, soldado e tiros
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `bazooka` | `$3A89` |
| `bazooka-basic` | `$3C67` |
| `bazooka-mono` | `$3A21` |
| `bazooka-mono-basic` | `$3BFF` |
| `bazooka-sg6` | `$38D2` |
| `bazooka-sg6-basic` | `$3AB0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que se
  alinha com o tanque, atira (inclusive através dos sacos de
  areia e contra o blindado de 2 HP) e desvia do tiro de
  revide — fecha a cota de 6 tanques pelo teclado e derruba
  um tanque pelo joystick 1, além de pausa, cota 10 e derrota
  ficando na fileira do tanque sem atirar:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
