# Graphics Ride Again! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 398 da frente ZX 81 - MC 1000. O capítulo de
gráficos em movimento anda sozinho pela grade — luz
piscante, bola quicando, satélite em órbita, flecha,
tartaruga ou módulo lunar — e o jogador persegue o
desenho com o cursor e o pega antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Millwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Graphics Ride Again!**, capítulo 28 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **99–103**;
- o corpo da edição confere a mecânica: o capítulo trata
  de gráficos em movimento, rodando em modo SLOW no
  ZX81 (quem tem ZX80 pula para o capítulo seguinte);
  luzes piscantes fazem a palavra RIGHT em vídeo inverso
  piscar, desacelerada com PAUSE ou laços vazios; a bola
  quica entre chão e teto invertendo o sinal de VV e, em
  duas dimensões, dentro de um retângulo, invertendo HH
  e VV nas paredes; o satélite entra em órbita de uma
  estrela com PLOT/UNPLOT e SIN/COS, com raio escolhido;
  a flecha darda pela tela com TAB e espaços que apagam
  o rastro; cinco tartarugas correm avançando por dado;
  e os exercícios pedem um flasher WINNER, uma bola de
  borracha de quiques cada vez menores e um módulo lunar
  descendo desacelerando até a superfície.

Anti-duplicado: slug `graphics-ride-again`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres
(`son-of-graphics`, `moving-graphics`,
`space-age-graphics`, `coding-graphics`,
`turtle-graphics` e `graphics-toolkit` são outros
títulos já convertidos). As irmãs da 398 reivindicam em
paralelo outros títulos (`debugging-your-programs`,
`playing-with-strings` e `decision-maker-mark-ii` já
renomeadas), sem colisão com este. A pasta reservada
`cogitado-millwright-rat/` foi renomeada para
`graphics-ride-again/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 desenhos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo: **luz piscante** (salta para outra casa),
  **bola quica** (entre chão e teto), **bola 2D** (quica
  nas paredes do retângulo), **satélite** (órbita em
  volta da estrela), **flecha** (darda rápido pela
  linha), **tartaruga** (corrida lenta) e **módulo
  lunar** (desce cada vez mais devagar). A tela mostra o
  tema, a casa atual do desenho e uma dica curta, sobre
  a grade emoldurada de 16×10.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  pela grade; **M** (ou fogo) pega — só acerta com o
  cursor em cima do desenho, que fica marcado na grade.
  Pegar no vazio ou deixar o tempo acabar custa uma vida
  e mostra onde o desenho estava.
- **Nível:** fácil dá 25 s por rodada e o desenho anda
  devagar; normal dá 20 s; difícil dá 15 s, o desenho
  anda rápido e somem os pontos-guia da grade.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas satélite
  e tartaruga. **Cota:** 6 desenhos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T24 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina gráficos em movimento com
  programas de demonstração; virou partida solo curta:
  grade de 16×10, 7 temas em ciclo tirados do capítulo
  (luz piscante, bola vertical, bola 2D, satélite,
  flecha, tartaruga e módulo lunar do exercício), o
  desenho andando sozinho pela regra de cada tema e o
  jogador pegando com o cursor. Níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; a vírgula das coordenadas sai como espaço na
  fonte 3×5 do conjunto.

## Versões e fitas

O mesmo fonte C (`src/graphics-ride-again.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `graphics-ride-again.wav` / `graphics-ride-again.cas` | `graphics-ride-again-basic.wav` / `graphics-ride-again-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `graphics-ride-again-mono.wav` / `graphics-ride-again-mono.cas` | `graphics-ride-again-mono-basic.wav` / `graphics-ride-again-mono-basic.cas` |
| SG6 em blocos | `graphics-ride-again-sg6.wav` / `graphics-ride-again-sg6.cas` | `graphics-ride-again-sg6-basic.wav` / `graphics-ride-again-sg6-basic.cas` |

Na CG6, fundo azul, grade e textos amarelos, desenho e
destaques vermelhos e cursor verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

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
| `graphics-ride-again` | `$306E` |
| `graphics-ride-again-basic` | `$324C` |
| `graphics-ride-again-mono` | `$3091` |
| `graphics-ride-again-mono-basic` | `$326F` |
| `graphics-ride-again-sg6` | `$3162` |
| `graphics-ride-again-sg6-basic` | `$3340` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê tema e casa do desenho, confere a coerência da casa
  exibida com o tema (órbita do satélite nas oito casas
  do círculo), persegue o desenho em movimento, move o
  cursor nos quatro sentidos, pega até fechar a cota de
  6 pelo teclado e um acerto pelo joystick 1, além de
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
