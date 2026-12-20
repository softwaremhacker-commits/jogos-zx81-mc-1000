# Taipan — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 278 da frente ZX 81 - MC 1000. Comande um junco
mercante no Mar da China do Sul: compre barato num porto,
venda caro em outro, fuja da dívida que cresce a cada viagem
e junte uma fortuna antes que o prazo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass, the Cock
and the Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Taipan**, type-in **ZX81 8K**, devised por **I J K Moody**
  e submitted por **James I Greenall**;
- revista ***Sinclair Programs***, edição de
  **setembro/outubro de 1982**, páginas **20–21**;
- o corpo da edição confere a mecânica: o jogador é dono de
  um junco que comercia carga geral, armas, seda, uísque e
  ópio entre portos com preços flutuantes; o porão leva 50
  unidades, começa com $500 no banco e deve $5.000 ao
  agiota Sum Yam, dívida que cresce 12% a cada viagem entre
  portos; tempestades podem obrigar a jogar metade da carga
  ao mar; a meta original é acumular $100.000.

Anti-duplicado: slug `taipan`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Duckpond (já convertido como Duck Pond), Card
Gambit e Carol (o corpo da edição de dezembro de 1983 prova
que são de Spectrum 48K/16K, apesar do sumário), Bean Cup
(ZX80 no corpo da edição), Paintpad (Spectrum) e Climber
(já convertido, edição Unicorn). A pasta reservada
`the-ass-the-cock-and-the-lion/` foi renomeada para `taipan/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fortunas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a ação (**C10** compra lote de 10, **V10**
  vende lote de 10, **C1/V1** compra/vende 1, **VIAJA**,
  **AGIOTA**), **A/Z** escolhe a mercadoria — ou o porto de
  destino, quando a ação é VIAJA — e **M** (ou fogo) executa.
  No joystick 1, as direções e o fogo fazem o mesmo. A linha
  de mensagem mostra ação, mercadoria e preço (ex.:
  `C10 SEDA $52`), o destino (`VIAJA MACAO`) ou a dívida.
- Mercadorias e faixas de preço sorteadas a cada chegada:
  **geral** $5–24, **seda** $40–159, **chá** $200–799,
  **uísque** $400–2.399 e **especiarias** $800–5.999. O
  porão leva **50 unidades** no total; comprar vale 1 ponto
  por unidade e vender vale a receita dividida por 100.
- **5 portos:** Hong Kong, Singapura, Macao, Bangkok e
  Xangai. Viajar vale 10 pontos, sorteia preços novos e faz
  a **dívida crescer 12%**. Tempestade no caminho (chance
  12/20/28% conforme o nível) joga **metade de cada carga**
  ao mar.
- Começa com **$500** no banco e **$5.000** de dívida. O
  **agiota** só atende em **Hong Kong**: com caixa para
  quitar, paga a dívida toda (+50 pontos); sem caixa,
  empresta $1.000 somando $1.100 à dívida.
- **Meta:** banco de **$50.000** fecha uma fortuna (+500 mais
  10 por viagem restante do prazo). O prazo é de **50/40/30
  viagens** conforme o nível; estourar o prazo, ou ficar sem
  caixa e sem carga fora de Hong Kong (falência), custa uma
  vida. A dívida inicial sobe $1.000 a cada fortuna.
- **Cota:** 2 fortunas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fortunas/cota e vidas; as linhas
  de informação mostram porto e viagens (`SINGAPURA V1`) e
  banco/dívida (`B16 D6832`).

## Adaptações declaradas

- As mercadorias armas e ópio do original viraram **chá** e
  **especiarias**; as faixas de preço são próximas das do
  type-in, sorteadas por percentual.
- A meta de $100.000 do original virou **$50.000 por
  fortuna**, com cota de 2/3 fortunas, prazo de viagens por
  nível, falência, lotes de 10/1, empréstimo fixo do agiota,
  dívida inicial crescente, níveis, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o junco, os 5 portos, os preços flutuantes, o
  porão de 50, os $500 iniciais, a dívida de $5.000 a +12%
  por viagem, o agiota em Hong Kong e a tempestade que leva
  metade da carga.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/taipan.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `taipan.wav` / `taipan.cas` | `taipan-basic.wav` / `taipan-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `taipan-mono.wav` / `taipan-mono.cas` | `taipan-mono-basic.wav` / `taipan-mono-basic.cas` |
| SG6 em blocos | `taipan-sg6.wav` / `taipan-sg6.cas` | `taipan-sg6-basic.wav` / `taipan-sg6-basic.cas` |

Na CG6, mar azul, prédios do porto e casco vermelhos, vela,
ondas, nuvens e textos amarelos, cais verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `taipan` | `$3AA1` |
| `taipan-basic` | `$3C7F` |
| `taipan-mono` | `$3A41` |
| `taipan-mono-basic` | `$3C1F` |
| `taipan-sg6` | `$3A33` |
| `taipan-sg6-basic` | `$3C11` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  comerciante que lê banco/dívida/preços/carga, vende tudo ao
  chegar, paga o agiota quando sobra caixa, compra a
  mercadoria de maior lucro esperado e viaja em ciclo —
  fecha a cota de 2 fortunas pelo teclado e uma fortuna pelo
  joystick 1, além de compra/venda de 1 unidade, empréstimo,
  juros de 12% na viagem, pausa, cota 3 e derrota por prazo:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
