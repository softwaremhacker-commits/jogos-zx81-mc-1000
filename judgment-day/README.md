# Judgment Day — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 366 da frente ZX 81 - MC 1000. O alien pousou
no solo numa posição numerada, a nave-mãe cruza o topo
para roubar seu tempo — e cada erro revela onde ele
estava, antes de ele mudar de lugar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula;
**Rat Invasion**, **Sewer Rat** e **Rat Race**, já
convertidos na frente, são outros títulos. Pela regra de
troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Judgment Day**, de **Robert Courtney**, type-in ZX81
  na ***Sinclair Programs***, **janeiro/fevereiro de
  1983**, **p. 43** (no sumário, “Judgment”);
- o corpo da edição foi conferido: o alien aparece como
  uma elevação no solo, o jogador entra uma posição de 1
  a 30, a nave atravessa a tela e solta a bomba, e a
  posição certa aparece depois do tiro, com 20 tiros no
  total — programa ZX81, não type-in só de Spectrum nem
  de ZX80.

Anti-duplicado: slug `judgment-day`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia
(`judgment`, `judgement`) — livres. Candidatos descartados
na conferência do corpo das edições: Stopwatch (Sinclair
Programs, maio/junho de 1982) é ZX80; Cover the Box
(julho/agosto de 1982) é o mesmo Shut the Box já
convertido; Fire Brigade do sumário é o Fire Escape já
convertido; Paintpad, Clearance, Generate, Amaze e Cube
Rotate (setembro/outubro de 1982) são Spectrum;
Alphabetical Sorting e Defenders já estavam convertidos;
Mini Bank Raid usa sintaxe de ZX80. A pasta reservada
`cogitado-goat-rat/` foi renomeada para `judgment-day/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 abates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **alien** está pousado no solo numa posição de **1 a
  20**; sua nave voa no topo e a **mira** (mostrada no
  painel) anda com **O/P**, salta 5 posições com **A/Z** e
  **M** (ou fogo) solta a bomba. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Errar** mostra a posição certa (“ERROU! ERA NN”),
  gasta um tiro e o alien muda de lugar. Ficar sem tiros
  ou sem tempo custa uma vida.
- **Nível fácil:** alien parado, 4 tiros, 30 s por alien.
  **Normal:** alien desliza devagar, 3 rochas de
  distração no solo, 3 tiros, 25 s. **Difícil:** desliza
  rápido, 5 rochas, 2 tiros, 20 s.
- A **nave-mãe** cruza o topo de tempos em tempos (aviso
  “NAVE MAE VEM!”); se atravessar antes do seu abate, o
  raio rouba **5 s** do relógio.
- Abater vale **50 + 25 por nível + segundos restantes +
  10 por tiro que sobrou**.
- **Cota:** 6 abates (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, abates/cota e vidas; o painel
  mostra mira, tiros restantes e nível, e cada alien vem
  num setor diferente (planície, deserto, colina, vale,
  praia ou cidade).

## Adaptações declaradas

- As posições 1–30 do original viraram 1–20, a grade da
  cena; em vez de digitar o número, o jogador move a mira
  numerada com O/P e A/Z (controles do MC-1000).
- Os 20 tiros do original viraram tiros por alien
  (4/3/2 conforme o nível); do original vêm o alien no
  solo, a bomba da nave e a posição certa revelada após
  o erro.
- Rochas de distração, alien deslizando, setores, a
  nave-mãe que rouba tempo, relógio por alien, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/judgment-day.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `judgment-day.wav` / `judgment-day.cas` | `judgment-day-basic.wav` / `judgment-day-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `judgment-day-mono.wav` / `judgment-day-mono.cas` | `judgment-day-mono-basic.wav` / `judgment-day-mono-basic.cas` |
| SG6 em blocos | `judgment-day-sg6.wav` / `judgment-day-sg6.cas` | `judgment-day-sg6-basic.wav` / `judgment-day-sg6-basic.cas` |

Na CG6, céu azul, alien e nave amarelos, solo verde,
rochas e nave-mãe vermelhas. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e o
painel em fonte de blocos 3×5.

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
| `judgment-day` | `$32AD` |
| `judgment-day-basic` | `$348B` |
| `judgment-day-mono` | `$3236` |
| `judgment-day-mono-basic` | `$3414` |
| `judgment-day-sg6` | `$317B` |
| `judgment-day-sg6-basic` | `$3359` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  mira/alien, confere alien, nave e solo na grade, espera
  a nave-mãe cruzar e roubar tempo, abate, erra até ficar
  sem tiros e perder vida, fecha a cota de 6 abates pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **116/116**;
  - RG6: **117/117** (checagem extra preto sobre branco);
  - SG6: **116/116**.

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
