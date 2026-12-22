# Pantry Inventory — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 566 da frente ZX 81 - MC 1000. A lista da despensa
está na tela, o gato anda pelas prateleiras e o rato cruza o
topo para roubar seu tempo: acerte a quantidade pedida.

## Origem e troca declarada

O cogitado reservado da sequência era **“Dayvillemen
Apprentice Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um clássico
ZX81 confirmado ainda não convertido:

- **Pantry Inventory**, programa do artigo **An Inventory
  System**, de **Stephen Justham**;
- type-in para **ZX80/1 de ROM 8K e 16K RAM** (ou seja, ZX81),
  na ***SYNC*** **v1 n6**, **novembro/dezembro de 1981**,
  **pp. 26–31**;
- o corpo do artigo confere a mecânica: sistema de inventário
  ilustrado com uma despensa, de até **150 itens**, com menu
  de nova lista, **busca** de item, **conferência** da lista,
  inclusão, **mudança de quantidade** e exclusão; os exemplos
  das figuras são ervilha 9, açúcar 2, feijão 19, milho
  cremoso 5 e sal 3.

Anti-duplicado: slug `pantry-inventory`, título e
fonte+edição+página foram conferidos nos três catálogos, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo da edição: Paintpad, Clearance e
Generate (Sinclair Programs, setembro/outubro de 1982) são de
Spectrum; Tourist Trap (ZX Computing, 1982) é de ZX80;
Ol' Faithful e Stopwatch são de ZX80; Alphabetical Sorting
(Sinclair Programs, setembro/outubro de 1982, p. 46) já foi
convertido. A pasta reservada
`cogitado-dayvillemen-apprentice-rat/` foi renomeada para
`pantry-inventory/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do artigo, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pedidos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pedido mostra as **prateleiras com potes**, o **gato**
  andando no topo, a **lista de 3 itens** com quantidades
  (códigos de três letras, ex.: `MAS6 FEI5 CHA3`) e **quatro
  cartões numéricos** embaixo: um certo e três vizinhos.
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Nível fácil:** busca — qual é a quantidade do item pedido
  (`BUSQUE FEIJAO`), 30 s por pedido. **Normal:** mudança de
  quantidade — o item ganha ou perde unidades (`FEIJAO -2 ?`),
  25 s. **Difícil:** conferência — o total de dois itens da
  lista (`FEI+CHA TOTAL?`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  quantidade certa (“ERA …”).
- O **rato** cruza o topo de tempos em tempos (aviso “RATO
  VEM!”); se atravessar antes da sua resposta, rouba **5 s**
  do relógio.
- **Cota:** 6 pedidos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, pedidos/cota e vidas, o pedido e a
  lista de itens com quantidades.

## Adaptações declaradas

- A lista de 150 itens virou lista de 3 itens por pedido, com
  itens e quantidades próprios em pt-BR sem acentos (ervilha,
  açúcar, feijão, milho, sal, arroz, farinha, café, chá, óleo,
  massa, leite — os cinco primeiros, dos exemplos do artigo);
  as operações de busca, mudança de quantidade e conferência
  do menu original viraram os três níveis. Os cartões
  numéricos vizinhos, o gato, o rato que rouba tempo, o
  relógio por pedido, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pantry-inventory.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pantry-inventory.wav` / `pantry-inventory.cas` | `pantry-inventory-basic.wav` / `pantry-inventory-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pantry-inventory-mono.wav` / `pantry-inventory-mono.cas` | `pantry-inventory-mono-basic.wav` / `pantry-inventory-mono-basic.cas` |
| SG6 em blocos | `pantry-inventory-sg6.wav` / `pantry-inventory-sg6.cas` | `pantry-inventory-sg6-basic.wav` / `pantry-inventory-sg6-basic.cas` |

Na CG6, despensa azul, potes e cartões amarelos, prateleiras
verdes, gato e rato vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `pantry-inventory` | `$35A9` |
| `pantry-inventory-basic` | `$3787` |
| `pantry-inventory-mono` | `$3538` |
| `pantry-inventory-mono-basic` | `$3716` |
| `pantry-inventory-sg6` | `$353C` |
| `pantry-inventory-sg6-basic` | `$371A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o rato cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 pedidos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
