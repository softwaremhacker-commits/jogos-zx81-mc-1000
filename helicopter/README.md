# Helicopter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 569 da frente ZX 81 - MC 1000. O helicóptero voa
entre a base e o prédio enquanto você conta quem espera
resgate no telhado — e a rajada de vento cruza o céu para
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Canyoncitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico/type-in ZX81 confirmado
ainda não convertido:

- **Helicopter**, de **Ms Goodridge**, type-in educacional
  para **ZX81** na seção **Six of the Best** da revista
  ***ZX Computing***, **junho/julho de 1983**, **p. 45**
  (código E/1/B — educacional, ZX81, BASIC — na lista de
  type-ins da revista; mesma página/seção de Ants, Stairs e
  Monster Division, já convertidos como títulos distintos).

Anti-duplicado: slug `helicopter`, título, variantes e
fonte+edição+página/seção foram conferidos nos três
catálogos (principal e faixas B/C), em `repo/` e em todas as
pastas `sequencia-*/` — livres. **Helicopter Landing** já
convertido é outro título, de outra fonte (Sinclair User
nº 6, setembro de 1982, p. 30) e outra mecânica (pouso).
Candidatos descartados por colisão de variante: Fireman
(colide com The Fireman já convertido), The Martian Affair,
Micromouse, Pig Latin, Pinball, Pit with Monsters, Pontoons
e Power Boat (todos já convertidos com grafia variante).
A pasta reservada `cogitado-canyoncitymen-apprentice-rat/`
foi renomeada para `helicopter/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do caráter
educacional do original, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 resgates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra a **base** à esquerda, o **prédio**
  à direita com pessoas esperando no **telhado**, o
  **helicóptero** voando entre os dois e **quatro cartões
  numéricos** embaixo: um certo e três vizinhos. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** contar quem espera no telhado (3 a 9),
  30 s por pergunta. **Normal:** somar quem já está a
  bordo (pontos na cabine) com quem espera no telhado,
  25 s. **Difícil:** a nuvem esconde o telhado; a tela diz
  o total e quantos já estão salvos na base — responder
  quantos faltam resgatar, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  número certo (“ERA …”).
- A **rajada de vento** cruza o topo de tempos em tempos
  (aviso “VENTO VEM!”); se chegar ao prédio antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 resgates (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, resgates/cota e vidas, a
  pergunta e o tempo com os dados da conta.

## Adaptações declaradas

- Cena, pessoas, contas e cartões são próprios, em pt-BR
  sem acentos; os cartões errados são números vizinhos do
  certo. Do original vêm o título e o caráter educacional
  de contagem com helicóptero; a conta em três níveis
  (contar, somar, subtrair) é a recriação declarada.
- A rajada de vento que rouba tempo, o relógio por
  pergunta, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/helicopter.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `helicopter.wav` / `helicopter.cas` | `helicopter-basic.wav` / `helicopter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `helicopter-mono.wav` / `helicopter-mono.cas` | `helicopter-mono-basic.wav` / `helicopter-mono-basic.cas` |
| SG6 em blocos | `helicopter-sg6.wav` / `helicopter-sg6.cas` | `helicopter-sg6-basic.wav` / `helicopter-sg6-basic.cas` |

Na CG6, céu azul, base e prédio amarelos com janelas
vermelhas, pessoas e helicóptero vermelhos, chão verde.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos e os cartões em fonte de blocos
3×5.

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
| `helicopter` | `$3656` |
| `helicopter-basic` | `$3834` |
| `helicopter-mono` | `$35E5` |
| `helicopter-mono-basic` | `$37C3` |
| `helicopter-sg6` | `$34AE` |
| `helicopter-sg6-basic` | `$368C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o vento cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  resgates pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil (total − salvos) e derrota
  pelo joystick 1:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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
