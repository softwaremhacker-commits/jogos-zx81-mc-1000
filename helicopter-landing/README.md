# HELICOPTER LANDING — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 314 da frente ZX 81 - MC 1000. Pouse o
helicóptero na pista H, entre os prédios, controlando
gravidade, vento e combustível: pouso duro, prédio ou
chão fora da pista custam uma vida. Acerte a cota de
pousos antes de perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mosquito
and the Bull”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Helicopter Landing**, type-in ZX81 da seção
  *Program Printout* da revista ***Sinclair User***,
  **nº 6, setembro de 1982**, página **30**;
- o corpo da edição confere a seção: oito páginas de
  programas ZX81 (pp. 27–34), na ordem Flycatcher,
  Window Cleaner, Odds and Evens, Helicopter Landing,
  Ammeter and Voltmeter Conversion, Rifle Range, Towns
  e Space Trawler — os vizinhos já convertidos nesta
  frente confirmam a paginação (Flycatcher p. 27,
  Window Cleaner p. 28, Odds and Evens p. 29, Rifle
  Range p. 31, Towns p. 32, Space Trawler p. 33). A
  seção Spectrum da edição é um encarte separado, fora
  do Program Printout.

Anti-duplicado: slug `helicopter-landing`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres (os `chopper-*` existentes são
outros jogos). A pasta reservada
`cogitado-mosquito-bull/` foi renomeada para
`helicopter-landing/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 pousos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- **O/P** guiam para os lados (ajustam a velocidade
  lateral, que persiste com um pouco de arrasto), **A**
  ou **M**/fogo dão empuxo e fazem subir, **Z** freia o
  lado e desce mais rápido. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A gravidade puxa o helicóptero para baixo a cada
  passo; o **vento** empurra de lado de tempos em
  tempos e o **combustível** cai com o tempo e com o
  empuxo — sem combustível, não há empuxo e é só
  planar até o chão.
- Pouso bom: os dois esquis dentro da **pista H**, com
  velocidade de queda e lateral dentro do limite do
  nível. Bater em prédio, pousar fora da pista ou duro
  demais custa uma vida. Pouso vale **100 pontos mais
  metade do combustível restante**, +50 se suave
  (queda ≤ 1) e +25 se sem velocidade lateral.
- **Nível (A):** fácil tem pista de 5, combustível
  140, sem vento, prédios até 2 e queda máxima 2;
  normal tem pista de 4, combustível 110, vento de
  −1 a 1, prédios até 3 e queda máxima 2; difícil tem
  pista de 3, combustível 90, vento ±1, prédios até 3,
  queda máxima 1 e passos mais rápidos.
- **Cota:** 6 pousos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as
  linhas de informação mostram rodada e combustível
  (`P1 COMB 139`) e vento e velocidade vertical
  (`VENTO 0 VY 1`).

## Adaptações declaradas

- A cena com prédios, pista H, estrelas e helicóptero
  de rotor piscando foi desenhada para esta conversão,
  em grade de 20×12 células.
- Gravidade por passos, velocidade lateral persistente
  com arrasto, vento, combustível, limites de pouso
  suave, pontos por combustível restante e bônus de
  suavidade são a leitura jogável do título, no padrão
  da frente.
- Níveis, vidas, cota de 6/10 pousos, pontos e bônus
  são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/helicopter-landing.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `helicopter-landing.wav` / `.cas` | `helicopter-landing-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `helicopter-landing-mono.wav` / `.cas` | `helicopter-landing-mono-basic.wav` / `.cas` |
| SG6 em blocos | `helicopter-landing-sg6.wav` / `.cas` | `helicopter-landing-sg6-basic.wav` / `.cas` |

Na CG6, céu azul, helicóptero vermelho, pista e
textos amarelos, prédios e chão verdes com janelas
amarelas. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e
  IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o helicóptero (rotor
  piscando e movimento) e as linhas alteradas são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `helicopter-landing` | `$311E` |
| `helicopter-landing-basic` | `$32FC` |
| `helicopter-landing-mono` | `$3144` |
| `helicopter-landing-mono-basic` | `$3322` |
| `helicopter-landing-sg6` | `$3074` |
| `helicopter-landing-sg6-basic` | `$3252` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê pista, posição, velocidades, vento e combustível,
  guia e dá empuxo até pousar, cumpre a cota pelo
  teclado e pousa pelo joystick 1, além de Q inerte,
  pausa, cota 10, parâmetros dos três níveis e derrota
  caindo fora da pista três vezes:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
