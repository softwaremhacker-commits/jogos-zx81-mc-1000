# Draw — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 281 da frente ZX 81 - MC 1000. O desenho aparece
na folha para memorizar e some: pinte célula a célula, com
tinta contada, antes que o vento roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Donkey and the
Lapdog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula; a mesma
fábula já entrou na frente com outro título, “The Ass and
the Lapdog”, substituída por Homeward Bound em sequência
anterior. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **Draw**, type-in para **ZX81** em ***Home Computing
  Weekly*** nº **4**, **29 de março a 4 de abril de 1983**,
  **pp. 26–27** (autor não registrado no índice de type-ins
  da revista);
- o índice da edição lista a abertura das pp. 26–27 na seção
  ZX81, junto de Widgets, Sub Hunt, Vortex e Alien — todos
  ZX81, conferido no corpo/índice da edição, não só no
  sumário.

Anti-duplicado: slug `draw`, título e fonte revista+edição+
página foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia com
e sem hífen — livres. O Vortex da mesma página já foi
convertido de outra fonte e não foi repetido. Candidatos
descartados: Pro-Printout (é nome de seção da Sinclair
Programs, não programa) e Photo Fit, Penguin, Web Runner e
Emily's Tantrum (o corpo da edição de novembro/1984 prova
que são de Spectrum, não ZX81). A pasta reservada
`the-donkey-and-the-lapdog/` foi renomeada para `draw/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: não foi
localizada descrição detalhada do original além do título e
do índice, então a mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 desenhos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra um **desenho-alvo** numa folha de 14×8
  por alguns segundos (“MEMORIZE!”) e depois libera o
  **pincel**: **O/P** e **A/Z** movem, **M** pinta ou apaga
  a célula. No joystick 1, as direções movem e o fogo pinta
  ou apaga; segurar o fogo entrega a folha.
- Pintar a célula errada é **borrão**: custa 5 pontos, mas dá
  para apagar e a tinta volta. A **tinta é limitada**: no
  fácil sobram 6 células, no normal 3 e no difícil é
  exatamente o desenho, sem folga.
- Completar o desenho exato entrega sozinho. **S** entrega a
  folha a qualquer hora — se estiver errada, custa uma vida.
  Deixar o tempo acabar também custa uma vida.
- **Nível fácil:** os pontos-guia do alvo continuam visíveis
  e são 40 s por desenho. **Normal:** alvo escondido depois
  de memorizar, 35 s. **Difícil:** alvo escondido, sem folga
  de tinta, 30 s.
- O **vento** cruza o topo de tempos em tempos (aviso “VENTO
  VEM!”); se chegar ao fim da folha, rouba **5 s** do
  relógio.
- Desenho certo vale **50 + 25 por nível + segundos
  restantes**. **Cota:** 6 desenhos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas, o nome do
  desenho e o tempo com a tinta (`TEMPO 40 TIN 20`).

## Adaptações declaradas

- O utilitário de desenho do type-in vira jogo de memória:
  alvo mostrado e escondido, pincel célula a célula, tinta
  limitada, borrão, entrega com S (ou fogo segurado), vento
  que rouba tempo, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Os 18 desenhos são próprios, em pt-BR sem acentos (6 por
  nível: CASA, BARCO, FLOR, PEIXE, SOL, ARVORE; CASTELO,
  FOGUETE, BORBOLETA, CHAVE, TREM, VIOLAO; ROBO, CORUJA,
  FAROL, NAVIO, GUITARRA, DRAGAO).
- Controles do MC-1000 (O/P/A/Z, M, S ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/draw.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `draw.wav` / `draw.cas` | `draw-basic.wav` / `draw-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `draw-mono.wav` / `draw-mono.cas` | `draw-mono-basic.wav` / `draw-mono-basic.cas` |
| SG6 em blocos | `draw-sg6.wav` / `draw-sg6.cas` | `draw-sg6-basic.wav` / `draw-sg6-basic.cas` |

Na CG6, folha azul, tinta e moldura amarelas, guia e cursor
vermelhos, mesa verde. Na RG6, desenho preto sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `draw` | `$3AA1` |
| `draw-basic` | `$3C7F` |
| `draw-mono` | `$3A60` |
| `draw-mono-basic` | `$3C3E` |
| `draw-sg6` | `$3A26` |
| `draw-sg6-basic` | `$3C04` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as
  células-guia do alvo na fase de memorizar, espera o vento
  cruzar e roubar tempo, faz borrão e apaga, pinta e fecha a
  cota de 6 desenhos pelo teclado, entrega errado com S,
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1 com fogo segurado:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
