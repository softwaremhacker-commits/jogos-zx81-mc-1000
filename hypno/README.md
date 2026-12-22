# Hypno — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 337 da frente ZX 81 - MC 1000. Copie os
quadrados concêntricos do modelo para o seu lado da tela,
anel a anel, antes que o tempo acabe — e cuidado: nos
níveis altos o modelo muda sozinho, como o padrão
hipnótico original.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula, a mesma
de “The Fox and the Crow”, já trocada antes no conjunto.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Hypno**, type-in **ZX81** de **Tim Johns**, de
  Birmingham;
- revista ***ZX Computing***, edição de **verão de 1982**
  (número 1), páginas **70–71**;
- o corpo da edição confere: é uma rotina que mostra a
  capacidade gráfica do ZX81 criando um padrão de
  quadrados em mudança constante na tela da TV.

Anti-duplicado: slug `hypno`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado: Tourist Trap, do mesmo número da revista, por
ser no corpo da edição uma aventura 4K de ZX80, e não
ZX81 (a edição homônima posterior é de Spectrum). A pasta
reservada `cogitado-crow-fox/` foi renomeada para `hypno/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 padrões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **modelo** fica à esquerda e a sua **cópia** à direita,
  em quadrados concêntricos. **O/P** escolhe o anel (o
  canto do anel escolhido pisca dos dois lados), **A/Z**
  gira o padrão do anel entre 4 desenhos — **0** vazio,
  **1** cheio, **2** caixa e **3** losango — e **M** (ou
  fogo) confere. No joystick 1, as direções e o fogo fazem
  o mesmo.
- Conferir com todos os anéis certos fecha o padrão:
  **100 pontos**, mais **2 por segundo** restante e **20
  por conferência** que sobrou. Cada anel certo novo
  rende **10 pontos** na conferência.
- Conferência errada mostra quantos anéis estão certos,
  custa **5 segundos** e gasta uma conferência. Sem
  conferências, ou com o tempo esgotado, perde-se uma
  vida.
- **Nível (A):** fácil tem **3 anéis**, **75 s** e **5
  conferências**; normal, **4 anéis**, **60 s** e **4
  conferências**; difícil, **5 anéis**, **45 s** e **3
  conferências**. No normal e no difícil o modelo muda um
  anel sozinho a cada **30 s** / **20 s**, com o aviso
  “MODELO MUDOU!” — o padrão em mudança constante do
  original.
- **Cota:** 6 padrões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, padrões/cota e vidas; as linhas
  de informação mostram tempo e conferências restantes
  (`TEMPO 68 CONF 4`) e a mensagem mostra anel e padrão
  escolhidos (`ANEL 3 PADRAO 1`).

## Adaptações declaradas

- A rotina gráfica original virou jogo de copiar o padrão
  de quadrados concêntricos anel a anel, com 4 padrões por
  anel, anéis ativos, tempo e conferências por nível,
  modelo que muda sozinho no normal/difícil, cota de 6/10
  padrões, vidas, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta. Do original vêm os
  quadrados concêntricos e o padrão em mudança constante.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/hypno.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hypno.wav` / `hypno.cas` | `hypno-basic.wav` / `hypno-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hypno-mono.wav` / `hypno-mono.cas` | `hypno-mono-basic.wav` / `hypno-mono-basic.cas` |
| SG6 em blocos | `hypno-sg6.wav` / `hypno-sg6.cas` | `hypno-sg6-basic.wav` / `hypno-sg6-basic.cas` |

Na CG6, fundo azul, anéis vermelhos, verdes e amarelos e
textos amarelos e vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hypno` | `$300F` |
| `hypno-basic` | `$31ED` |
| `hypno-mono` | `$3001` |
| `hypno-mono-basic` | `$31DF` |
| `hypno-sg6` | `$304F` |
| `hypno-sg6-basic` | `$322D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  modelo e cópia, gira cada anel até igualar e confere —
  fecha a cota de 6 padrões pelo teclado e um padrão pelo
  joystick 1, além de conferência errada com custo de 5 s,
  metade da cota com vida extra, pausa, cota 10, tempo
  esgotado no difícil e derrota sem conferências:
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
- Pasta completa com 40 itens.
