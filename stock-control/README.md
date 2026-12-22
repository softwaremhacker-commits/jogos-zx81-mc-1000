# Stock Control — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 435 da frente ZX 81 - MC 1000.
Controle de estoque da loja: saldo, valor,
falta para o mínimo, caixas, pedido, sobra
e peso. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Karatekas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Stock Control**, de **Neil Streeter**,
  type-in ZX81 em **ZX Computing**, abril/maio
  de **1983**, página **65**;
- o sumário e o editorial da edição foram
  conferidos: é programa de controle de estoque
  de empresa escrito para o ZX81 (“fine business
  listing”), não type-in só de Spectrum nem de
  ZX80. É distinto de **Stock Market**, **Stocks
  and Shares** e **The ZX Stock Exchange**, já
  convertidos (pregão de ações).

Anti-duplicado: slug `stock-control`, título e
fonte revista+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): o saldo de quem tinha
  A, recebeu B e vendeu 5 (A+B−5); o valor de A
  itens a preço B (A×B); quanto falta do atual B
  para o mínimo A (A−B); as caixas de um total A
  com B por caixa (A/B exato); o pedido de A dias
  a B por dia mais 10 de reserva (A×B+10); a
  sobra de A vendendo B caixas de 4 (A−4B); e o
  peso de A caixas de B kg mais 5 de tara
  (A×B+5).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do pedido e do peso.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de controle de
  estoque; virou partida solo curta: quiz de 4
  cartões sobre saldo, valor, falta para o
  mínimo, caixas, pedido com reserva, sobra e
  peso com tara, 7 perguntas girando com valores
  sorteados, distratores, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o tema e a função
  de manter o estoque em ordem.
- As regras de cada conta (saída fixa de 5 no
  saldo, reserva de 10 no pedido, caixas de 4 na
  sobra, tara de 5 no peso) são valores redondos
  de exercício, declarados no enunciado de cada
  pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stock-control.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stock-control.wav` / `.cas` | `stock-control-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stock-control-mono.wav` / `.cas` | `stock-control-mono-basic.wav` / `.cas` |
| SG6 em blocos | `stock-control-sg6.wav` / `.cas` | `stock-control-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `stock-control` | `$34C1` |
| `stock-control-basic` | `$369F` |
| `stock-control-mono` | `$34E4` |
| `stock-control-mono-basic` | `$36C2` |
| `stock-control-sg6` | `$3665` |
| `stock-control-sg6-basic` | `$3843` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
