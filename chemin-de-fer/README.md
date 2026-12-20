# Chemin de Fer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 297 da frente ZX 81 - MC 1000. Jogo de dados da
banca numa mesa com trilhos de trem: aposte as fichas, a
banca rola cinco dados e você para os seus um a um no
momento certo para fechar o dígito final mais perto de
nove, sem perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Wolf and the
Ass"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Chemin de Fer**, de **Tim Hartnell**, em ***Getting
  Acquainted With Your ZX81*** (Creative Computing Press,
  **1982**; edição do Reino Unido de 1981), p. **49**, no
  sumário e no corpo do livro de programas para o ZX81 sem
  expansão. A mecânica foi recriada do título e da
  descrição pública do jogo de dados de Hartnell: cinco
  dados, chegar o mais perto de nove valendo o dígito
  final, natural 7/8/9 para, sem natural os dados 2 e 5
  são relançados e 2/5 no relançamento valem zero, empate
  não conta.

Anti-duplicado: slug `chemin-de-fer`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres (`wolf-goat-and-cabbage` já foi convertido e é
outro jogo). A pasta reservada `the-wolf-and-the-ass/` foi
renomeada para `chemin-de-fer/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 vitórias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada começa na **aposta**: **O/P** (ou
  esquerda/direita do joystick 1) ajusta de **1 a 5
  fichas** e **M** (ou fogo) lança a banca.
- A **banca rola cinco dados** sozinha; se a soma não for
  natural (7, 8 ou 9), os dados **2 e 5 são relançados**
  uma vez, e 2/5 no relançamento **valem zero** (dado
  azul). Vale o **dígito final** da soma.
- Depois os **seus dados giram um a um**: aperte **M** (ou
  fogo) para **parar cada dado** no valor que quiser.
  Soma natural para sem relançar; sem natural, os seus
  dados 2 e 5 também são relançados, com a mesma regra
  do zero.
- **Dígito maior que o da banca vence** a rodada e vale
  **20 pontos por ficha apostada mais 10 pelo dígito**
  (natural soma mais 50). **Empate repete** a rodada sem
  custo. **Perder custa uma vida**; as vitórias já feitas
  continuam contadas.
- **Nível fácil:** o dado gira a cada 16 quadros.
  **Normal:** 11 quadros. **Difícil:** 7 quadros.
- **Cota:** 6 vitórias (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas, a aposta
  e os dígitos da banca e seus; as estrelas contam as
  vitórias e as fichas à direita, as vidas.

## Adaptações declaradas

- Do original vêm os cinco dados, o dígito final perto de
  nove, o natural 7/8/9, o relançamento dos dados 2 e 5
  valendo zero na segunda rolagem e o empate que não
  conta. Aqui a banca rola primeiro e os dados do jogador
  **giram para serem parados no tempo certo** — habilidade
  de reflexo no lugar do acaso puro, adaptação declarada
  para o padrão da frente.
- Aposta de fichas valendo pontos, pontos, cota de
  vitórias, vida extra na metade e bônus são acréscimos
  do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1) e mesa com
  trilhos e trem passando, pelo nome do jogo.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/chemin-de-fer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chemin-de-fer.wav` / `chemin-de-fer.cas` | `chemin-de-fer-basic.wav` / `chemin-de-fer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chemin-de-fer-mono.wav` / `chemin-de-fer-mono.cas` | `chemin-de-fer-mono-basic.wav` / `chemin-de-fer-mono-basic.cas` |
| SG6 em blocos | `chemin-de-fer-sg6.wav` / `chemin-de-fer-sg6.cas` | `chemin-de-fer-sg6-basic.wav` / `chemin-de-fer-sg6-basic.cas` |

Na CG6, mesa verde, dados amarelos com pips vermelhos
(banca) e verdes (você), dado girando vermelho, dados
zerados e fichas azuis, trilhos vermelhos. Na RG6, dados
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e a grade só é remontada quando
  algo muda (dado, aposta, trem).
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `chemin-de-fer` | `$3C55` |
| `chemin-de-fer-basic` | `$3E33` |
| `chemin-de-fer-mono` | `$3CB1` |
| `chemin-de-fer-mono-basic` | `$3E8F` |
| `chemin-de-fer-sg6` | `$3AA5` |
| `chemin-de-fer-sg6-basic` | `$3C83` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a face girando do estado do jogo e para cada dado no
  valor alvo no teclado e no joystick 1, aposta com O/P,
  força relançamento com dado zerado, natural 9, derrota,
  vida da metade, fecha a cota de 6, além de pausa, cota
  10, vitória no difícil e derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
