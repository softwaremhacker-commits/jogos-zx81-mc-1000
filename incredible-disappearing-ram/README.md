# Incredible Disappearing RAM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 388 da frente ZX 81 - MC 1000. Um **chip RAM
sumiu** numa grade **15×15**: o cursor percorre a grade,
cada sonda acende a leitura do **detector de RAM** e o
jogador decifra a leitura para achar o chip antes de
esgotar as sondas e o tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cordwainer
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Incredible Disappearing RAM**, programa do livro
  **Getting Acquainted With Your ZX81**, de Tim Hartnell
  (Creative Computing Press, **1982**), página **48**;
- o corpo da edição confere a mecânica: achar um chip RAM
  escondido numa grade 15×15 usando um detector de RAM,
  sem limite de palpites no original, com pontos conforme
  o número de tentativas.

Anti-duplicado: slug `incredible-disappearing-ram`,
título e fonte livro+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
as variantes com e sem hífen, com espaço e tudo junto
(`incredible disappearing ram`, `disappearing-ram`,
`incredibledisappearingram`, sem ocorrência); a página 48
desse livro estava livre. Candidatos descartados na
conferência: `table-and-graph` já reivindicado por uma
irmã da sequência 388, Rock Scissors Paper colide com
`scissors-paper-rock` já convertido e Number Guess é
vizinho de `guess-the-number`. A pasta reservada
`cogitado-cordwainer-rat/` foi renomeada para
`incredible-disappearing-ram/` só após confirmar que o
destino não existia; as irmãs da sequência 388
reivindicaram `butterfly`, `double-sine-wave` e
`table-and-graph`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 chips), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A tela mostra a grade 15×15 em pontinhos, o cursor na
  casa atual, a linha de informação (“C2 T58 S11 SEQ1”:
  chip, tempo, sondas restantes e sequência) e a leitura
  do detector (“DETECTOR ?” antes da primeira sonda).
- **O/P/A/Z** (ou o joystick 1) move o cursor pela grade;
  **M** (ou fogo) **sonda** a casa. A casa sondada fica
  marcada e a leitura passa a ser **DX + 10×DY**, onde DX
  e DY são a distância do chip à sonda (DX positivo: chip
  a leste; DY positivo: chip ao sul). Sondar de novo uma
  casa já sondada não gasta sonda. Achar o chip vale
  **100 pontos** mais 5 por segundo restante e 10 por
  acerto da sequência atual, e vem um chip novo.
- **Nível (A):** 12/9/7 sondas por chip e tempo de
  60/45/30 segundos (fácil/normal/difícil). Esgotar as
  sondas ou o tempo mostra “ERA X,Y” com a casa do chip,
  zera a sequência e custa **uma vida**.
- **Cota:** 4 chips (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, chips/cota e vidas.

## Adaptações declaradas

- No original não havia limite de palpites e os pontos
  caíam conforme as tentativas. O limite de sondas e de
  tempo por chip, os níveis, as vidas, a cota de 4/6
  chips, os pontos e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a grade
  15×15, o chip escondido e a leitura única do detector
  que o jogador aprende a decifrar — aqui declarada como
  DX + 10×DY na ajuda e no rodapé da tela.
- Na SG6 a tela vai em blocos, com grade, cursor e placar
  também em blocos; sem a linha de controles no rodapé
  (a ajuda a mostra), para a grade caber inteira.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/incredible-disappearing-ram.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `incredible-disappearing-ram.wav` / `.cas` | `incredible-disappearing-ram-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `incredible-disappearing-ram-mono.wav` / `.cas` | `incredible-disappearing-ram-mono-basic.wav` / `.cas` |
| SG6 em blocos | `incredible-disappearing-ram-sg6.wav` / `.cas` | `incredible-disappearing-ram-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul com grade amarela e cursor e leitura
vermelhos. Na RG6, tudo preto sobre fundo branco. Na SG6,
a tela em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a casa do cursor (antiga e nova)
  e as linhas alteradas (informação, detector, placar)
  são redesenhadas; a grade inteira só ao trocar de chip.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `incredible-disappearing-ram` | `$2D36` |
| `incredible-disappearing-ram-basic` | `$2F14` |
| `incredible-disappearing-ram-mono` | `$2D60` |
| `incredible-disappearing-ram-mono-basic` | `$2F3E` |
| `incredible-disappearing-ram-sg6` | `$2D1A` |
| `incredible-disappearing-ram-sg6-basic` | `$2EF8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê chip, sondas, leitura e cursor da memória e confere
  que a leitura é DX + 10×DY e que sonda repetida não
  gasta — movimentos do cursor nas quatro direções, Q
  inerte no teclado, cota de 4 chips pelo teclado com
  vida extra na metade, pausa, cota 6, acerto pelo
  joystick 1 e derrota esgotando as sondas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
