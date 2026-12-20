# Elimination — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 280 da frente ZX 81 - MC 1000. Dois dados na mesa
e fichas de 1 a 9: marque fichas cuja soma iguale o total
dos dados para eliminá-las, e feche o quadro com a menor
soma restante que conseguir.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Cook”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Elimination**, de **Klyver** (sobrenome no sumário da
  edição), type-in **ZX80/ZX81**;
- revista ***SYNC***, volume 2, número 5, edição de
  **setembro/outubro de 1982**, página **54**;
- o corpo da edição confere a mecânica: as fichas de 1 a 9
  aparecem com a rolagem de dois dados; o jogador escolhe um
  número ou combinação de números cuja soma iguale o total
  dos dados, e os escolhidos são eliminados; o objetivo é
  eliminar todos, pesando as chances de cada total; uma
  rolagem incompatível com os números restantes encerra o
  jogo com a soma restante como placar — o menor vence.

Anti-duplicado: slug `elimination`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Simon Says (o Simon eletrônico já está
convertido) e Cyborgwars (já convertido como Cyborg Wars).
A pasta reservada `the-dog-and-the-cook/` foi renomeada para
`elimination/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 quadros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o cursor pelas fichas 1 a 9 e pela ficha
  **NOVA** no fim da fileira (**A/Z** pula 3 posições) e
  **M** (ou fogo) marca ou desmarca a ficha sob o cursor.
  No joystick 1, as direções e o fogo fazem o mesmo. A linha
  de mensagem mostra a ficha e a soma marcada (ex.:
  `FICHA9 SOMA0/10`).
- Quando a soma marcada **iguala o total dos dados**, as
  fichas marcadas saem da mesa, valem 10 pontos por unidade
  do total e os dados rolam de novo. Marcar além do total é
  recusado (`PASSA DA SOMA!`); desmarcar devolve a ficha à
  soma.
- A ficha **NOVA** gasta uma **nova rolagem**: os dados rolam
  outra vez e as marcas são limpas. Serve para escapar de
  uma rolagem sem combinação — e também como estratégia,
  guardando as fichas baixas para os totais difíceis.
- Sem combinação possível com as fichas restantes e sem nova
  rolagem, o quadro fecha: se a **soma restante** ficar na
  **meta do nível** ou abaixo, o quadro está fechado; acima
  da meta, custa uma vida. Eliminar **todas** as fichas é
  quadro perfeito, com bônus.
- **Níveis (A):** fácil meta 18 com 3 novas rolagens, normal
  meta 12 com 1 nova, difícil meta 8 sem nova rolagem.
- **Cota:** 2 quadros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as linhas
  de informação mostram os dados (`DADOS 5+5=10`) e a soma
  restante com a meta (`RESTA35 META18`).

## Adaptações declaradas

- No original, a escolha era digitada número a número e uma
  entrada imprópria encerrava o jogo na hora; aqui as fichas
  são marcadas com cursor, a confirmação é automática ao
  fechar a soma e marcar além do total só é recusado.
- A meta de soma restante por nível, as novas rolagens
  limitadas, o bônus de quadro perfeito, os pontos, as vidas
  e a cota de 2/3 quadros são acréscimos do padrão da frente
  para partida solo curta — sem eles, fechar a mesa inteira
  seria loteria e a cota, inviável. Do original vêm as
  fichas de 1 a 9, os dois dados, eliminar pela soma exata,
  o fechamento sem combinação e a soma restante como medida
  do quadro (menor é melhor).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/elimination.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `elimination.wav` / `elimination.cas` | `elimination-basic.wav` / `elimination-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `elimination-mono.wav` / `elimination-mono.cas` | `elimination-mono-basic.wav` / `elimination-mono-basic.cas` |
| SG6 em blocos | `elimination-sg6.wav` / `elimination-sg6.cas` | `elimination-sg6-basic.wav` / `elimination-sg6-basic.cas` |

Na CG6, feltro verde, dados e textos amarelos com pintas e
fichas vermelhas, bordas da mesa azuis. Na RG6, dados brancos
de contorno e pintas pretos sobre fundo branco, fichas pretas
com dígito branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- A conferência de combinação possível usa somas alcançáveis
  em passos simples: a primeira versão, com máscara de bits
  (`mask & (1 << i)`), miscompilou no sccz80 e o quadro sem
  combinação não fechava — o smoke pegou, e o fonte declara.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `elimination` | `$349B` |
| `elimination-basic` | `$3679` |
| `elimination-mono` | `$361A` |
| `elimination-mono-basic` | `$37F8` |
| `elimination-sg6` | `$3555` |
| `elimination-sg6-basic` | `$3733` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  fichas, dados e novas rolagens, escolhe a combinação que
  deixa as fichas restantes mais flexíveis para os próximos
  totais e gasta a nova rolagem só sem combinação — fecha a
  cota de 2 quadros pelo teclado e um quadro pelo joystick 1,
  além de marcar/desmarcar, nova rolagem, pausa, cota 3 e
  derrota no difícil jogando a pior combinação:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
