# Read and Restore — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 281 da frente ZX 81 - MC 1000. A listagem está na
tela, a cabeça de leitura anda sobre a linha DATA e você lê
os valores na ordem — mas o inseto RESTORE cruza o topo para
reiniciar o ponteiro e roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dolphins, the
Whales and the Sprat”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Read and Restore**, de **David P Nowotnik**, type-in
  **ZX81**;
- em ***Home Computing Weekly*** nº **17**, **28 de junho a
  4 de julho de 1983**, pp. **14-15**;
- o corpo da edição confere o tema: a ROM de 8K do ZX81
  omitiu os comandos **READ**, **DATA** e **RESTORE** do
  projeto original, e a rotina do artigo os acrescenta de
  volta, com 128 bytes de código máquina guardados numa
  linha REM — o READ procura a linha DATA e lê os valores
  em sequência, e o RESTORE volta o ponteiro ao primeiro
  valor.

Anti-duplicado: slug `read-and-restore`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados: **Etch** e **Draw**, da
mesma revista, são programas de desenho já cobertos por
**Etch-a-Sketch** e **Quick Draw**; **Pro-Printout**
(Sinclair Programs, outubro de 1984, p. 12 no sumário) não
teve o corpo ZX81 confirmado no texto digitalizado da
edição, e ficou fora por prudência. A pasta reservada
`the-dolphins-the-whales-and-the-sprat/` foi renomeada para
`read-and-restore/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 linhas DATA), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada é uma **linha DATA de 5 valores**, mostrada no
  topo e como caixas na listagem, com a linha REM à esquerda
  e a **cabeça de leitura** sobre a caixa da vez. **READ** lê
  o próximo valor: escolha entre **quatro cartões numéricos**
  o valor certo, na ordem. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** valores de 1 a 9, ponteiro marcado na
  caixa da vez, 60 s por linha. **Normal:** valores de dois
  dígitos (10–49), sem marca do ponteiro, 45 s. **Difícil:**
  valores 10–99 e a linha DATA **some após 5 s** — é
  memorizar a sequência —, 35 s.
- Cada READ certo vale **10 pontos**; fechar a linha vale
  **50 + 25 por nível + segundos restantes**. Errar ou deixar
  o tempo acabar custa uma vida, mostra o valor certo (“ERA
  … RESTORE!”) e **reinicia o ponteiro** no primeiro valor
  da mesma linha.
- O **inseto RESTORE** cruza o topo de tempos em tempos
  (aviso “RESTORE VEM!”); se chegar ao fim antes de você
  fechar a linha, faz RESTORE — ponteiro de volta ao início
  — e rouba **5 s** do relógio.
- **Cota:** 6 linhas DATA lidas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, linhas/cota e vidas, a linha DATA
  e o tempo com o progresso de leitura (`TEMPO 38 R2/5`).

## Adaptações declaradas

- Do original vêm o conceito e a semântica: READ lê os
  valores da linha DATA em sequência, RESTORE volta o
  ponteiro ao primeiro valor e o código mora numa linha REM
  (a da esquerda da cena). O artigo é um utilitário de
  programação; virar jogo — cartões numéricos, cabeça de
  leitura, inseto RESTORE que rouba tempo, relógio por
  linha, pontos, vidas, cota e bônus — é adaptação declarada
  do padrão da frente, como nas demais conversões de
  utilitários.
- Os valores das linhas DATA são sorteados a cada rodada; os
  cartões errados são vizinhos distintos do valor certo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/read-and-restore.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `read-and-restore.wav` / `read-and-restore.cas` | `read-and-restore-basic.wav` / `read-and-restore-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `read-and-restore-mono.wav` / `read-and-restore-mono.cas` | `read-and-restore-mono-basic.wav` / `read-and-restore-mono-basic.cas` |
| SG6 em blocos | `read-and-restore-sg6.wav` / `read-and-restore-sg6.cas` | `read-and-restore-sg6-basic.wav` / `read-and-restore-sg6-basic.cas` |

Na CG6, listagem azul, valores e cartões amarelos, caixas já
lidas verdes, inseto RESTORE e cursor vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e os cartões em fonte de blocos 3×5.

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
| `read-and-restore` | `$35D6` |
| `read-and-restore-basic` | `$37B4` |
| `read-and-restore-mono` | `$3565` |
| `read-and-restore-mono-basic` | `$3743` |
| `read-and-restore-sg6` | `$3569` |
| `read-and-restore-sg6-basic` | `$3747` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o inseto RESTORE cruzar e
  roubar tempo, lê linhas DATA inteiras (5 READs por linha,
  insistindo se o RESTORE reiniciar o ponteiro), erra de
  propósito, fecha a cota de 6 linhas pelo teclado, deixa o
  tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
