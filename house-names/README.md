# House Names — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 337 da frente ZX 81 - MC 1000. A casa não tem
número, só nome na placa: leia o envelope, busque no mapa
da rua e entregue a carta na placa certa — antes que o
cachorro cruze a rua e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **House Names** (*House names*), type-in de **Mr Graham**,
  de County Durham, para **ZX81 com 16K**, seção **ZX81
  Domestic** da ***ZX Computing***, **fevereiro/março de
  1983**, **pp. 34–36**;
- o corpo da edição confere: o problema é procurar uma casa
  com nome e sem número; o programa guarda nomes e mapas de
  ruas, com menu para listar os nomes, buscar um nome,
  mostrar os mapas, entrar/alterar um nome e começar um
  arquivo novo, e a busca pode ser pela letra inicial.

Anti-duplicado: slug `house-names`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados por já convertidos:
Killer Cornflake, Sheep Roundup e Biroman (Sinclair
Programs, setembro de 1984), Air Raid, On Target e Number
Tumbler (ZX Computing, abril/maio de 1983). Da mesma edição
do substituto, File Card, Proctim e Diary também estavam
livres. A pasta reservada `cogitado-lion-cat/` foi renomeada
para `house-names/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cartas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada carta mostra o **envelope** no topo e **quatro placas**
  de casas embaixo: uma certa e três de outras casas do
  grupo. A rua tem árvores, a casa no centro com a placa, a
  caixa de correio e o **carteiro** andando entre os dois.
  **O/P** e **A/Z** movem o cursor entre as placas e **M**
  (ou fogo) entrega. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Nível fácil:** o envelope traz o nome todo
  (“CARTA ROSEIRA”), 30 s por carta. **Normal:** só as pontas
  do nome (“CARTA R?????A”), 25 s. **Difícil:** só a letra
  inicial (“INICIAL R”), como a busca do programa original,
  com a placa da casa piscando, 20 s. Dentro de cada grupo
  de nomes as iniciais são distintas, para a busca pela
  inicial ter uma só placa certa.
- Entregar certo vale **50 + 25 por nível + segundos
  restantes**; errar ou deixar o tempo acabar custa uma vida
  e mostra o nome certo (“ERA …”).
- O **cachorro** cruza o topo da rua de tempos em tempos
  (aviso “CACHORRO VEM!”); se chegar à caixa de correio
  antes da entrega, rouba **5 s** do relógio.
- **Cota:** 6 cartas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cartas/cota e vidas, o envelope e
  o tempo restante.

## Adaptações declaradas

- O utilitário doméstico de arquivo de nomes e mapas vira
  jogo de entrega de cartas: do original vêm a casa com nome
  e sem número, a busca pelo nome, a busca pela letra
  inicial (nível difícil) e os mapas de ruas (a cena da rua).
- Nomes de casas são próprios, em pt-BR sem acentos (6 por
  nível, 18 no total: ROSEIRA, JASMIM, VIOLETA, AZALEIA,
  CAMELIA, TULIPA; PETUNIA, BEGONIA, LAVANDA, ALECRIM,
  MIMOSA, CRAVO; ACACIA, LARANJA, CEDRO, JATOBA, PEROBA,
  MOGNO); as placas erradas são outras casas do mesmo grupo.
- O carteiro, o cachorro que rouba tempo, o relógio por
  carta, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/house-names.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `house-names.wav` / `house-names.cas` | `house-names-basic.wav` / `house-names-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `house-names-mono.wav` / `house-names-mono.cas` | `house-names-mono-basic.wav` / `house-names-mono-basic.cas` |
| SG6 em blocos | `house-names-sg6.wav` / `house-names-sg6.cas` | `house-names-sg6-basic.wav` / `house-names-sg6-basic.cas` |

Na CG6, céu azul, casa amarela/vermelha com placa verde,
árvores e chão verdes, carteiro amarelo e cachorro vermelho.
Na RG6, desenho preto sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e as placas em fonte de blocos 3×5.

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
| `house-names` | `$34AD` |
| `house-names-basic` | `$368B` |
| `house-names-mono` | `$343C` |
| `house-names-mono-basic` | `$361A` |
| `house-names-sg6` | `$3440` |
| `house-names-sg6-basic` | `$361E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/placa certa, espera o cachorro cruzar e roubar
  tempo, entrega e erra de propósito, fecha a cota de 6
  cartas pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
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
