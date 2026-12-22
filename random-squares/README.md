# Random Squares — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 587 da frente ZX 81 - MC 1000. Quadrados
aleatórios sobrepostos enchem a tela, como arte moderna:
ache o quadrado-alvo entre os de fundo, alinhe o seu quadro
sobre ele e carimbe antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Sandymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Random Squares**, de **J. C. Newton**, type-in
  **ZX81/TS1000** publicado na seção **Just for Fun** da
  revista ***SYNC***, vol. **4**, nº **2**,
  **março/abril de 1984**, **pp. 10–12**;
- o corpo da edição confere a mecânica: o programa enche a
  tela de quadrados 4×4 sobrepostos em posições aleatórias,
  com resultado que sugere arte moderna; a tecla **A** para
  sem deixar quadrado incompleto e, com só 1K de RAM, cabem
  poucos quadrados na tela.

Anti-duplicado: slug `random-squares`, título, variantes com
e sem hífen e fonte+edição+seção foram conferidos nos três
catálogos da frente, em `repo/` e em todas as pastas
`sequencia-*/` — livres. O **Squares** de Tim Hartnell
(*Getting Acquainted With Your ZX81*, 1982, p. 10), já
convertido na sequência 385, é outro programa, de outra
fonte e outra mecânica (tabela de quadrados com SCROLL). A
pasta reservada `cogitado-sandymen-apprentice-rat/` foi
renomeada para `random-squares/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 quadrados), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Um **quadrado-alvo** surge entre quadrados de fundo que
  mudam de lugar de tempos em tempos, sobrepostos como no
  original. Mova o **quadro 4×3** com **O/P** (esquerda/
  direita) e **A/Z** (sobe/desce) — ou as direções do
  joystick 1 — até coincidir com o alvo (a tela avisa
  “ALINHOU! M”) e aperte **M** (ou fogo) para **carimbar**.
- Carimbar no alvo fixa o quadrado e vale **100 + 2 por
  segundo restante**. Carimbar fora do alvo custa 10 pontos
  e um dos **3 carimbos** da rodada; ficar sem carimbos —
  ou deixar o **tempo** acabar — custa uma vida.
- **Nível fácil:** 3 quadrados de fundo, 30 s. **Normal:**
  5 quadrados, 25 s. **Difícil:** 7 quadrados mudando de
  lugar mais rápido, 20 s.
- **Cota:** 6 quadrados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadrados/cota e vidas, o nível,
  o tempo com os quadrados feitos (`TEMPO 27 FEI 0`), o
  aviso de alinhamento e os carimbos restantes.

## Adaptações declaradas

- Do original vêm os quadrados sobrepostos em posições
  aleatórias enchendo a tela como arte moderna. O
  quadrado-alvo, o quadro móvel 4×3 que precisa coincidir
  com ele, o carimbo com 3 tentativas, o relógio, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente —
  o original é uma demonstração gráfica sem placar, parada
  pela tecla A.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  da tecla A de parada do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/random-squares.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `random-squares.wav` / `random-squares.cas` | `random-squares-basic.wav` / `random-squares-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `random-squares-mono.wav` / `random-squares-mono.cas` | `random-squares-mono-basic.wav` / `random-squares-mono-basic.cas` |
| SG6 em blocos | `random-squares-sg6.wav` / `random-squares-sg6.cas` | `random-squares-sg6-basic.wav` / `random-squares-sg6-basic.cas` |

Na CG6, fundo azul, alvo amarelo, quadrados de fundo
vermelhos e quadro verde (amarelo quando alinhado). Na RG6,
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
| `random-squares` | `$2EDF` |
| `random-squares-basic` | `$30BD` |
| `random-squares-mono` | `$2EC2` |
| `random-squares-mono-basic` | `$30A0` |
| `random-squares-sg6` | `$2F3B` |
| `random-squares-sg6-basic` | `$3119` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a posição do alvo e move o quadro até alinhar e carimbar,
  fecha a cota de 6 quadrados pelo teclado, carimba fora do
  alvo até perder vida, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos; os quadrados
  ficam achatados nessa versão. O EMU1000 não renderiza
  SG6; para essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
