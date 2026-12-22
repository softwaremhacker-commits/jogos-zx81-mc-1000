# Electronic Dice — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 376 da frente ZX 81 - MC 1000. O dado grande
gira as faces no centro da mesa: pare-o com M (ou fogo)
bem na face do dado-alvo da esquerda, antes que o tempo
esgote. Errar a face ou deixar o relógio zerar custa
uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Prince and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Electronic Dice**, programa **ZX81 1K** número **11**
  do Apêndice 3 (*Programs for the ZX81*) de ***ZX81
  BASIC Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  página **134**;
- o corpo do livro confere a mecânica: o programa gera
  um número pseudoaleatório de **1 a 6** e o converte no
  desenho da face de um dado de verdade, com uma nova
  jogada a cada ENTER.

Anti-duplicado: slug `electronic-dice`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com/sem hífen e tudo junto — livres.
*Dice Game*, *Bar-Dice*, *Dice Simulation*, *Dice-Jack*,
*Dice and Train* e *Electronic Fence*, já convertidos,
são outros jogos. A pasta reservada
`cogitado-prince-rat/` foi renomeada para
`electronic-dice/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 376 não
haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **dado grande** do centro gira as faces de 1 a 6 em
  sequência. O **dado pequeno da esquerda** mostra o
  **alvo** da rodada e o **da direita**, a face da parada
  anterior. As linhas de informação repetem alvo, face
  anterior e tempo (`ALVO 2 ANTES 1`, `TEMPO 19`), a
  barra verde é o relógio e os blocos da base marcam o
  progresso na cota.
- **M** (ou fogo do joystick 1) **para o dado**. Face
  igual ao alvo acerta: **100 pontos** mais o tempo
  restante dividido por 10. Face errada, ou tempo
  esgotado, custa **uma vida** e sorteia um alvo novo.
- **Nível (A):** o giro troca de face a cada 18/12/7
  quadros e o tempo por alvo é de 20/15/10 segundos
  (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- O original só jogava o dado e desenhava a face, sem
  alvo nem pontuação. O dado girando, o dado-alvo, o
  dado da face anterior, a parada por reflexo, o tempo
  por alvo, os níveis, as vidas, a cota de 6/10 acertos,
  os pontos e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm o dado
  eletrônico de 1 a 6 e a face desenhada com pintas.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/electronic-dice.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `electronic-dice.wav` / `electronic-dice.cas` | `electronic-dice-basic.wav` / `electronic-dice-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `electronic-dice-mono.wav` / `electronic-dice-mono.cas` | `electronic-dice-mono-basic.wav` / `electronic-dice-mono-basic.cas` |
| SG6 em blocos | `electronic-dice-sg6.wav` / `electronic-dice-sg6.cas` | `electronic-dice-sg6-basic.wav` / `electronic-dice-sg6-basic.cas` |

Na CG6, mesa azul, dado grande amarelo de pintas
vermelhas, dados pequenos verdes de pintas amarelas,
faixa da mesa vermelha e relógio verde. Na RG6, desenhos
pretos sobre fundo branco, com as pintas em branco sobre
os dados pretos. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `electronic-dice` | `$31F2` |
| `electronic-dice-basic` | `$33D0` |
| `electronic-dice-mono` | `$3180` |
| `electronic-dice-mono-basic` | `$335E` |
| `electronic-dice-sg6` | `$322D` |
| `electronic-dice-sg6-basic` | `$340B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê face e alvo da memória e para o dado com M/fogo bem
  na face certa — erro proposital, cota de 6 acertos pelo
  teclado com vida extra na metade, pausa, cota 10,
  acerto pelo joystick 1 e derrota por tempo esgotado:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
