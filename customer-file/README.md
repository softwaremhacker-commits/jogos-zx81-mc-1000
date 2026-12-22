# Customer File — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 364 da frente ZX 81 - MC 1000. No fichário da
loja, o cliente pede a ficha pelo código e pelo nome:
ache a ficha igual entre as 8 da prateleira e entregue
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sheep and
the Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Customer File**, type-in ZX81 de **I Wrigley**;
- revista ***ZX Computing***, edição de **verão de 1982**
  (nº 1), páginas **86–87**;
- o resumo de type-ins da revista o classifica
  **[B/1/B]** (negócios, ZX81, BASIC) e a descrição da
  edição fala de um programa para cuidar das contas de
  até 100 clientes — um fichário de clientes.

Anti-duplicado: slug `customer-file`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Tourist Trap (o corpo da edição de verão de
1982 prova que é ZX80 4K, e o de agosto/setembro de 1983
é Spectrum 48K, apesar do sumário), Sketchpad (ZX80 no
corpo da edição), One Armed Bandit (já convertido como
One-Arm Bandit) e Guitar Chord Finder (mecânica colide
com o Chord Master já convertido). A pasta reservada
`cogitado-sheep-mouse/` foi renomeada para
`customer-file/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o
utilitário de fichário virou jogo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 atendimentos), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O painel mostra o pedido (`COD40 ELI`) e o estado
  (`T29 E1 S260`: tempo, erros e saldo do cliente). As
  **8 fichas** da prateleira trazem nome e código; a
  linha de mensagem mostra a ficha sob o cursor
  (`FICHA ELI 40`).
- **O/P** e **A/Z** movem o cursor pelas fichas e **M**
  (ou fogo) entrega a ficha escolhida. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Entregar a ficha **igual em nome e código** atende o
  cliente: **50 pontos + o tempo restante**. Ficha
  errada custa **5 segundos**; **3 erros** num
  atendimento, ou o tempo zerar, custam uma vida.
- **Nível (A):** fácil dá 35 s com nomes todos
  diferentes; normal dá 28 s com fichas de mesmo nome e
  código diferente; difícil dá 22 s com mesmo nome e
  código vizinho — e o cliente impaciente cruza o topo
  do fichário e rouba **3 s** cada vez que chega ao fim.
- **Cota:** 8 atendimentos (padrão) ou 12. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, atendidos/cota e vidas.

## Adaptações declaradas

- O utilitário de contas de clientes do original virou
  jogo de achar a ficha: pedido por código e nome, 8
  fichas candidatas, relógio, erros, distratores por
  nível, cliente impaciente, saldo exibido, cota de
  atendimentos, vidas, pontos e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o fichário de clientes e a ideia de cuidar das
  contas pelo código do cliente.
- Na SG6, cada ficha mostra a inicial do nome e o código
  (ex.: `E40`); as iniciais do elenco são todas
  diferentes, então a ficha continua inequívoca, e a
  linha de mensagem mostra nome e código completos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/customer-file.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `customer-file.wav` / `customer-file.cas` | `customer-file-basic.wav` / `customer-file-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `customer-file-mono.wav` / `customer-file-mono.cas` | `customer-file-mono-basic.wav` / `customer-file-mono-basic.cas` |
| SG6 em blocos | `customer-file-sg6.wav` / `customer-file-sg6.cas` | `customer-file-sg6-basic.wav` / `customer-file-sg6-basic.cas` |

Na CG6, escritório azul, gavetas vermelhas, fichas e
textos amarelos, prateleira verde e cursor vermelho. Na
RG6, desenhos pretos sobre fundo branco, com as fichas
contornadas em preto. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos
e a ficha escolhida em vermelho.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  e as fichas do cursor são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `customer-file` | `$334B` |
| `customer-file-basic` | `$3529` |
| `customer-file-mono` | `$336C` |
| `customer-file-mono-basic` | `$354A` |
| `customer-file-sg6` | `$3332` |
| `customer-file-sg6-basic` | `$3510` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o pedido e as 8 fichas, navega até a ficha igual e a
  entrega — fecha a cota de 8 atendimentos pelo teclado e
  atende um cliente pelo joystick 1, além de entrega
  errada custando tempo, três erros custando vida, pausa,
  cota 12 e derrota por três erros repetidos:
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
- Pasta completa com 40 itens.
