# Counting — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 365 da frente ZX 81 - MC 1000. Os objetos
redondos se espalham pelo quintal, o pássaro voa entre
as copas — e a abelha cruza o topo para picar e roubar
seu tempo enquanto você conta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Rat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula;
**Bears in the Wood** e **Rat Invasion**, já convertidos
na frente, são outros títulos. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Counting**, de **R A Brocklebank**, type-in ZX81
  educacional na seção **The 1K Corral** da ***ZX
  Computing***, **outubro/novembro de 1983**, **p. 47**;
- o índice de type-ins da revista classifica o programa
  como educacional ZX81 em BASIC — não é type-in só de
  Spectrum nem de ZX80 (o corpo da edição foi conferido
  contra as armadilhas do brief: na mesma revista, por
  exemplo, “Duck Shoot” e “Drainpipes” são Spectrum e
  “Catch” do verão de 1982 é ZX80).

Anti-duplicado: slug `counting`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen (`count`, `contagem`) — livres. Candidatos
descartados por colisão de título/conceito já convertido:
Calculating VAT (já há **VAT**), Cheque Book Balancer (já
há **Checkbook Balance**), Fireman (já há **The
Fireman**), Four in a Row (já há **Connect Four**),
Circle (já há **The Circle Game**), Currency Conversion
(já há **Currency Converter**) e Equations (já há
**Equation Solver** e **Quadratic Equations**). A pasta
reservada `cogitado-bear-rat/` foi renomeada para
`counting/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da seção da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada espalha **objetos redondos** pelo quintal
  (maçãs, estrelas, flores, bolas, ovos ou peixes) e
  mostra **quatro cartões de resposta** embaixo: um certo
  e três vizinhos errados. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** 3–9 objetos, todos contam, 30 s por
  rodada. **Normal:** 8–15 objetos redondos entre 3–6
  **folhas quadradas** que não contam, 25 s. **Difícil:**
  14–22 objetos entre 6–10 folhas, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- A **abelha** cruza o topo de tempos em tempos (aviso
  “ABELHA VEM!”); se chegar à árvore antes da sua
  resposta, pica e rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a árvore
  fica à esquerda, com o pássaro voando entre as copas.

## Adaptações declaradas

- O educacional original virou jogo de contagem: objetos,
  faixas de valores, folhas de distração e cartões errados
  (resposta ±1 e +2) são próprios, em pt-BR sem acentos.
  Do original vêm o tema — contar — e o título.
- A abelha que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/counting.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `counting.wav` / `counting.cas` | `counting-basic.wav` / `counting-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `counting-mono.wav` / `counting-mono.cas` | `counting-mono-basic.wav` / `counting-mono-basic.cas` |
| SG6 em blocos | `counting-sg6.wav` / `counting-sg6.cas` | `counting-sg6-basic.wav` / `counting-sg6-basic.cas` |

Na CG6, céu azul, objetos e pássaro amarelos, copa e chão
verdes, folhas e cursor vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `counting` | `$345B` |
| `counting-basic` | `$3639` |
| `counting-mono` | `$33EA` |
| `counting-mono-basic` | `$35C8` |
| `counting-sg6` | `$335E` |
| `counting-sg6-basic` | `$353C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a contagem de objetos na
  grade, espera a abelha cruzar e roubar tempo, acerta e
  erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
