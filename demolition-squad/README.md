# Demolition Squad — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 353 da frente ZX 81 - MC 1000. Equipe de
demolição no canteiro: ponha a carga junto aos pilares
rachados, acenda o pavio e saia da cruz da explosão —
sem deixar o fiscal de obra roubar suas cargas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Demolition Squad**, de **Cyrus D Feyz**, type-in para
  **ZX81**;
- publicado na ***ZX Computing*** de **agosto/setembro de
  1985**, **p. 28** (o índice de type-ins da revista lista
  Demolition Squad, Cyrus D Feyz, Aug/Sep'85 p.028, jogo
  ZX81 em BASIC);
- distinto de **Demolition** (Phipps Associates, 1982), já
  convertido nesta frente — título, autor e fonte são
  outros.

Anti-duplicado: slug `demolition-squad`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`demolitionsquad`) —
livres; o único vizinho é o **Demolition** citado acima,
de outra fonte. A pasta reservada `cogitado-crow-dog/` foi
renomeada para `demolition-squad/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 prédios), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- No canteiro de 20×10, **O/P** e **A/Z** (ou o joystick 1)
  andam e **M** (ou o fogo) põe uma **carga** no chão, na
  casa do demolido. Só uma carga por vez: o **pavio de 3 s**
  queima e a **explosão em cruz** derruba os **pilares
  rachados** (os alvos, verdes com faixa) e as paredes que
  estiverem na cruz. Ficar na cruz custa uma vida.
- O **fiscal de obra** patrulha o canteiro na horizontal,
  mudando de fileira ao bater na parede ou na ponta; se
  encostar em você, rouba **uma carga e 5 s** e sai
  atordoado para a ponta. Se a explosão pegar o fiscal,
  são **30 pontos** e ele sai atordoado do mesmo jeito.
- A **caixa de TNT** no canteiro dá **carga extra** e 20
  pontos ao passar por ela. Barreiras não explodem.
- **Nível fácil:** 4 alvos, 8 cargas, 60 s por prédio,
  raio da cruz 2. **Normal:** 6 alvos, 9 cargas, 45 s,
  raio 2. **Difícil:** 8 alvos, 10 cargas, 30 s, raio 1 —
  a carga tem de ficar colada no alvo. A cada prédio os
  alvos e os vãos das paredes mudam de lugar.
- Alvo derrubado vale **50**; prédio no chão vale **100
  mais os segundos restantes**. Tempo esgotado, ficar na
  explosão ou ficar sem cargas com alvo de pé custa uma
  vida e o prédio recomeça.
- **Cota:** 3 prédios (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, prédios/cota e vidas, o prédio
  da vez e o tempo, e embaixo cargas, alvos, pavio e raio.

## Adaptações declaradas

- Do título vêm a equipe de demolição e o canteiro; a
  mecânica de cargas com pavio, explosão em cruz, pilares
  rachados, paredes com vão, barreiras, caixa de TNT e
  fiscal em patrulha que rouba carga e tempo é recriação
  desta conversão, declarada como adaptação.
- São acréscimos do padrão da frente: níveis com alvos,
  cargas, tempo e raio próprios, pontos, vidas, cota e
  bônus.
- Controles do MC-1000 (O/P/A/Z + M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/demolition-squad.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `demolition-squad.wav` / `demolition-squad.cas` | `demolition-squad-basic.wav` / `demolition-squad-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `demolition-squad-mono.wav` / `demolition-squad-mono.cas` | `demolition-squad-mono-basic.wav` / `demolition-squad-mono-basic.cas` |
| SG6 em blocos | `demolition-squad-sg6.wav` / `demolition-squad-sg6.cas` | `demolition-squad-sg6-basic.wav` / `demolition-squad-sg6-basic.cas` |

Na CG6, fundo azul, demolido e TNT amarelos, paredes e
carga vermelhas, alvos e fiscal verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células que podem mudar
  (demolido, fiscal, carga, explosão e TNT) são
  redesenhadas a cada quadro.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `demolition-squad` | `$3CF7` |
| `demolition-squad-basic` | `$3ED5` |
| `demolition-squad-mono` | `$3D39` |
| `demolition-squad-mono-basic` | `$3F17` |
| `demolition-squad-sg6` | `$39B9` |
| `demolition-squad-sg6-basic` | `$3B97` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade, os alvos e o fiscal, busca a TNT, demole alvo,
  fica na cruz e perde vida, fecha a cota de 3 prédios pelo
  teclado, confere cota 5, pausa, nível difícil com tempo
  esgotado fugindo do fiscal e derrota pelo joystick 1
  ficando na própria explosão:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
