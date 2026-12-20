# The Sky at Night — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 283 da frente ZX 81 - MC 1000. O mapa de
estrelas de uma constelação aparece sobre as colinas,
entre o telescópio e a cúpula do observatório, e você
completa o nome dela letra a letra — enquanto a nuvem
cruza o céu para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fisherman
and the Sprat”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **The Sky at Night**, de **J. D. Nicholson**, type-in
  **ZX81 Educational** em ***ZX Computing***,
  **outubro/novembro de 1984, p. 24** (sumário e corpo da
  edição conferidos);
- o corpo da edição confere a mecânica: programa baseado
  no céu noturno de Lincoln; mostra as **15
  constelações** e depois aplica o teste, com dificuldade
  de 1 a 3, dando as primeiras letras do nome para o aluno
  completar letra a letra, com nota sobre 100 menos os
  erros.

Anti-duplicado: slug `sky-at-night`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. **Constellation** (Bug-Byte, 1981) e
**Constellations** (Sinclair Programs, novembro de 1983,
p. 24), já convertidos, são outros títulos, de outras
fontes e outra mecânica (escolher o nome entre cartões).
Candidatos descartados por colisão ou por o corpo da
edição provar que são de Spectrum: Money Bags, Cave
Conflict, Smoke Stack, Bug Fever e Venusian Invasion
(Sinclair Programs, fevereiro de 1984, coluna Spectrum).
A pasta reservada `the-fisherman-and-the-sprat/` foi
renomeada para `sky-at-night/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 constelações), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra o **mapa de estrelas** de uma das 15
  constelações, com a **estrela brilhante piscando** e o
  nome dela rotulado (REGULUS, DENEB, VEGA, SIRIUS…), o
  nome da constelação com as letras já dadas e traços no
  lugar das que faltam, e **quatro cartões de letra**:
  uma certa e três erradas. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma a
  próxima letra. No joystick 1, as direções e o fogo fazem
  o mesmo.
- **Nível fácil:** o nome já vem com **2 letras** dadas,
  40 s por constelação. **Normal:** **1 letra** dada,
  35 s. **Difícil:** **nenhuma letra** dada, 30 s — como a
  dificuldade 1 a 3 do original.
- As 15 constelações: LEAO, URSA MAIOR, CISNE, TOURO,
  LIRA, COCHEIRO, BOIEIRO, CAO MENOR, CASSIOPEIA,
  CAO MAIOR, ORION, ARIES, PEGASO, AGUIA e GOLFINHO.
- Letra certa vale **10**; completar o nome vale
  **50 + 25 por nível + segundos restantes**. **3 erros**
  na mesma constelação, ou deixar o tempo acabar, custa
  uma vida e mostra o nome (“ERA …”).
- A **nuvem** cruza o topo de tempos em tempos (aviso
  “NUVEM VEM!”); se chegar à cúpula antes de você fechar
  o nome, rouba **5 s** do relógio.
- **Cota:** 6 constelações (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, constelações/cota e vidas, o
  nome em construção e o tempo com a estrela rotulada
  (`19S REGULUS`).

## Adaptações declaradas

- Mapas de estrelas são próprios (12×6 por constelação),
  com nomes em pt-BR sem acentos das mesmas 15
  constelações do original e a estrela brilhante de cada
  uma rotulada como dica. Do original vêm o céu de
  Lincoln, as 15 constelações, o teste de completar o
  nome letra a letra e a dificuldade que dá 2, 1 ou 0
  letras iniciais.
- Escolher a próxima letra entre quatro cartões (em vez de
  digitar), a nuvem que rouba tempo, o relógio por
  constelação, os 3 erros que custam vida, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/sky-at-night.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sky-at-night.wav` / `sky-at-night.cas` | `sky-at-night-basic.wav` / `sky-at-night-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sky-at-night-mono.wav` / `sky-at-night-mono.cas` | `sky-at-night-mono-basic.wav` / `sky-at-night-mono-basic.cas` |
| SG6 em blocos | `sky-at-night-sg6.wav` / `sky-at-night-sg6.cas` | `sky-at-night-sg6-basic.wav` / `sky-at-night-sg6-basic.cas` |

Na CG6, céu azul, estrelas/telescópio/cúpula amarelos,
colinas verdes, nuvem e estrela brilhante vermelhas. Na
RG6, desenho preto sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sky-at-night` | `$3A95` |
| `sky-at-night-basic` | `$3C73` |
| `sky-at-night-mono` | `$3A24` |
| `sky-at-night-mono-basic` | `$3C02` |
| `sky-at-night-sg6` | `$3A28` |
| `sky-at-night-sg6-basic` | `$3C06` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, soletra constelações inteiras letra
  a letra, espera a nuvem cruzar e roubar tempo, acerta e
  erra de propósito (3 erros custam vida), fecha a cota de
  6 constelações pelo teclado, deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
