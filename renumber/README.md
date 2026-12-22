# Renumber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 324 da frente ZX 81 - MC 1000. A listagem BASIC
está com os números de linha todos irregulares e a última
linha é a obrigatória 9999 STOP: dado o início (I) e o passo
(P) da renumeração, diga qual é o número novo da linha
destacada — ou do alvo do GOTO/GOSUB dela, que também muda
de número — escolhendo entre quatro cartões, antes que o
relógio zere e sem deixar o bug chegar à impressora.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boy and the
Nettles”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Renumber**, type-in da revista ***Sinclair Programs***,
  edição de **novembro/dezembro de 1982**, página **36**;
- o corpo da edição confere: rotina em código de máquina
  para o ZX81, enviada por J. Stephenson, de Bolton, que
  renumera o programa de 10 em 10; a linha 9999 tem de estar
  incluída ou o programa trava; a chamada é o comando direto
  `PRINT USR 16514`. Na mesma página há uma versão Spectrum
  de W J Steen, de Halesowen, que usa o MERGE do Spectrum,
  pergunta início e incremento e não renumera GOTO/GOSUB —
  a convertida aqui é a do ZX81.

Anti-duplicado: slug `renumber`, título, variante
`re-number` e a fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen — livres. Prime Numbers
(sequência 320) é outro programa. Candidato descartado da
mesma edição: Prime Factors, da página 38, que o corpo da
edição prova ser programa de ZX80 sem expansão (com linhas
alteradas rodaria no ZX81), e não type-in ZX81. A pasta
reservada `cogitado-boy-nettles/` foi renomeada para
`renumber/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 listagens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra **I** (início), **P** (passo)
  e **T** (segundos restantes); a outra diz a pergunta:
  **LINHA n VIRA ?** ou **GOTO n VIRA ?**. A linha destacada
  em vermelho na listagem é a da vez; se ela for um GOTO ou
  GOSUB, o número pedido é o novo número da linha alvo, não
  o dela. Exemplo da ajuda: início 100 e passo 10, a terceira
  linha vira 120. **O/P** e **A/Z** movem o cursor entre os
  quatro cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Errar risca o cartão. Na **terceira errada**, ou com o
  tempo esgotado, a resposta certa é revelada e custa uma
  vida. O **bug** cruza a pista rumo à impressora; se chegar,
  rouba 5 segundos e recomeça a travessia.
- **Níveis:** fácil, 6 linhas, início 10, passo 10 e 30 s;
  normal, 8 linhas, início 100, passo 10 ou 20 e 25 s;
  difícil, 8 linhas, início 500, passo 5 ou 25, 20 s e bug
  mais rápido.
- **Pontos:** acerto vale 100, mais 25 por nível, mais os
  segundos restantes, mais 50 se for pergunta de GOTO/GOSUB,
  menos 15 por erro na rodada (mínimo 40).
- **Cota:** 6 listagens (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vêm a renumeração de linhas BASIC, a linha
  9999 obrigatória no fim e a chamada por USR (a tela do
  computador mostra “USR”). A forma de jogo — especificação
  início/passo na tela em vez de rotina residente, listagem
  com números velhos irregulares, linha destacada, quatro
  cartões com o número certo e vizinhos, perguntas de
  referência GOTO/GOSUB com o alvo também renumerado, bug
  que rouba tempo, relógio, níveis, vidas, pontos e bônus —
  é acréscimo do padrão da frente para partida solo curta.
- Na SG6 a listagem vai em barras (texto de 8 linhas sem
  respiro não lê em blocos): barra vermelha é a linha da vez
  e o marcador verde, o alvo do GOTO; conta-se a posição da
  barra a partir do topo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/renumber.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `renumber.wav` / `renumber.cas` | `renumber-basic.wav` / `renumber-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `renumber-mono.wav` / `renumber-mono.cas` | `renumber-mono-basic.wav` / `renumber-mono-basic.cas` |
| SG6 em blocos | `renumber-sg6.wav` / `renumber-sg6.cas` | `renumber-sg6-basic.wav` / `renumber-sg6-basic.cas` |

Na CG6, sala azul, papel e cartões amarelos com tinta azul,
linha destacada e bug vermelhos e barra de tempo verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só cursor, cartões alterados, bug e
  barra de tempo são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `renumber` | `$3525` |
| `renumber-basic` | `$3703` |
| `renumber-mono` | `$3543` |
| `renumber-mono-basic` | `$3721` |
| `renumber-sg6` | `$358D` |
| `renumber-sg6-basic` | `$376B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  início/passo/linha, confere a fórmula do número novo
  (inclusive nas perguntas de GOTO), erra um cartão de
  propósito, fecha a cota de 6 pelo teclado e uma rodada
  pelo joystick 1, além de bug andando, pausa, cota 10,
  níveis e derrota por três erros em cada vida:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
