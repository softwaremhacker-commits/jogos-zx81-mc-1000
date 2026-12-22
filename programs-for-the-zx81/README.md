# Programs for the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 404 da frente ZX 81 - MC 1000. Ache o
número: o jogador lê a pista curta da lista de
programas do livro e escolhe a resposta certa —
total de programas, quantos pedem 16K ou cabem em
1K, barras do gráfico, anos de vendas, fim do
quadrado de múltiplos e página do primeiro
programa — entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Captains Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Programs for the ZX81**, Appendix 3 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **121–147**;
- o corpo da edição confere a mecânica: a lista de
  14 programas do apêndice — em 1K, Random
  Rectangles, Square Spiral, Random Bar Chart,
  Sales Chart, Moving Average, Multiples, Finding
  Factors of Numbers, Number Base Conversion,
  Drawing Pictures, Cows and Bulls, Electronic
  Dice e Reaction Timer; em 16K, Drawing Pictures
  9a guardado em array, Black Box e Telephone
  List. As notas de cada programa trazem os
  valores usados: 50 barras e a média no Random
  Bar Chart, vendas de porcas e parafusos em 5
  anos no Sales Chart, quadrado de 0 a 99 com os
  múltiplos em inverso no Multiples e o primeiro
  programa na página 122.

Anti-duplicado: slug `programs-for-the-zx81`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. Candidato descartado:
Random Barchart, já convertido como Random Bar
Chart (programa 3 do mesmo apêndice). As irmãs da
404 reivindicaram em paralelo
`sample-answers-to-exercises` e
`zx81-basic-in-8k-rom`, sem colisão com este. A
pasta reservada `cogitado-captains-apprentice-rat/`
foi renomeada para `programs-for-the-zx81/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** da lista,
  em ciclo, com a pergunta no topo e a listagem de
  4 linhas (10–40): **total** (programas da lista),
  **16K** (quantos pedem o pacote), **1K** (quantos
  cabem), **barras** (do gráfico aleatório), **anos**
  (de vendas), **quadrado** (último número dos
  múltiplos) e **página** (do primeiro programa).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas barras e quadrado. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice do livro é uma lista de programas para
  digitar; virou partida solo curta: escolher a
  resposta entre 4 cartões, 7 temas girando, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm os programas
  e os valores: 14 programas, 3 de 16K (9a, Black
  Box e Telephone List), 12 de 1K, 50 barras, 5
  anos de vendas, quadrado até 99 e primeiro
  programa na página 122. As linhas de pista são
  novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/programs-for-the-zx81.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `programs-for-the-zx81.wav` / `programs-for-the-zx81.cas` | `programs-for-the-zx81-basic.wav` / `programs-for-the-zx81-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `programs-for-the-zx81-mono.wav` / `programs-for-the-zx81-mono.cas` | `programs-for-the-zx81-mono-basic.wav` / `programs-for-the-zx81-mono-basic.cas` |
| SG6 em blocos | `programs-for-the-zx81-sg6.wav` / `programs-for-the-zx81-sg6.cas` | `programs-for-the-zx81-sg6-basic.wav` / `programs-for-the-zx81-sg6-basic.cas` |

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
| `programs-for-the-zx81` | `$3266` |
| `programs-for-the-zx81-basic` | `$3444` |
| `programs-for-the-zx81-mono` | `$3289` |
| `programs-for-the-zx81-mono-basic` | `$3467` |
| `programs-for-the-zx81-sg6` | `$340A` |
| `programs-for-the-zx81-sg6-basic` | `$35E8` |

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
