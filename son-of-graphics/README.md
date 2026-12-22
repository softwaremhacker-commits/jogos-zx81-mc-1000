# Son of Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 397 da frente ZX 81 - MC 1000. O capítulo de
gráficos pede um ponto exato — PLOT, UNPLOT, PRINT AT,
moldura, diagonal, furo do queijo ou dedo na tela — e o
jogador mira o cursor na grade antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tinsmith
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Son of Graphics**, capítulo 23 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **77–81**;
- o corpo da edição confere a mecânica: cada bloco
  gráfico é feito de quatro pixels; **PLOT X,Y** acende
  um pixel em qualquer ponto da tela (X de 0 a 63, Y de
  0 a 43, com Y para cima) e **UNPLOT** apaga; PLOT em
  laço desenha linhas — a moldura da tela, as verticais
  do exercício e as diagonais; blocos inteiros podem ser
  apagados aos poucos pelo método do “queijo azul
  dinamarquês”, com UNPLOT em pontos ao acaso; **PRINT
  AT linha,coluna** (linha 0 no topo a 21, coluna 0 a
  31) imprime em qualquer posição, com o jogo de
  demonstração de pôr o dedo nos pontos pedidos; e
  **COPY** manda a tela para a impressora ZX.

Anti-duplicado: slug `son-of-graphics`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres. Candidatos
do mesmo livro já convertidos e descartados: *Strictly
Functional*, *Magic Roundabout*, *A Chancy Business*,
*Change Speed, Stop and Pause* e os 14 programas do
Apêndice 3. As irmãs da 397 reivindicam em paralelo
outros títulos (`very-logical`, `vital-variables` e
`what-a-memory` já renomeadas), sem colisão com este. A
pasta reservada `cogitado-tinsmith-rat/` foi renomeada
para `son-of-graphics/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pontos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo: **PLOT X,Y** (Y sobe da base), **UNPLOT X,Y**,
  **PRINT AT L,C** (L desce do topo), **moldura** (canto
  ou borda), **diagonal** (só o X é pedido), **queijo
  azul** (tapar o furo) e **põe o dedo** (PRINT AT). A
  tela mostra o tema, as coordenadas pedidas e uma dica
  curta, sobre a grade emoldurada de 16×10.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  pela grade; **M** (ou fogo) plota. Ponto exato acerta e
  fica marcado na grade; erro ou tempo esgotado custa uma
  vida e mostra as coordenadas certas.
- **Nível:** fácil dá 20 s por rodada e mostra o fantasma
  verde do alvo; normal dá 15 s, sem fantasma; difícil
  dá 10 s e some com os pontos-guia da grade.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas moldura
  e diagonal. **Cota:** 6 pontos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina PLOT/UNPLOT/PRINT AT com
  programas de demonstração; virou partida solo curta:
  grade de 16×10 como escala da tela de 64×44 pixels do
  ZX81, 7 temas em ciclo tirados do capítulo (PLOT,
  UNPLOT, PRINT AT, moldura, diagonal, queijo azul e o
  jogo do dedo), coordenadas sorteadas por rodada, com
  Y para cima no PLOT/UNPLOT e linha para baixo no
  PRINT AT, como no original. Níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; na tela, `AT` abrevia PRINT AT e a vírgula das
  coordenadas sai como espaço na fonte 3×5 do conjunto.

## Versões e fitas

O mesmo fonte C (`src/son-of-graphics.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `son-of-graphics.wav` / `son-of-graphics.cas` | `son-of-graphics-basic.wav` / `son-of-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `son-of-graphics-mono.wav` / `son-of-graphics-mono.cas` | `son-of-graphics-mono-basic.wav` / `son-of-graphics-mono-basic.cas` |
| SG6 em blocos | `son-of-graphics-sg6.wav` / `son-of-graphics-sg6.cas` | `son-of-graphics-sg6-basic.wav` / `son-of-graphics-sg6-basic.cas` |

Na CG6, fundo azul, grade e textos amarelos, cursor e
destaques vermelhos e fantasma do alvo verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tema,
  grade, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `son-of-graphics` | `$2E83` |
| `son-of-graphics-basic` | `$3061` |
| `son-of-graphics-mono` | `$2EA6` |
| `son-of-graphics-mono-basic` | `$3084` |
| `son-of-graphics-sg6` | `$2F7B` |
| `son-of-graphics-sg6-basic` | `$3159` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e coordenadas do alvo, confere a coerência das
  coordenadas exibidas com o tema (Y invertido no PLOT,
  L/C no PRINT AT, diagonal e borda), move o cursor nos
  quatro sentidos, plota o ponto certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
