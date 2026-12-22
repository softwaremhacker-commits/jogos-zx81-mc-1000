# Ferry — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 315 da frente ZX 81 - MC 1000. Pilote a balsa do
rio: desça vazia aos três cais da margem de baixo, pegue uma
carga, suba desviando das rochas e entregue no porto da
margem de cima — sem voltar a um cais já esvaziado.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pack-Ass and
the Wild Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Ferry**, de **Michael Simmonds**, type-in **ZX81 16K**;
- revista ***Sinclair User***, **nº 7, outubro de 1982**,
  página **28**, na seção *Program Printout* (pp. 27–34);
- o corpo da edição confere a mecânica: a tela mostra um
  porto em cima e três embaixo; um ponto por ida e volta e
  um navio extra quando toda a carga — 12 cargas — é
  transportada; a balsa é controlada pelas teclas 5 e 8 e
  não se deve voltar a um cais esvaziado.

Anti-duplicado: slug `ferry`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia — livres. Na mesma edição, Minefields,
Fisherman, Battleships e Calendar já foram convertidos em
outras versões (Minefield, Fisherman, Battleships e Calendar
constam do catálogo), e Arithmetic Race ficou como candidato
não usado. A pasta reservada `cogitado-pack-ass/` foi
renomeada para `ferry/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 18 cargas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A balsa atravessa o rio sozinha, descendo vazia e subindo
  com a carga; **O/P** (ou esquerda/direita do joystick 1)
  pilota para os lados e **M** (ou fogo) freia a travessia.
- Os **3 cais** da margem de baixo guardam **4 cargas cada**
  (12 no total, pilhas verdes ao lado de cada cais e contagem
  `A4 B4 C4` na tela). Atraque alinhado a um cais com carga
  para pegar 1 carga (+20 pontos) e alinhe com o **porto** da
  margem de cima para entregar (+100 pontos).
- Atracar fora do cais, voltar a um **cais esvaziado**, bater
  numa **rocha** do rio ou deixar o **tempo da travessia**
  acabar quebra a balsa e custa uma vida; a carga a bordo
  volta ao cais de origem.
- **Nível:** muda a velocidade da travessia e o tempo por
  perna (25/20/15 segundos). As rochas mudam de lugar a cada
  perna.
- **Cota:** 12 cargas (padrão, as 12 do original) ou 18. Com
  18, entregar as 12 primeiras dá o **navio extra** do
  original (+1 vida) e repõe 6 cargas nos cais. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cargas/cota e vidas; as linhas de
  informação mostram o destino (`VAZIA: PEGUE CARGA` ou
  `CARGA: PORTO`) e as cargas de cada cais com o tempo.

## Adaptações declaradas

- Do original vêm o porto em cima, os três cais embaixo, as
  12 cargas, o navio extra ao transportá-las e a proibição
  de voltar a cais esvaziado. A cota de 18 cargas usa o navio
  extra como reposição de 6 cargas e vida extra.
- Rochas no rio, tempo por travessia, freio no M/fogo,
  níveis, vidas, pontos (20 por pegada, 100 por entrega) e
  bônus são acréscimos do padrão da frente para partida solo
  curta; no original, cada ida e volta vale 1 ponto.
- Controles do MC-1000 (O/P, M ou joystick 1), no lugar das
  teclas 5 e 8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ferry.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ferry.wav` / `ferry.cas` | `ferry-basic.wav` / `ferry-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ferry-mono.wav` / `ferry-mono.cas` | `ferry-mono-basic.wav` / `ferry-mono-basic.cas` |
| SG6 em blocos | `ferry-sg6.wav` / `ferry-sg6.cas` | `ferry-sg6-basic.wav` / `ferry-sg6-basic.cas` |

Na CG6, rio azul, prédios e balsa vazia vermelhos, cais,
porto, balsa com carga, ondas e textos amarelos, margens,
pilhas de carga e rochas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `ferry` | `$35AF` |
| `ferry-basic` | `$378D` |
| `ferry-mono` | `$3552` |
| `ferry-mono-basic` | `$3730` |
| `ferry-sg6` | `$35D6` |
| `ferry-sg6-basic` | `$37B4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cais, carga e rochas, desvia das rochas e entrega a cota
  de 12 cargas pelo teclado e 2 cargas pelo joystick 1, além
  de nível, cota 18, ajuda, pausa, recomeço e derrota por
  batidas fora do cais:
  - CG6: **77/77**;
  - RG6: **78/78** (checagem extra preto sobre branco);
  - SG6: **77/77**.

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
