# The Hardware — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 402 da frente ZX 81 - MC 1000. Monte o
ZX81: o jogador lê a listagem curta e escolhe a
peça certa — as três peças vitais, a tecla Y do
`RETURN`, os pares 0/O e 1/I, as keywords do
`SHIFT`, as funções, os gráficos e o `EDIT` —
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Plumbers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **The Hardware**, capítulo 4 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **9–11**;
- o corpo da edição confere a mecânica: as três
  peças vitais são o ZX81, sua fonte e uma TV UHF
  (canal cerca de 36, cursor K ao ligar); o teclado
  traz as keywords em branco acima da tecla (a
  tecla Y põe `RETURN` e o cursor vira L); letras
  e números, com 0 sem confundir com O e 1 sem
  confundir com I; `SHIFT` vermelho no topo da
  tecla, com cinco keywords (`STOP`, `LPRINT`,
  `SLOW`, `FAST`, `LLIST`); funções com cursor F,
  qualquer letra menos V; gráficos com `GRAPHICS`
  (`SHIFT 9`), cursor G, inversos e o bloco de 20
  teclas à esquerda; `EDIT` (`SHIFT 1`) limpa a
  tela e desligar perde todos os programas.

Anti-duplicado: slug `the-hardware`, título e fonte
livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes sem hífen, com espaço e tudo
junto — livres. As irmãs da 402 reivindicaram em
paralelo `talking-to-computers` e
`your-first-program`; um primeiro substituto
cogitado por este item, `round-and-round-just-ten-
times`, colidiu com a reivindicação de outra irmã
e foi abandonado em favor deste, sem colisão. A
pasta reservada `cogitado-plumbers-apprentice-rat/`
foi renomeada e, após a colisão, a conversão seguiu
na pasta nova `the-hardware/`, criada só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 peças),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  capítulo, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **três peças**
  (ZX81, fonte e TV UHF), **tecla Y RETURN**
  (letras da keyword), **zero e um** (pares que
  confundem), **SHIFT vermelho** (keywords do
  `SHIFT`), **funções** (letras que servem, menos
  o V), **gráficos** (teclas do bloco à esquerda)
  e **EDIT limpa** (o que sobra ao desligar).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas SHIFT e gráficos. **Cota:** 6 peças
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, peças/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a montar e usar o
  hardware do ZX81; virou partida solo curta:
  escolher a peça entre 4 cartões, 7 temas
  girando, níveis, tempo, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente. Do
  original vêm as três peças e o canal 36, a tecla
  Y/`RETURN`, os pares 0/O e 1/I, as cinco keywords
  do `SHIFT`, as funções menos o V, o bloco de 20
  teclas gráficas e o `EDIT`/`SHIFT 1`. As linhas
  de exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/the-hardware.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-hardware.wav` / `the-hardware.cas` | `the-hardware-basic.wav` / `the-hardware-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-hardware-mono.wav` / `the-hardware-mono.cas` | `the-hardware-mono-basic.wav` / `the-hardware-mono-basic.cas` |
| SG6 em blocos | `the-hardware-sg6.wav` / `the-hardware-sg6.cas` | `the-hardware-sg6-basic.wav` / `the-hardware-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, listagem, cartões, placar) são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-hardware` | `$3239` |
| `the-hardware-basic` | `$3417` |
| `the-hardware-mono` | `$325C` |
| `the-hardware-mono-basic` | `$343A` |
| `the-hardware-sg6` | `$33DD` |
| `the-hardware-sg6-basic` | `$35BB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2 nos
  quatro sentidos, confirma a resposta certa até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
