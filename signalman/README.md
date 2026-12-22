# Signalman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 370 da frente ZX 81 - MC 1000. Você é o
sinaleiro: cada trem vem pedindo uma via, e cabe a você
pôr a agulha na via certa e abrir o sinal antes que ele
chegue à junção.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tortoise and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Signalman**, de **Norman Martin**, type-in **ZX81**
  na seção de trens (*Train entries steam in*) da revista
  ***ZX Computing***, edição de **dezembro de
  1982/janeiro de 1983**, página **87**;
- o índice de type-ins da revista marca o programa como
  jogo ZX81 em BASIC; não confundir com o Signalman de
  Spectrum de 1985, nem com *Arithmetic Point Duty*, outro
  programa da mesma página, já convertido.

Anti-duplicado: slug `signalman`, título e variantes
(`signal-man`, `signal man`) e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados: Tourist Trap (o corpo da edição
prova que é ZX80 no verão de 1982 e Spectrum em 1983),
Shift e Sketchpad (ZX80), One Armed Bandit e Four in a
Row (variantes dos já convertidos Bandit/One-Arm Bandit
e Connect Four). A pasta reservada
`cogitado-tortoise-rat/` foi renomeada para `signalman/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da seção
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 turnos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada trem vem da esquerda pedindo a **via 1, 2 ou 3**
  (linha `TREM VIA n`). **O/P** (ou **A/Z**) põe a agulha
  na via escolhida — o marcador amarelo junto à junção
  mostra onde ela está — e **M** (ou fogo) alterna o sinal
  entre **vermelho** e **verde**. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Na junção, sinal **verde com agulha certa** manda o trem
  à plataforma: **+50 pontos**. Sinal verde com **agulha
  errada** custa uma vida. Sinal **vermelho** segura o
  trem na junção, mas a **paciência** dele conta — se
  zerar, custa uma vida também.
- A cada 4º trem vem um **expresso**: mais rápido e
  valendo **100 pontos**.
- **Turno:** acertar **6/8/10 trens** conforme o nível
  fecha um turno (+200). **Cota:** 2 turnos (padrão) ou 3.
  São 3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, turnos/cota e vidas; as linhas
  de informação mostram a via pedida e a agulha/sinal
  (ex.: `AG 2 VERDE 1/6`).

## Adaptações declaradas

- Do original vêm o título, o tema ferroviário e o
  sinaleiro; a mecânica de agulha nas três vias, sinal
  vermelho/verde com paciência, expresso a cada 4º trem,
  turnos de 6/8/10 trens por nível, cota de 2/3 turnos,
  vidas, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/signalman.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `signalman.wav` / `signalman.cas` | `signalman-basic.wav` / `signalman-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `signalman-mono.wav` / `signalman-mono.cas` | `signalman-mono-basic.wav` / `signalman-mono-basic.cas` |
| SG6 em blocos | `signalman-sg6.wav` / `signalman-sg6.cas` | `signalman-sg6-basic.wav` / `signalman-sg6-basic.cas` |

Na CG6, céu azul, trilhos e plataformas verdes, locomotiva
e cabine vermelhas, vagões e textos amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `signalman` | `$30FC` |
| `signalman-basic` | `$32DA` |
| `signalman-mono` | `$309F` |
| `signalman-mono-basic` | `$327D` |
| `signalman-sg6` | `$3006` |
| `signalman-sg6-basic` | `$31E4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  sinaleiro que lê a via pedida, põe a agulha e abre o
  sinal — fecha a cota de 2 turnos pelo teclado e um turno
  pelo joystick 1, além de trem segurado no vermelho com
  paciência caindo, expresso, via errada custando vida,
  pausa, cota 3 e derrota por vias erradas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
