# Wizard Wiz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 329 da frente ZX 81 - MC 1000. O mago guarda um
código de três dígitos na torre; você tem dez palpites para
quebrá-lo, lendo as pretas e as brancas — e a coruja cruza o
topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wild Ass and
the Lion”** (fábula de Esopo, também grafada “The Lion and
the Wild Ass”). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Wizard Wiz**, de *The Gateway Guide to the ZX-81 and
  ZX-80*, de **Mark Charlton** (Interface);
- reproduzido em ***Sinclair Programs***, **maio/junho de
  1982**, **p. 38**;
- o corpo da edição confere a mecânica: código de **três
  dígitos** sem repetição, **dez palpites** para quebrá-lo;
  dígito certo no lugar certo dá uma **“preta”** (dígito
  invertido na tela), dígito certo no lugar errado dá uma
  **“branca”**, e não se deve repetir dígito no mesmo
  palpite. O texto avisa que o programa foi escrito para o
  ZX-80 com alterações para rodar no ZX-81, e o livro de
  origem é do ZX-81 e do ZX-80.

Anti-duplicado: slug `wizard-wiz`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **The Wizard
of Akyrz** e **The Number Wizard** já convertidos são
outros títulos, de outras fontes. Candidato descartado da
mesma edição: **Stopwatch** (p. 32), cujo corpo prova ser
jogo de ZX-80, não ZX81. A pasta reservada
`cogitado-wild-ass-lion/` foi renomeada para `wizard-wiz/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 códigos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada código tem **3 dígitos distintos** (o primeiro de 1
  a 9). **O/P** troca a casa do palpite, **A/Z** muda o
  dígito e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo. Palpite com dígito
  repetido não conta (“SEM REPETIR!”).
- Depois de cada palpite, a tela mostra o último palpite e
  o resultado (“ULT 123 P1 B2”): **preta** é dígito certo
  no lugar certo, **branca** é dígito certo no lugar
  errado.
- **Nível fácil:** 10 palpites (como no original) e 90 s
  por código. **Normal:** 8 palpites e 75 s. **Difícil:**
  6 palpites e 60 s.
- Quebrar o código vale **100 + 25 por nível + 10 por
  palpite que sobra + segundos restantes**; ficar sem
  palpites ou sem tempo custa uma vida e revela o código
  (“ERA …”).
- A **coruja** cruza o topo de tempos em tempos (aviso
  “CORUJA VEM!”); se chegar à lua antes da sua resposta,
  rouba **5 s** do relógio. A faisca da varinha passeia
  pela cena, entre a torre, o mago (ou o caldeirão, ou a
  bola de cristal) e a lua.
- **Cota:** 6 códigos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, códigos/cota e vidas, e a linha
  do palpite com o tempo (`PALP 1/10 67S`).

## Adaptações declaradas

- Do original vêm o código de três dígitos sem repetição,
  os dez palpites do nível fácil e as pretas/brancas.
  A entrada do palpite casa a casa (O/P e A/Z), o
  histórico do último palpite, a cena com torre, mago,
  caldeirão, bola de cristal e lua, a coruja que rouba
  tempo, o relógio por código, os níveis normal/difícil
  com menos palpites, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Desenhos próprios, textos em pt-BR sem acentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/wizard-wiz.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wizard-wiz.wav` / `wizard-wiz.cas` | `wizard-wiz-basic.wav` / `wizard-wiz-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wizard-wiz-mono.wav` / `wizard-wiz-mono.cas` | `wizard-wiz-mono-basic.wav` / `wizard-wiz-mono-basic.cas` |
| SG6 em blocos | `wizard-wiz-sg6.wav` / `wizard-wiz-sg6.cas` | `wizard-wiz-sg6-basic.wav` / `wizard-wiz-sg6-basic.cas` |

Na CG6, noite azul, torre e chapéu vermelhos, mago, lua e
dígitos amarelos, chão verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `wizard-wiz` | `$352D` |
| `wizard-wiz-basic` | `$370B` |
| `wizard-wiz-mono` | `$34BC` |
| `wizard-wiz-mono-basic` | `$369A` |
| `wizard-wiz-sg6` | `$34C2` |
| `wizard-wiz-sg6-basic` | `$36A0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o segredo e o palpite da memória, monta palpites casa a
  casa, prova que repetido não conta, espera a coruja
  cruzar e roubar tempo, erra de propósito, esgota os
  palpites, fecha a cota de 6 códigos pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 10, nível difícil
  e derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
