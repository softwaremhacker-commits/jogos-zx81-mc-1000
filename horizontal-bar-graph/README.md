# Horizontal Bar Graph — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 550 da frente ZX 81 - MC 1000. Gráfico de barras
horizontais: quatro barras deitadas, **A**, **B**, **C** e **D**,
com valores distintos e segmentos de 1 unidade para contar. A
pergunta no topo pede a **maior barra**, a **menor barra** ou a
barra que **vale N** — e o lápis encosta no cartão da letra certa.

## Origem e troca declarada

O cogitado da sequência era **Tualatinmen Apprentice Rat**, sem
edição ZX81/TS1000 confirmada nas buscas. Pela regra da frente, foi
convertido um type-in ZX81/TS1000 confirmado ainda não convertido,
com a troca declarada aqui e no cabeçalho do fonte:

- **Horizontal Bar Graph**, type-in ZX81/TS1000 da coluna
  *Just for Fun* da revista **SYNC**, vol. 3, nº 4,
  **junho/julho de 1983**, páginas **85 e 116–118** da coluna
  (com Isosceles Triangle, Mandalas e Name Program), conforme o
  índice da edição no Timex/Sinclair Computers. Os autores da
  coluna são Michael Schultz, Randy Adams e Jody Koenig, sem
  separação de autor e página de cada programa no índice — por
  isso a fonte é citada pela coluna e suas páginas, sem atribuir
  autor específico a este programa. Não é Spectrum nem ZX80.
- Anti-duplicado rigoroso de título, slug e variantes com/sem
  hífen (`horizontal-bar-graph`, `horizontalbargraph` e
  `horizontal bar graph` livres) e de fonte+edição+páginas no
  `CATALOGO-ZX81.md`, no `repo/` e em todas as `sequencia-*/`.
  *Bar Chart* (ZX Computing, 1984) e *Random Bar Chart* (ZX81
  BASIC Book, 1982) são outros programas, já convertidos; a única
  menção ao título é como vizinho de coluna no README do
  Mandalas.
- A pasta reservada `cogitado-tualatinmen-apprentice-rat/` foi
  renomeada para `horizontal-bar-graph/` só depois de confirmar o
  destino livre, sem colisão com as pastas paralelas da sequência
  (Wilsonvillemen, Sherwoodmen e Kingcitymen).
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir do título, com as adaptações abaixo.

## Como jogar

- Arena de 20x10: o gráfico ocupa a parte de cima, com eixo e
  marcas a cada 6 unidades; os 4 cartões de letra ficam na fileira
  de baixo. O lápis desce até o cartão da letra pedida (ex.:
  barras A=12, B=9, C=2, D=6 e pergunta "MAIOR BARRA ?" — o cartão
  é o **A**). Acerto vale **100 + tempo restante**. Chegue ao
  cartão por cima: atravessar a fileira dos cartões encosta nos
  vizinhos.
- **O/P/A/Z** move o lápis; **M** pede a dica "CONTE OS BLOCOS!"
  por **-30 pontos**, uma vez por rodada. No joystick 1: direções
  movem e o fogo pede a dica. Quem começa escolhe o controle, sem
  misturar; **Q é inerte no teclado** (é o "baixo" do joystick 1).
- Cartão errado ou tempo esgotado custa uma vida. São 3 vidas.
- **A** no título: nível fácil/normal/difícil — tempo por rodada
  de 90/60/40 e valores das barras até 12/18/24, com diferença
  mínima entre barras de 3/2/1; no difícil uma borracha persegue
  o lápis e o toque custa uma vida.
- **B** no título: cota de **8 ou 12 acertos**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

Do original constam título, coluna, edição, páginas e máquina no
índice da revista. Nesta conversão o gráfico jogável de 4 barras
A–D com valores distintos, as três perguntas (maior/menor/vale N),
os cartões de letra, o lápis, o tempo por rodada, a dica paga, a
borracha do difícil, a cota de 8/12 acertos, os níveis, vidas,
pontos e bônus são adaptações declaradas do conjunto. Desenho,
fonte 3x5 e sons são próprios do conjunto MC-1000.

## Versões e fitas

Mesmo fonte C (`src/horizontal-bar-graph.c`), três versões, cada
uma com build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `horizontal-bar-graph` | `horizontal-bar-graph-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `horizontal-bar-graph-mono` | `horizontal-bar-graph-mono-basic` |
| SG6 em blocos (`-DSG6`) | `horizontal-bar-graph-sg6` | `horizontal-bar-graph-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
  via AY-3-8910 com registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando algo muda
  (lápis, barras, cartões, borracha); placar e linhas de
  informação só quando o conteúdo muda. Na SG6 o placar também é
  em blocos e as letras dos cartões são desenhadas em fonte 3x5 de
  elementos para ficarem legíveis.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$3368`, CG6 BASIC `$3546`, RG6 gaming `$3389`,
  RG6 BASIC `$3567`, SG6 gaming `$3332`, SG6 BASIC `$3510`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o gráfico
(conferindo barras distintas, cartões A–D e resposta coerente com
a pergunta), encosta no cartão certo até cumprir a cota, pede a
dica, joga pelo joystick, testa a derrota encostando nos cartões
errados até zerar as vidas, pausa ENTER/R/T, Q inerte, vida extra
na metade e bônus:

- CG6: **86/86**
- RG6: **87/87** (checagem extra preto sobre branco)
- SG6: **86/86**

## Ressalvas

- SG6 é tela cheia em blocos; placar e textos são em blocos 3x3,
  legíveis mas grosseiros, como no restante do conjunto.
- Teste em emulador Z80 genérico (smoke) e previews; carga de fita,
  cores exatas, ritmo e leitura de teclado no MAME4droid/hardware
  real ficam para a conferência do Marcelo.
- As fitas usam `-Cz--fast`; em hardware real, se a carga falhar,
  usar a reserva BASIC ou regravar em velocidade normal.
- Pasta final com 40 itens, sem `__pycache__`.
