# Golems — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 280 da frente ZX 81 - MC 1000. O mago recolhe as
runas no pátio da Torre Negra enquanto três golems de pedra
perseguem passo a passo — e a magia atordoa quem chegar
perto demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Sow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Golems**, jogo para **ZX81 16K** da fita que acompanha o
  livro *ZX81/TS1000 Programming for Young Programmers*, de
  **Linda Hurley** (McGraw-Hill, 1983);
- resenhado em ***Sinclair Programs*** nº **17**, **março de
  1984**, p. **9**;
- o corpo da resenha confere a mecânica: na mesma fita vêm
  Bomb Run e Mazer (1K) e, mais complicado, Golems, para o
  ZX81 16K, aventura de estratégia e fantasia em que o
  objetivo é vencer na esperteza o Senhor da Torre Negra
  (Lord of the Black Tower).

Anti-duplicado: slug `golems`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados: Fort Apache (já convertido
como **The Siege of Fort Apache**, Contrast Software, 1984) e
Walkies e Temperature Converter (o corpo da edição de
fevereiro de 1984 de *Sinclair Programs* prova que são de
Spectrum 16K, apesar do sumário). A pasta reservada
`the-dog-and-the-sow/` foi renomeada para `golems/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da resenha, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 runas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** e **A/Z** movem o mago pelo pátio 20×10, entre
  muro, pedras e a Torre Negra à direita, com o Senhor no
  topo. **M** (ou fogo) gasta uma magia. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Cada rodada nasce uma **runa** longe do mago: pegue-a antes
  do tempo acabar (**30/25/20 s** conforme o nível). A runa
  vale 50 pontos, mais 25 por nível e os segundos restantes,
  e devolve uma magia (começa com 2, teto de 5).
- Os **três golems** perseguem o mago passo a passo,
  contornando pedras, e aceleram um pouco a cada runa; o
  nível também muda a velocidade deles. O toque de um golem,
  ou o tempo esgotado, custa uma vida.
- A **magia** atordoa por alguns segundos os golems a até 3
  casas do mago — golem atordoado muda de cor e para de
  perseguir.
- **Cota:** 8 runas (padrão) ou 12. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, runas/cota e vidas; as linhas de
  informação mostram tempo e runas, magias e a mensagem da
  rodada.

## Adaptações declaradas

- Do original vêm o título, a fantasia estratégica e o
  objetivo de vencer o Senhor da Torre Negra. O pátio com
  muro, pedras e torre, o mago, as runas com tempo, os três
  golems perseguidores, a magia que atordoa, os níveis, as
  vidas, os pontos e a cota de 8/12 runas são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/golems.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `golems.wav` / `golems.cas` | `golems-basic.wav` / `golems-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `golems-mono.wav` / `golems-mono.cas` | `golems-mono-basic.wav` / `golems-mono-basic.cas` |
| SG6 em blocos | `golems-sg6.wav` / `golems-sg6.cas` | `golems-sg6-basic.wav` / `golems-sg6-basic.cas` |

Na CG6, pátio azul, muro e torre amarelos, golems e Senhor
vermelhos, pedras verdes e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `golems` | `$39CC` |
| `golems-basic` | `$3BAA` |
| `golems-mono` | `$395B` |
| `golems-mono-basic` | `$3B39` |
| `golems-sg6` | `$38DF` |
| `golems-sg6-basic` | `$3ABD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que busca
  a runa por caminho seguro fugindo dos golems e usa magia
  quando um golem encosta — fecha a cota de 8 runas pelo
  teclado e uma runa pelo joystick 1, além de magia no vazio
  e atordoando, vida perdida parado, pausa, cota 12, nível
  difícil e derrota por vidas zeradas:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
