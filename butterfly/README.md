# Butterfly — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 388 da frente ZX 81 - MC 1000. O
**espelhamento nos quatro quadrantes** do programa
original vira partida: a **asa esquerda** da borboleta
aparece em duas fileiras de pontos e o jogador escolhe,
entre **quatro cartões**, a **asa direita espelhada**
(fileiras invertidas) antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Chandler and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Butterfly**, programa do livro **Getting Acquainted
  With Your ZX81**, de Tim Hartnell (Creative Computing
  Press, **1982**), página **23**;
- o corpo da edição confere a mecânica: é a versão
  simples do Capriccio, que cabe em 1K; plota um ponto ao
  acaso e os três espelhos nos quatro quadrantes, sem
  apagar, até a tela virar um retângulo preto sólido.

Anti-duplicado: slug `butterfly`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`butter-fly`, `butter fly` e `the-butterfly` (sem
ocorrência como jogo convertido; só o cogitado de
Andersen citado na entrada do Periscope) e os vizinhos
`capriccio` e `pattern-master` — são outros programas do
mesmo livro; a página 23 desse livro estava livre.
Também foi descartado o candidato Quadratic Equation
(p. 13 do mesmo livro) por colidir com `quadratic-equations`
já convertido. A pasta reservada `cogitado-chandler-rat/`
foi renomeada para `butterfly/` só após confirmar que o
destino não existia; as irmãs da sequência 388
reivindicaram `table-and-graph`, `double-sine-wave` e
`incredible-disappearing-ram`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“ASA ESQUERDA:”** com duas fileiras de
  quatro casas (“X” é ponto, “.” é vazio) e o corpo “I” da
  borboleta, a pergunta **“ASA DIREITA?”** e **quatro
  cartões** em grade 2×2, cada um com duas fileiras, com o
  cursor “>” no cartão escolhido. A asa certa é o
  **espelho horizontal** da esquerda (cada fileira
  invertida); os distratores são a cópia sem espelhar, a
  virada vertical e a virada nos dois eixos — sempre os
  quatro distintos por desenho, para haver uma só
  resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma asa nova.
  Erro ou tempo esgotado mostra “ERA O ESPELHO!”, zera a
  sequência e custa **uma vida**.
- **Nível (A):** 3/4/5 pontos na asa e tempo de
  20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da asa, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um desenho sem jogador: ele plotava
  pontos ao acaso e os três espelhos nos quatro
  quadrantes até encher a tela. A asa esquerda de duas
  fileiras, escolher o espelho entre quatro cartões, os
  três distratores (cópia, virada vertical, virada nos
  dois eixos), o tempo por asa, os níveis de pontos, as
  vidas, a cota de 6/10 acertos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vem o espelhamento do ponto nos quadrantes.
- Na SG6 a tela vai em blocos, com asa, cartões e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/butterfly.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `butterfly.wav` / `butterfly.cas` | `butterfly-basic.wav` / `butterfly-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `butterfly-mono.wav` / `butterfly-mono.cas` | `butterfly-mono-basic.wav` / `butterfly-mono-basic.cas` |
| SG6 em blocos | `butterfly-sg6.wav` / `butterfly-sg6.cas` | `butterfly-sg6-basic.wav` / `butterfly-sg6-basic.cas` |

Na CG6, fundo azul com asas e cartões amarelos e os
pontos em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (asa,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `butterfly` | `$2F55` |
| `butterfly-basic` | `$3133` |
| `butterfly-mono` | `$2F78` |
| `butterfly-mono-basic` | `$3156` |
| `butterfly-sg6` | `$3081` |
| `butterfly-sg6-basic` | `$325F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê asa esquerda, pontos, espelho, cópia, cartões e
  cursor da memória e confere que o espelho confere com
  a asa (fileiras invertidas), que os quatro padrões são
  distintos e que a contagem de pontos bate — movimentos
  do cursor nas quatro direções, Q inerte no teclado,
  cota de 6 acertos pelo teclado com vida extra na
  metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
