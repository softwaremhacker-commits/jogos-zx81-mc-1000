# Powerboat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 296 da frente ZX 81 - MC 1000. Pilote uma lancha
num canal entre margens verdes: passe no vão entre as boias,
desvie das rochas, pegue galões de combustível e feche a
cota de regatas antes que o tanque seque.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Traveller and
His Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Powerboat**, de **Tim Hartnell**, type-in **ZX81**;
- revista ***ZX Computing***, número **1**, edição de
  **verão de 1982**, páginas **35–36**.

Anti-duplicado: slug `powerboat`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `the-traveller-and-his-dog/` foi renomeada para
`powerboat/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 regatas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** pilota a lancha entre as margens, um toque por
  coluna; **A/Z** muda a velocidade (0, 1 ou 2); **M** (ou
  fogo) é o **turbo**: gasta 3 de combustível e avança o
  canal na hora. No joystick 1, as direções e o fogo fazem o
  mesmo.
- O canal desce sozinho, mais rápido conforme o nível e a
  velocidade. **Boias** vêm em pares com um vão de 3 colunas
  (o ponto amarelo marca o centro): passar no vão vale
  **50 pontos mais 25 por ponto de velocidade**; perder a
  boia custa **6 de combustível**. **Rochas** aparecem fora
  do vão, do lado oposto ao próximo centro — bater numa
  custa uma vida. **Galões** devolvem **12 de combustível**
  e valem 20 pontos.
- O combustível cai 1 a cada avanço do canal; tanque vazio
  custa uma vida e a regata recomeça.
- **Nível (A):** boias por regata **5/7/9** e combustível
  inicial **55/60/65** (fácil/normal/difícil), com o canal
  mais rápido nos níveis altos.
- **Cota:** 2 regatas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Fechar uma regata vale
  200 mais 2 por combustível restante; cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, regatas/cota e vidas; as linhas de
  informação mostram regata e boias (`REG 1 BOIAS 2/5`) e
  combustível/velocidade (`COMB 38 VEL 1`).

## Adaptações declaradas

- Do título vêm a lancha e a ideia de regata; canal com
  margens, pares de boias com vão, rochas fora do vão,
  galões, combustível que drena, velocidade 0/1/2, turbo,
  cota de 2/3 regatas, boias por nível, vidas, pontos e
  bônus são acréscimos do padrão da frente para partida solo
  curta.
- Movimento por toque (cada toque move uma coluna ou muda um
  ponto de velocidade), para pilotar com precisão na grade.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/powerboat.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `powerboat.wav` / `powerboat.cas` | `powerboat-basic.wav` / `powerboat-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `powerboat-mono.wav` / `powerboat-mono.cas` | `powerboat-mono-basic.wav` / `powerboat-mono-basic.cas` |
| SG6 em blocos | `powerboat-sg6.wav` / `powerboat-sg6.cas` | `powerboat-sg6-basic.wav` / `powerboat-sg6-basic.cas` |

Na CG6, canal azul, margens e ondas verdes, boias e motor
vermelhos, casco, galões e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `powerboat` | `$353B` |
| `powerboat-basic` | `$3719` |
| `powerboat-mono` | `$34DD` |
| `powerboat-mono-basic` | `$36BB` |
| `powerboat-sg6` | `$34D4` |
| `powerboat-sg6-basic` | `$36B2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  próxima boia e pilota a lancha até o centro do vão,
  desviando de rocha na linha da lancha — fecha a cota de
  2 regatas pelo teclado e uma regata pelo joystick 1, além
  de pilotagem, velocidade, turbo, pausa, cota 3 e derrota
  por combustível:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
