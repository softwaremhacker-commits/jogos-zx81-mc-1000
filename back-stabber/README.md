# Back-Stabber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 299 da frente ZX 81 - MC 1000. Dois números
são mostrados e você aposta fichas que o terceiro
número cai entre eles: acerto paga o dobro da aposta,
erro perde a aposta. Complete as mesas batendo a meta
de fichas antes de as mãos acabarem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boy and
the Snails”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por uma listagem ZX81 confirmada ainda
não convertida. (O primeiro substituto cogitado,
The Ashes, foi abandonado: outro conversor da mesma
sequência já ocupava a pasta `the-ashes/`.)

- **Back-Stabber**, listagem **ZX81** de **Tim
  Hartnell**;
- livro ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, **1982**; copyright UK
  1981), página **54**;
- o corpo do livro confere a mecânica: o computador
  mostra dois números e o jogador aposta quanto quer
  que o próximo número caia entre eles; se cair, ganha
  o dobro da aposta, se não cair, perde a aposta, com
  banca inicial de 20.

Anti-duplicado: slug `back-stabber`, título e fonte
livro+página foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres
(`backgammon-zx81` e `hunchback`, já convertidos, são
outros jogos). A pasta reservada
`the-boy-and-the-snails/` foi renomeada para
`back-stabber/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 mesas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- Cada mão mostra os números **A** e **B** (de 1 a 17,
  ordenados) e quantos números cabem **entre** eles.
  **O/P** ajusta a aposta de 1 em 1, **A/Z** de 5 em
  5 e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Confirmada a aposta, o **terceiro número gira** de
  1 a 17: **M/fogo trava**. Se o número travado cair
  **entre A e B**, a banca soma o **dobro da aposta**;
  se cair fora (ou igual a A ou B), a banca **perde a
  aposta**. Intervalo largo é mão boa para apostar
  alto; intervalo estreito pede aposta baixa ou passe.
- **Aposta 0 passa** a mão (troca os números, sem
  ganhar nem perder). Deixar o **tempo** da mão acabar
  (30/25/20 segundos por nível) também passa a mão.
- Cada **mesa** começa com banca de **20 fichas** e
  tem **meta** (32/40/48 fichas por nível) e limite
  de **mãos** (12/10/8). Bater a meta vence a mesa e
  rende 150 pontos mais a banca; zerar a banca ou
  acabar as mãos perde a mesa e **custa uma vida**.
  O giro acelera com o nível.
- Acerto vale 50 pontos mais 5 por ficha apostada e
  bônus pela sequência de acertos.
- **Cota:** 2 mesas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, mesas/cota e vidas; as
  linhas de informação mostram mesa e mão
  (`MESA1/2 MAO3/12`) e meta/intervalo
  (`META32 ENTRE6`); na cena, as cartas A e B, a carta
  do meio girando, o intervalo, fichas da banca e da
  aposta, barra da meta e barra de tempo.

## Adaptações declaradas

- O original sorteia o terceiro número sem
  interferência; aqui ele **gira e o jogador trava**
  com M/fogo, para a mão depender de tempo de reação
  além do tamanho da aposta.
- Números de 1 a 17 mostrados **ordenados** (A < B),
  com pelo menos um número entre eles.
- **Aposta 0 passa** a mão e o tempo esgotado também
  passa — no original toda mão exige aposta.
- Mesas com meta de fichas e limite de mãos, mesa
  perdida custando vida, cota de 2/3 mesas, níveis,
  vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm os
  dois números, a aposta entre eles, o pagamento em
  dobro, a perda da aposta e a banca inicial de 20.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/back-stabber.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `back-stabber.wav` / `back-stabber.cas` | `back-stabber-basic.wav` / `back-stabber-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `back-stabber-mono.wav` / `back-stabber-mono.cas` | `back-stabber-mono-basic.wav` / `back-stabber-mono-basic.cas` |
| SG6 em blocos | `back-stabber-sg6.wav` / `back-stabber-sg6.cas` | `back-stabber-sg6-basic.wav` / `back-stabber-sg6-basic.cas` |

Na CG6, fundo azul, mesa verde, cartas amarelas,
fichas e intervalo vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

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
| `back-stabber` | `$3BDE` |
| `back-stabber-basic` | `$3DBC` |
| `back-stabber-mono` | `$3BDE` |
| `back-stabber-mono-basic` | `$3DBC` |
| `back-stabber-sg6` | `$37B4` |
| `back-stabber-sg6-basic` | `$3992` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê A, B, intervalo, banca e meta, passa com aposta 0,
  aposta o necessário em intervalo largo e trava o
  número girando entre A e B — fecha a cota de 2 mesas
  pelo teclado, joga uma mão pelo joystick 1 e perde
  de propósito apostando a banca toda e travando fora
  do intervalo, além de pausa, cota 3 e parâmetros dos
  três níveis:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
