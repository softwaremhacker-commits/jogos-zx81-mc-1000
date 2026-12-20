# Capriccio — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 304 da frente ZX 81 - MC 1000. Um motivo de
notas vazadas aparece espelhado nos quatro quadrantes da
pauta: carimbe cada alvo uma vez — um carimbo vale pelos
quatro — antes que a tinta ou o compasso acabem, e de
olho no capricho, que move uma nota pendente de tempos
em tempos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Bramble”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Capriccio**, de **Tim Hartnell**, type-in **ZX81**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), página **23**, seção
  *Plotting and Print*;
- o corpo do livro confere a mecânica: programa parecido
  com o Pattern-Master, mas criando desenhos numa grade
  mais fina (62×40) com PLOT e UNPLOT — cada ponto sorteado
  é plotado espelhado nos quatro quadrantes e, de vez em
  quando, apagado (UNPLOT).

Anti-duplicado: slug `capriccio`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres. Da mesma seção do
livro, Pattern-Master, Butterfly e Star-Map ficam para
outras sequências. A pasta reservada
`the-fox-and-the-bramble/` foi renomeada para `capriccio/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 motivos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o cursor para esquerda/direita e **A/Z**
  para cima/baixo; no joystick 1, as direções fazem o
  mesmo. A pauta 20×10 é dividida pelos **eixos** centrais
  em quatro quadrantes espelhados.
- **M** (ou fogo) **carimba**: o carimbo marca a casa do
  cursor e as três espelhadas de uma vez. Carimbar um
  **alvo vazado** (vermelho; o **dourado** vale o dobro)
  completa a nota nos quatro quadrantes: **50 pontos**
  (100 a dourada). Fechar o motivo vale **200 pontos**,
  mais 10 por vida e 10 por tinta restante.
- Carimbar fora do alvo deixa um **borrão** nos quatro
  quadrantes e gasta tinta à toa; carimbar de novo uma
  nota já feita a **apaga** (o UNPLOT do original), também
  gastando tinta e 25 pontos. Nos eixos não se carimba —
  e não gasta tinta.
- A **tinta** é limitada (notas + 5/+3/+2 conforme o
  nível) e o **compasso** corre (120/90/60 segundos);
  zerar qualquer um custa uma vida. A cada 20/15/10
  segundos o **capricho** move uma nota ainda pendente
  para outra casa do quadrante.
- O nível muda o tamanho do motivo: **4/6/8 notas**.
- **Cota:** 4 motivos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, motivos/cota e vidas; as linhas
  de informação mostram notas e tempo (`NOTA 2/4 T110`) e
  a tinta (`M CARIMBA X4 T4`).

## Adaptações declaradas

- O original é um gerador de desenhos simétricos sem
  jogador: virou jogo de carimbar o motivo vazado nos
  quatro quadrantes, com cursor, tinta e compasso
  limitados, borrão, nota dourada, níveis, cota de motivos,
  vidas, pontos e bônus — acréscimos do padrão da frente
  para partida solo curta.
- Do original vêm o desenho simétrico em grade fina com
  PLOT espelhado nos quatro quadrantes e o UNPLOT ao
  acaso, que aqui virou apagar a nota feita ao recarimbá-la
  e o capricho que move uma nota pendente.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/capriccio.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `capriccio.wav` / `capriccio.cas` | `capriccio-basic.wav` / `capriccio-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `capriccio-mono.wav` / `capriccio-mono.cas` | `capriccio-mono-basic.wav` / `capriccio-mono-basic.cas` |
| SG6 em blocos | `capriccio-sg6.wav` / `capriccio-sg6.cas` | `capriccio-sg6-basic.wav` / `capriccio-sg6-basic.cas` |

Na CG6, pauta azul com pontinhos amarelos, alvos vazados e
borrões vermelhos, notas feitas e textos amarelos, eixos e
cursor verdes. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `capriccio` | `$35B1` |
| `capriccio-basic` | `$378F` |
| `capriccio-mono` | `$3562` |
| `capriccio-mono-basic` | `$3740` |
| `capriccio-sg6` | `$3594` |
| `capriccio-sg6-basic` | `$3772` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os alvos pendentes e carimba o motivo — fecha a cota de
  4 motivos pelo teclado e um motivo pelo joystick 1, além
  de borrão gastando tinta, nota dourada, UNPLOT e
  recarimbo, eixo sem gasto, pausa, cota 6 e derrota
  gastando a tinta:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
