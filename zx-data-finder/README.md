# The ZX Data-Finder — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 559 da frente ZX 81 - MC 1000. A busca por
palavra no arquivo vira jogo: o topo pede uma palavra e
quatro fichas trazem cabeçalhos parecidos — ache a ficha
com a palavra exata antes que a ficha extraviada roube
seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Grantspassmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente,
ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **The ZX Data-Finder**, programa de tratamento de
  dados de **Thomas B. Woods** (listagem, **8K ROM,
  16K RAM**, US$ 9,95), resenhado na revista ***SYNC***
  vol. **3** nº **1**, **janeiro/fevereiro de 1983**,
  **p. 98**;
- o corpo da resenha confere a mecânica: arquivos de
  nomes e endereços, catálogos de estoque, clientes,
  gráficos, descrições de produtos, estatística, agenda
  de compromissos, fichas de pessoal e coleções com
  referências cruzadas; arquivos criados pelo nome (o
  mesmo nome estende o arquivo e permite referência
  cruzada), funções ADD/EDIT com cursor piscante e
  DATA-SEARCH/DISPLAY com **busca por título** (todos
  os arquivos de mesmo título) e **busca por palavra**
  (localiza arquivos que contêm a palavra, símbolo ou
  frase pedida), com índice de cabeçalhos.

Anti-duplicado: slug `zx-data-finder`, título, variantes
`datafinder`/`data finder`/`fichario` e a fonte
revista+edição+página foram conferidos no catálogo
(`CATALOGO-ZX81.md`), em `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da 559 e variantes
de grafia com e sem hífen — livres. A pasta reservada
`cogitado-grantspassmen-apprentice-rat/` foi renomeada
para `zx-data-finder/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
resenha, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fichas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra no topo a **palavra procurada**
  (`BUSCA CLIENTE`) sobre o arquivo de quatro gavetas,
  com a lupa varrendo o topo. Embaixo, **quatro fichas**
  trazem cabeçalhos: um é a palavra exata e três são
  vizinhos parecidos. **O/P** e **A/Z** movem o cursor
  entre as fichas e **M** (ou fogo) confirma. No joystick
  1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** cabeçalhos bem distintos, 30 s por
  busca (NOMES, ESTOQUE, CLIENTE, AGENDA, GRAFICO,
  COLECAO). **Normal:** vizinhos parecidos, 25 s (MORADA,
  PRODUTO, PESSOAL, RECEITA, ARQUIVO, FICHAS).
  **Difícil:** quase iguais — plural, verbo e vizinhas —,
  20 s (AGENDA/AGENDAS/AGENDAR/AGENTE e afins).
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa (“ERA …”).
- A **ficha extraviada** cruza o topo de tempos em tempos
  (aviso “FICHA SOME!”); se atravessar antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 fichas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fichas/cota e vidas, a palavra
  procurada e o tempo (`TEMPO 25 F 2`).

## Adaptações declaradas

- O original é um programa de dados, não um jogo: a busca
  por palavra vira a mecânica de achar, entre quatro
  cabeçalhos, a ficha com a palavra exata pedida. Do
  original vêm os usos (nomes, estoque, clientes, agenda,
  coleções), a busca por palavra/título e o índice de
  cabeçalhos.
- Palavras e cabeçalhos vizinhos são próprios (6 buscas
  por nível, 18 no total, cada uma com três vizinhos). A
  ficha extraviada que rouba tempo, o relógio por busca,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/zx-data-finder.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-data-finder.wav` / `zx-data-finder.cas` | `zx-data-finder-basic.wav` / `zx-data-finder-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-data-finder-mono.wav` / `zx-data-finder-mono.cas` | `zx-data-finder-mono-basic.wav` / `zx-data-finder-mono-basic.cas` |
| SG6 em blocos | `zx-data-finder-sg6.wav` / `zx-data-finder-sg6.cas` | `zx-data-finder-sg6-basic.wav` / `zx-data-finder-sg6-basic.cas` |

Na CG6, fundo azul, arquivo e fichas amarelos, abas e
cursor vermelhos, base e linhas verdes. Na RG6, arquivo
preto sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
as fichas em fonte de blocos 3×5.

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
| `zx-data-finder` | `$341B` |
| `zx-data-finder-basic` | `$35F9` |
| `zx-data-finder-mono` | `$33AA` |
| `zx-data-finder-mono-basic` | `$3588` |
| `zx-data-finder-sg6` | `$33AE` |
| `zx-data-finder-sg6-basic` | `$358C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/ficha certa, espera a ficha extraviada cruzar e
  roubar tempo, acerta e erra de propósito, fecha a cota
  de 6 fichas pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
