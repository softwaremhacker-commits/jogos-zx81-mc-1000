# An Assortment of Sorts — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 336 da frente ZX 81 - MC 1000. A agenda de
telefones está embaralhada: ordene as seis fichas de A a Z
trocando pares pelo método da rodada — Bubble, Float, Shell
e Quick — antes que o tempo ou as trocas acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **An Assortment of Sorts**, de **Richard Tracy**, type-in
  para **ZX81/TS1000** na revista ***SYNC***, volume **4**,
  número **2**, **março/abril de 1984**, pp. **20–25**;
- o corpo do artigo confere a mecânica: ordenar nomes e
  telefones de uma agenda para localizar dados depressa,
  comparando quatro métodos de ordenação — Bubble, Float,
  Shell e Quick.

Anti-duplicado: slug `assortment-of-sorts`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados por colisão: Aqua-Attack e
Draw, já convertidos, são outros títulos de outras fontes.
A pasta reservada `cogitado-bear-fox/` foi renomeada para
`assortment-of-sorts/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 agendas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma **agenda de 6 fichas** com nome e
  telefone, embaralhada, e uma **barra** por ficha com o
  comprimento do seu posto alfabético (verde quando a ficha
  já está no lugar). **A/Z** e **O/P** movem o cursor entre
  as fichas e **M** (ou fogo) troca a ficha do cursor com a
  do **parceiro**, marcada com **+**. No joystick 1, as
  direções e o fogo fazem o mesmo.
- O **método gira a cada rodada** e define o parceiro:
  **Bubble** troca com o vizinho de baixo, **Float** com o
  vizinho de cima, **Shell** salta três fichas (volta duas
  no fim da lista) e **Quick** troca com o pivô central.
- O **orçamento de trocas** é o número de inversões da
  agenda mais a margem do nível (fácil +6, normal +4,
  difícil +2); o tempo por agenda é 40/35/30 s. Estourar o
  orçamento ou o tempo custa uma vida.
- Ordenar a agenda vale **50 + 25 por nível + segundos
  restantes + 5 por troca restante**.
- A **chamada** cruza o topo de tempos em tempos (aviso
  “CHAMADA VEM!”); se chegar ao fim antes de a agenda estar
  em ordem, rouba **5 s** do relógio.
- **Cota:** 6 agendas ordenadas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, agendas/cota e vidas, o método da
  rodada e o tempo com as trocas restantes
  (`T38 TROCAS 13`).

## Adaptações declaradas

- Nomes e telefones são próprios, em pt-BR sem acentos
  (12 nomes no acervo, 6 por agenda, sempre um bloco
  alfabético consecutivo embaralhado com pelo menos 4
  inversões). Do original vêm a agenda de nomes e
  telefones e os quatro métodos Bubble, Float, Shell e
  Quick; a troca de pares pelo parceiro do método, o
  orçamento pelas inversões e as barras de posto são a
  tradução jogável dessa comparação.
- A chamada que rouba tempo, o relógio por agenda, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/assortment-of-sorts.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `assortment-of-sorts.wav` / `assortment-of-sorts.cas` | `assortment-of-sorts-basic.wav` / `assortment-of-sorts-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `assortment-of-sorts-mono.wav` / `assortment-of-sorts-mono.cas` | `assortment-of-sorts-mono-basic.wav` / `assortment-of-sorts-mono-basic.cas` |
| SG6 em blocos | `assortment-of-sorts-sg6.wav` / `assortment-of-sorts-sg6.cas` | `assortment-of-sorts-sg6-basic.wav` / `assortment-of-sorts-sg6-basic.cas` |

Na CG6, fundo azul, fichas e barras amarelas, ficha no lugar
verde, cursor e parceiro vermelhos. Na RG6, fichas e barras
pretas sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e a
lista numerada em duas colunas (1–3 à esquerda, 4–6 à
direita), sem os telefones.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `assortment-of-sorts` | `$336A` |
| `assortment-of-sorts-basic` | `$3548` |
| `assortment-of-sorts-mono` | `$32F9` |
| `assortment-of-sorts-mono-basic` | `$34D7` |
| `assortment-of-sorts-sg6` | `$33B7` |
| `assortment-of-sorts-sg6-basic` | `$3595` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  ordem das fichas e o método, espera a chamada cruzar e
  roubar tempo, ordena agendas pelo caminho ótimo de trocas,
  estoura o orçamento de propósito, fecha a cota de 6
  agendas pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
