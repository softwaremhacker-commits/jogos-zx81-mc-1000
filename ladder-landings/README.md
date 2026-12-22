# Ladder Landings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 367 da frente ZX 81 - MC 1000. Prédio em
chamas: alinhe a escada dos bombeiros — coluna e
patamar — à janela onde a pessoa espera e resgate
antes que o fôlego acabe, sem salvar na coluna da
chama forte acesa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Duck and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por
um type-in ZX81 confirmado ainda não convertido:

- **Ladder Landings**, de **Zakariya Ahad**, type-in
  **ZX81** em BASIC;
- revista ***ZX Computing***, edição de
  **junho/julho de 1983**, página **106**, na seção
  **The ZX81 At Play**;
- o índice de type-ins da revista marca o programa
  como jogo, ZX81, BASIC. É a mesma página de
  Computer Golf, Guillotine e Subcharge, programas
  distintos já convertidos — não é variante deles.

Anti-duplicado: slug `ladder-landings`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
e com espaço (`ladderlandings`, “Ladder Landings”) —
livres; Snakes and Ladders é outro jogo, e o título só
aparece citado como vizinho de página no README do
Guillotine. Descartados: Micromouse (= Micro-Mouse já
convertido, rejeitado pelo coordenador) e Cover,
Guitar Chord Finder e Train Robber, os outros jogos
desta sequência. A pasta reservada
`cogitado-duck-rat/` foi renomeada para
`ladder-landings/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 incêndios),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** move a coluna da escada (5 colunas de
  janelas), **A/Z** sobe e desce o patamar (térreo
  ao 3º andar) e **M** (ou fogo) executa. No joystick
  1, as direções e o fogo fazem o mesmo. A linha de
  mensagem mostra coluna, andar e o que há ali
  (ex.: `COL 3 ANDAR 2 PESSOA!`).
- Uma **pessoa** surge numa janela sorteada, com
  **fôlego** contado em ações: fácil 14, normal 11,
  difícil 9. Mover a escada é livre; cada **M** conta
  uma ação e derruba o fôlego.
- **M** na janela da pessoa **resgata** (50 pontos +
  20 por andar + 5 por fôlego restante) e outra
  pessoa surge. **M** na coluna da **chama forte**,
  mirando outro andar, dá um **jato de água** (2 por
  incêndio): apaga a chama por 2 ações e vale 20
  pontos. **M** em janela vazia é espera.
- A chama forte muda de coluna a cada ação — um
  passo para o lado, ou para qualquer coluna no
  nível difícil. Resgatar na coluna dela **acesa**
  queima e custa uma vida; fôlego zerado também.
- **Meta por incêndio:** salvar 3 pessoas no fácil,
  4 no normal, 5 no difícil (a meta sobe 1 a cada
  incêndio cumprido). Fechar o incêndio vale 500 mais
  10 por fôlego restante.
- **Cota:** 2 incêndios (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, incêndios/cota e vidas; as
  linhas de informação mostram salvos/meta
  (`SALVOS 2/3`) e fôlego/coluna da chama
  (`FOLEGO13 F4`, com `Z` quando a chama está
  apagada pelo jato).

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a
  mecânica detalhada do type-in não consta das
  descrições públicas consultadas, então o resgate
  foi recriado do título (“pousos/patamares da
  escada”): prédio de 5 colunas e 4 andares, pessoa
  em janela sorteada com fôlego em ações, chama
  forte que muda de coluna a cada ação, jato de
  água limitado, espera em janela vazia, meta de
  salvos por incêndio, cota de 2/3 incêndios,
  níveis, vidas, pontos e bônus — acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/ladder-landings.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ladder-landings.wav` / `ladder-landings.cas` | `ladder-landings-basic.wav` / `ladder-landings-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ladder-landings-mono.wav` / `ladder-landings-mono.cas` | `ladder-landings-mono-basic.wav` / `ladder-landings-mono-basic.cas` |
| SG6 em blocos | `ladder-landings-sg6.wav` / `ladder-landings-sg6.cas` | `ladder-landings-sg6-basic.wav` / `ladder-landings-sg6-basic.cas` |

Na CG6, céu azul, prédio e caminhão vermelhos,
pessoa, escada, chama e textos amarelos, janelas e
chão verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da
  cena 20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ladder-landings` | `$35EB` |
| `ladder-landings-basic` | `$37C9` |
| `ladder-landings-mono` | `$358B` |
| `ladder-landings-mono-basic` | `$3769` |
| `ladder-landings-sg6` | `$357D` |
| `ladder-landings-sg6-basic` | `$375B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  socorrista que lê janela da pessoa e coluna da
  chama, dá jato de água quando a chama está na
  coluna da pessoa (ou espera ela sair, sem água) e
  resgata alinhado — fecha a cota de 2 incêndios
  pelo teclado e um incêndio pelo joystick 1, além
  de espera, jato, pausa, cota 3 e derrota
  resgatando na chama acesa:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre
    branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/
  joystick físicos nem temporização em hardware
  real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão, use
  o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
