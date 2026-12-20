# Pattern Makers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 295 da frente ZX 81 - MC 1000. O tear tece uma
tapeçaria com um motivo de seis símbolos repetido fileira
após fileira, mas três casas ficaram como furos: deduza da
repetição qual símbolo completa cada furo e escolha o
cartão certo, até fechar a cota de padrões sem perder as
três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Stag and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Pattern Makers**, de **Tim Hartnell**;
- publicado em ***Making the Most of Your ZX81*** (Reston,
  **1981**), **p. 14** (sumário): o programa pede seis
  letras, símbolos e/ou espaços e os repete 75 vezes,
  tecendo um padrão na tela — o autor sugere caprichar na
  combinação, com um ou dois espaços no meio, para o
  desenho ficar mais bonito.

Anti-duplicado: slug `pattern-makers`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. *Wallpaper* (reproduzir o
padrão de memória) e *Designs on your VDU* (contar o motivo
do tapete) são outros programas, sem colisão de título,
slug ou fonte. A pasta reservada `the-stag-and-the-lion/`
foi renomeada para `pattern-makers/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 padrões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tapeçaria ocupa o tear entre os dois postes, com a
  tecelã e os novelos embaixo, a lançadeira passeando no
  topo e o histórico dos últimos furos. Cada padrão é um
  motivo de **6 símbolos** (losango, anel, cruz, barras,
  triângulo e ponto) repetido em 4 fileiras de 18 casas,
  com **3 furos**: o atual emoldurado em vermelho, os
  futuros escuros.
- **O/P** circula entre os **4 cartões** de símbolo (a
  moldura marca a escolha e a linha “ESCOLHA” nomeia o
  símbolo) e **M** (ou fogo) confirma o furo atual. No
  joystick 1, esquerda/direita e o fogo fazem o mesmo.
- No **fácil**, as fileiras repetem o motivo sem
  deslocamento e cada furo tem **20 s**; no **normal**, cada
  fileira desloca o motivo de 1 casa e o furo tem **15 s**;
  no **difícil**, o deslocamento é de 2 casas e o furo tem
  **10 s**.
- Acertar um furo vale **25 + 15 por nível + 5 por acerto
  da sequência + tempo restante/60**; a sequência (`SEQ` no
  placar) aumenta o bônus. Fechar os três furos fecha o
  padrão e rende **75 pontos** — as 75 repetições do
  original.
- Errar o símbolo ou deixar o tempo esgotar custa uma vida,
  zera a sequência e avança para o furo seguinte — o padrão
  ainda fecha ao fim dos três furos, se restarem vidas.
- **Cota:** 6 padrões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, padrões/cota e vidas, o furo
  atual e o tempo com a sequência (`T19 SEQ3`).

## Adaptações declaradas

- Do original vêm o motivo de seis símbolos repetido até
  tecer o padrão e o bônus de 75 ao fechar, pelas 75
  repetições da listagem.
- Os furos para completar deduzindo da repetição, os quatro
  cartões, o deslocamento do motivo por nível, o relógio
  por furo, sequência com bônus, histórico dos últimos 10
  furos, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente. Os seis símbolos são desenhados
  (losango, anel, cruz, barras, triângulo e ponto) em vez
  das letras e espaços digitados no original.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pattern-makers.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pattern-makers.wav` / `pattern-makers.cas` | `pattern-makers-basic.wav` / `pattern-makers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pattern-makers-mono.wav` / `pattern-makers-mono.cas` | `pattern-makers-mono-basic.wav` / `pattern-makers-mono-basic.cas` |
| SG6 em blocos | `pattern-makers-sg6.wav` / `pattern-makers-sg6.cas` | `pattern-makers-sg6-basic.wav` / `pattern-makers-sg6-basic.cas` |

Na CG6, fundo azul, tapeçaria e cartões amarelos, destaques
vermelhos e tear verde. Na RG6, cena preta sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto — cada símbolo vira um padrão de 3 elementos,
distinguível também em blocos — com o placar e os cartões
numerados também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pattern-makers` | `$3BCF` |
| `pattern-makers-basic` | `$3DAD` |
| `pattern-makers-mono` | `$3AF9` |
| `pattern-makers-mono-basic` | `$3CD7` |
| `pattern-makers-sg6` | `$375C` |
| `pattern-makers-sg6-basic` | `$393A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  cartão certo, erra um furo conferindo vida e evento,
  fecha a cota de 6 padrões pelo teclado (com vida extra na
  metade e histórico na cena), deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **124/124**;
  - RG6: **125/125** (checagem extra preto sobre branco);
  - SG6: **124/124**.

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
