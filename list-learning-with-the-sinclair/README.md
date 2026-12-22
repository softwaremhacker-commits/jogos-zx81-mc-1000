# List Learning with the Sinclair — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 554 da frente ZX 81 - MC 1000. Revise o par
elemento/símbolo, responda nos cartões antes de o borrão
roubar seu tempo e feche a cota da lista.

## Origem e troca declarada

O cogitado reservado da sequência era **“Sublimitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **List Learning with the Sinclair**, type-in ZX81 de
  **James John Hollandsworth**;
- revista ***SYNC***, vol. 2, nº 5, **setembro/outubro de
  1982**, **pp. 29–33** (no sumário da edição o título sai
  como “List Learning with the ZX81”; o corpo do artigo traz
  “List Learning with the Sinclair”);
- o corpo da edição confirma que é programa ZX81 (8K ROM,
  listagem impressa direto de um ZX81) e a mecânica: uma
  lista de dois itens emparelhados para memorizar — pensada
  para os 92 elementos naturais e seus símbolos, servindo
  também para estados e capitais — com modos de **revisão da
  lista** (um item pisca, pausa, e o par aparece; depois o
  sentido inverte), **treino de prática** (perguntas nos dois
  sentidos, sem repetir par já acertado) e **quiz de
  velocidade** de 60 segundos, com ponto por acerto e
  penalidade por erro.

Anti-duplicado: slug `list-learning-with-the-sinclair`, a
variante `list-learning-with-the-zx81`, título e fonte
(revista + edição + páginas) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres (os títulos com “list” já
convertidos são outros: Telephone List, List Option, The
List Command Routine etc.). A pasta reservada
`cogitado-sublimitymen-apprentice-rat/` foi renomeada para
`list-learning-with-the-sinclair/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada começa com a **revisão relâmpago do par**
  (“REVISE FERRO”, “FERRO = FE”), como o modo de revisão do
  original; em seguida vira pergunta com **quatro cartões**
  embaixo — um certo e três de outros pares do mesmo nível.
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Nível fácil:** nome → símbolo (FERRO, OURO, PRATA, COBRE,
  CARBONO, HELIO), 30 s por pergunta e revisão mais longa.
  **Normal:** símbolo → nome (ZINCO, CHUMBO, ESTANHO, SODIO,
  CALCIO, IODO), 25 s. **Difícil:** alterna os dois sentidos
  a cada rodada (ENXOFRE, FLUOR, CLORO, SILICIO, NIQUEL,
  CROMO), 20 s e revisão curta.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  par certo (“ERA FERRO = FE”).
- O **borrão** cruza o topo de tempos em tempos (aviso
  “BORRAO VEM!”); se chegar à pilha de azulejos antes da sua
  resposta, rouba **5 s** do relógio. A lupa anda sobre a
  lista em prateleiras à esquerda e o azulejo do elemento,
  com núcleo e elétrons, fica no centro.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta e
  o tempo com os pares (`TEMPO 25 PAR 2`).

## Adaptações declaradas

- A lista é própria e fixa: 18 pares elemento/símbolo em
  pt-BR sem acentos (6 por nível), em vez dos 92 elementos ou
  da lista digitada pelo usuário do original; os três modos
  do artigo viraram revisão relâmpago do par seguida da
  pergunta cronometrada nos dois sentidos, com quatro
  cartões em vez de digitar a resposta.
- O borrão que rouba tempo, a lupa, o azulejo do elemento,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/list-learning-with-the-sinclair.c`)
gera três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `list-learning-with-the-sinclair.wav` / `.cas` | `list-learning-with-the-sinclair-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `list-learning-with-the-sinclair-mono.wav` / `.cas` | `list-learning-with-the-sinclair-mono-basic.wav` / `.cas` |
| SG6 em blocos | `list-learning-with-the-sinclair-sg6.wav` / `.cas` | `list-learning-with-the-sinclair-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, azulejo e cartões amarelos, prateleiras
verdes, núcleo/elétrons e borrão vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `list-learning-with-the-sinclair` | `$3602` |
| `list-learning-with-the-sinclair-basic` | `$37E0` |
| `list-learning-with-the-sinclair-mono` | `$3591` |
| `list-learning-with-the-sinclair-mono-basic` | `$376F` |
| `list-learning-with-the-sinclair-sg6` | `$359E` |
| `list-learning-with-the-sinclair-sg6-basic` | `$377C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a revisão do par, espera o
  borrão cruzar e roubar tempo, acerta e erra de propósito,
  fecha a cota de 6 acertos pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil e derrota
  pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
