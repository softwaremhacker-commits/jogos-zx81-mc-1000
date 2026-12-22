# File Card — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 343 da frente ZX 81 - MC 1000. O fichário está
sobre a mesa, o carimbo anda por cima dele e o vento cruza de
tempos em tempos espalhando fichas e roubando seu tempo: uma
ficha nova chega com um item e você a arquiva na seção certa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **File Card**, type-in ZX81 doméstico de **Jim Enness**;
- publicado na ***ZX Computing*** nº **5**, **fevereiro/março
  de 1983**, pp. **20–23**;
- o corpo da edição foi conferido: fichário eletrônico com
  seções nomeadas, fichas com entradas, busca por seção,
  listagem e ordenação alfabética, com até 10K de dados em
  fichas no ZX81 — é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `file-card`, título e fonte (revista,
edição e páginas) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`cogitado-bear-wolf/` foi renomeada para `file-card/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fichas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra o **fichário** (armário com gavetas,
  puxadores e etiquetas), a pilha de fichas à esquerda, a
  gaveta aberta à direita, o **carimbo** andando por cima e
  **quatro gavetas de seção** embaixo: uma certa e três
  erradas. As linhas de cima dizem `FICHA NOVA` e o item —
  por exemplo `ENGRENAGEM`, que vai para `PECAS`. **O/P** e
  **A/Z** movem o cursor entre as seções e **M** (ou fogo)
  arquiva. No joystick 1, as direções e o fogo fazem o mesmo.
- São 32 itens em 8 seções: MUSICA, LIVROS, PECAS, COMIDA,
  ESPORTE, JARDIM, VIAGEM e ESCOLA.
- **Nível fácil:** só as 4 primeiras seções, 30 s por ficha.
  **Normal:** as 8 seções, 25 s. **Difícil:** a ficha vem
  **borrada**, com as vogais apagadas (`FICHA BORRADA`,
  `-NGR-N-G-M`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  seção certa (“ERA …”).
- O **vento** cruza o topo de tempos em tempos (aviso “VENTO
  VEM!”); se a ficha voadora chegar ao outro lado antes da
  sua resposta, rouba **5 s** do relógio.
- **Cota:** 6 fichas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e o arquivo fica em dia.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, fichas/cota, vidas e o tempo
  restante (`0 0/6 V3 T14`).

## Adaptações declaradas

- Do original vêm a ideia do fichário com seções e fichas e
  a busca/arquivamento por seção; aqui isso vira jogo: o
  item (32 nomes em pt-BR sem acentos, 4 por seção) é
  sorteado, e o jogador escolhe a seção entre quatro
  gavetas, com as erradas sorteadas das demais seções.
- A ficha borrada do difícil, o vento que rouba tempo, o
  relógio por ficha, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/file-card.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `file-card.wav` / `file-card.cas` | `file-card-basic.wav` / `file-card-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `file-card-mono.wav` / `file-card-mono.cas` | `file-card-mono-basic.wav` / `file-card-mono-basic.cas` |
| SG6 em blocos | `file-card-sg6.wav` / `file-card-sg6.cas` | `file-card-sg6-basic.wav` / `file-card-sg6-basic.cas` |

Na CG6, mesa azul, armário do fichário verde, gavetas e
fichas amarelas, divisórias azuis, puxadores, ficha nova e
cursor vermelhos. Na RG6, fichário preto com gavetas brancas
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e as seções
em fonte de blocos 3×5.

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
| `file-card` | `$376C` |
| `file-card-basic` | `$394A` |
| `file-card-mono` | `$370A` |
| `file-card-mono-basic` | `$38E8` |
| `file-card-sg6` | `$366C` |
| `file-card-sg6-basic` | `$384A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/gaveta certa, espera o vento cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 fichas pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
