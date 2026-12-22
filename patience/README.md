# Patience — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 566 da frente ZX 81 - MC 1000. Paciência
reduzida: quatro colunas com cartas viradas embaixo,
monte, descarte e quatro fundações por naipe que sobem
em sequência — desempilhe as bloqueadoras e suba as
cartas certas antes que o tempo da mão acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Monumentmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Patience**, de **Mike Eida**, type-in para **ZX81**
  em ***ZX Computing*** nº **11**, **fevereiro/março de
  1984**, **p. 117**;
- o corpo foi conferido: o índice de type-ins da revista
  classifica o programa como jogo ZX81 em BASIC e o
  sumário da edição lista “Patience by Mike Eida for the
  ZX81” — não é Spectrum nem ZX80, e não é o *Patience*
  da Haven Hardware para ZX Spectrum.

Anti-duplicado: slug `patience`, título, variantes e
fonte revista+edição+página (ZX Computing nº 11,
fev/mar 1984, p. 117) foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência 566
— livres. A pasta reservada
`cogitado-monumentmen-apprentice-rat/` foi renomeada
para `patience/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da paciência
clássica, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 cartas na fundação),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** (e **A/Z**) move o cursor entre monte,
  descarte e as 4 colunas. **M** (ou fogo) no monte
  **compra** para o descarte; numa carta **seleciona**
  (marca `*`); de novo na mesma carta tenta a
  **fundação**; numa coluna destino **empilha**,
  descendo um valor e alternando a cor. Coluna vazia
  aceita qualquer carta.
- Naipes: **C** copas e **O** ouros (vermelhos), **E**
  espadas e **P** paus (pretos). A fundação de cada
  naipe sobe em sequência (A, 2, 3 … K). Carta que sai
  da coluna revela a virada de baixo.
- Cada **mão** pede **8 cartas na fundação** e vale
  bônus de 100; a próxima mão gira os naipes e adianta
  a base. Fundação vale **50 pontos**, empilhar vale
  **10**.
- **Nível:** fácil fundações do A e 90 s por mão;
  normal do 3 e 75 s; difícil do 5 e 60 s.
- Jogada inválida conta erro; **3 erros custam uma
  vida**. Tempo esgotado custa uma vida e redistribui a
  mão. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, fundação/cota e vidas; as
  linhas de informação mostram as fundações, o monte e
  o descarte, e os cartões mostram o topo de cada
  coluna com quantas cartas há embaixo (`1:4O+2`).

## Adaptações declaradas

- A paciência clássica virou partida solo curta: 4
  colunas (em vez de 7) com 3 cartas cada — bloqueadora
  no topo e as precisadas viradas embaixo —, monte de
  4 cartas, descarte e fundações que já começam
  adiantadas conforme o nível. Coluna vazia aceita
  qualquer carta, simplificação declarada.
- Cota de 12/20 cartas na fundação, mãos de 8 cartas,
  tempo por mão, erros que custam vida, pontos, vidas
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/patience.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `patience.wav` / `patience.cas` | `patience-basic.wav` / `patience-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `patience-mono.wav` / `patience-mono.cas` | `patience-mono-basic.wav` / `patience-mono-basic.cas` |
| SG6 em blocos | `patience-sg6.wav` / `patience-sg6.cas` | `patience-sg6-basic.wav` / `patience-sg6-basic.cas` |

Na CG6, mesa azul, cartas vermelhas e amarelas, cartas
viradas amarelas e cursor vermelho. Na RG6, cartas
pretas sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos e os cartões em fonte de blocos 3×5.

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
| `patience` | `$3A3C` |
| `patience-basic` | `$3C1A` |
| `patience-mono` | `$39FE` |
| `patience-mono-basic` | `$3BDC` |
| `patience-sg6` | `$3AB6` |
| `patience-sg6-basic` | `$3C94` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o estado das cartas, compra do monte, erra de
  propósito, resolve a paciência por busca de jogadas
  até a metade, completa a mão, cumpre a cota de 12 pelo
  teclado, deixa o tempo esgotar, além de pausa, cota
  20, nível difícil e derrota por erros pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
