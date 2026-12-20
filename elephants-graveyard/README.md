# Elephants Graveyard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 305 da frente ZX 81 - MC 1000. No cemitério dos
elefantes, recolha o marfim espalhado pela savana fugindo
dos elefantes que perseguem o explorador — e use o apito
para atordoá-los quando chegarem perto demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and the
Hunter”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Elephants Graveyard**, type-in ZX81 da revista
  ***ZX Computing***, edição de **agosto/setembro de 1982**,
  páginas **80–82** (autor não localizado no sumário
  consultado);
- na mesma edição, a seção *Spectrum Programs* é separada
  (pp. 92–94), o que confirma o programa na parte ZX81 da
  revista.

Anti-duplicado: slug `elephants-graveyard`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres, e distinto de
*Find the Elephant*, já convertido. A pasta reservada
`the-hare-and-the-hunter/` foi renomeada para
`elephants-graveyard/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 expedições), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) anda pela savana
  20×10; **M** (ou fogo) apita. Árvores, ossos e poças de
  água bloqueiam o caminho — e o dos elefantes também.
- Recolha todos os **marfins** da expedição (+100 pontos
  cada) antes que o tempo acabe. Os **elefantes** perseguem
  o explorador passo a passo; se um pisar nele, ou se o
  tempo esgotar, perde-se uma vida e a expedição recomeça.
  Encostar num elefante não fere — ele bloqueia a casa.
- **Apito:** elefante a até 3 casas foge um passo e fica
  atordoado por alguns segundos (+10 pontos por elefante).
  O apito só é gasto se houver elefante perto, e cada
  marfim recolhido recarrega 1 apito (máximo 5; começa
  com 3).
- **Nível (A):** marfins 4/5/6, elefantes 2/3/4, tempo
  120/100/80 segundos e passo do elefante mais rápido
  conforme o nível. Fechar uma expedição vale 300 pontos
  mais 2 por segundo restante.
- **Cota:** 3 expedições (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, expedições/cota e vidas; a linha
  de informação mostra marfins, tempo e apitos
  (`MARF 1/4 T119 A4`).

## Adaptações declaradas

- Do type-in original vem o título e o tema do cemitério
  dos elefantes; a mecânica de recolher marfim fugindo dos
  elefantes, o apito que atordoa e recarrega, os obstáculos
  da savana, o tempo por expedição, os níveis, a cota de
  3/5 expedições, as vidas, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/elephants-graveyard.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `elephants-graveyard.wav` / `.cas` | `elephants-graveyard-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `elephants-graveyard-mono.wav` / `.cas` | `elephants-graveyard-mono-basic.wav` / `.cas` |
| SG6 em blocos | `elephants-graveyard-sg6.wav` / `.cas` | `elephants-graveyard-sg6-basic.wav` / `.cas` |

Na CG6, savana amarela, árvores e explorador verdes,
elefantes, ossos e água azuis, marfim, sol e textos
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `elephants-graveyard` | `$3D17` |
| `elephants-graveyard-basic` | `$3EF5` |
| `elephants-graveyard-mono` | `$3D3D` |
| `elephants-graveyard-mono-basic` | `$3F1B` |
| `elephants-graveyard-sg6` | `$3BC7` |
| `elephants-graveyard-sg6-basic` | `$3DA5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, os marfins e os elefantes, traça o caminho mais
  seguro (custo extra perto de elefante acordado) e apita
  quando um elefante chega a 2 casas — fecha a cota de 3
  expedições pelo teclado e uma expedição pelo joystick 1,
  além de andar nas 4 direções, apito sem elefante perto
  não gastar carga, pausa, cota 5 e derrota encostando nos
  elefantes até zerar as vidas:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
