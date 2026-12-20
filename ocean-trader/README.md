# OCEAN TRADER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 30 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: The Chess Player não é ZX81

O título pedido para esta vaga era *The Chess Player*
(Quicksilva, 1982). A confirmação em descrições públicas mostrou
que ele **não teve edição ZX81**: os catálogos Spectrum Computing
e ZXDB o registram apenas para **ZX Spectrum 48K** (autor Martin
Wren-Hilton, fala sintetizada, seis níveis de jogo, análise e
salvar em fita), e os anúncios da época o listam entre os jogos
Spectrum de 48K da Quicksilva, separados dos jogos ZX81 da mesma
editora. Sem edição ZX81 distinta confirmada — e já havendo três
xadrezes convertidos no conjunto (1K ZX Chess, Super Chess e
Chess da Psion) — ele não foi convertido.

Substituto, ainda não convertido no conjunto e com edição ZX81
confirmada: **Ocean Trader** (Quicksilva, 1982, ZX81 16K). As
descrições públicas registram a simulação do capitão que navega
de porto em porto pela costa da Inglaterra — Liverpool, Londres,
Newcastle e Southampton — com preços que mudam de dia para dia e
de lugar para lugar, porão de 50 unidades (arms, coal, whisky e
bullion; arms e bullion ilegais, para jogar ao mar se houver
problema e precisar voltar ao porto), perigos de neblina,
piratas e tempestades, e o risco de não conseguir pagar o
empréstimo do navio e perdê-lo.

## O jogo

Você começa em **Liverpool** com **1000 CR** e uma **dívida de
1000** do navio. Em cada porto, a tabela mostra o preço e o
estoque das quatro mercadorias — **ARMS!** e **BULLION!** são
ilegais (marcadas com `!`), **COAL** e **WHISKY** são legais.
Compre barato, navegue (o navio cruza o mapa e os dias passam) e
venda caro: carvão é barato em Newcastle e Liverpool, whisky em
Southampton, e Londres paga caro por tudo — mas os preços também
variam a cada chegada.

O porão leva **50 unidades**. Nas travessias pode haver
**neblina** (+2 dias), **tempestade** (perde até 5 unidades de
carga), **piratas** (a carga ilegal vai ao mar; sem ilegal, eles
levam parte do dinheiro) ou **vento bom** (−1 dia). A cada **15
dias** vence uma parcela de **250** do empréstimo, com juros de
10% sobre o saldo: sem dinheiro para pagar, **o navio é tomado**
e a partida acaba. Dá para tomar mais empréstimo (+100 por vez)
e pagar adiantado na linha da dívida.

Meta desta conversão: **patrimônio de 4000** (dinheiro + carga a
preço do porto − dívida), conferido na chegada, em até **90
dias**.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida:

- **Teclado** (começa com `M` ou `ESPAÇO`): `I`/`Q` ou `7`/`6`
  movem o cursor; `P`/`8` compra (ou gira o destino/paga),
  `O`/`5` vende (ou gira o destino/toma empréstimo); `M`/`ESPAÇO`
  confirma (compra a quantidade, navega, paga, continua);
  `ENTER` pausa, `T` abandona para o título, `H` no título abre
  a ajuda. A linha **QTD** alterna a quantidade 1/5/10.
- **Joystick 1** (começa com o **fogo**; `Q` é o baixo do
  joystick 1 na matriz): cima/baixo movem o cursor,
  direita/esquerda compram/vendem e giram o destino, fogo
  confirma e navega.

A entrada é lida direto da matriz do teclado pelo AY-3-8910,
com o registrador 7 reescrito a cada varredura. No MAME, o
joystick só entra na matriz com a opção de mapeamento
JOYSTICK A ligada nas configurações da máquina.

## Versões e fitas

Três versões do mesmo fonte (`src/ocean-trader.c`), cada uma em
modo de jogo (principal, `TLOAD`) e BASIC (alternativa,
`LOAD` + `RUN`), com fitas WAV e CAS geradas com `-Cz--fast`:

| Versão | Modo de vídeo | Gaming (TLOAD) | BASIC (LOAD+RUN) |
| --- | --- | --- | --- |
| Colorida | CG6 128×192, 4 cores, porta `$80=$98` | `ocean-trader.wav/.cas` | `ocean-trader-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática, `$80=$9E` | `ocean-trader-mono.wav/.cas` | `ocean-trader-mono-basic.wav/.cas` |
| Blocos | SG6 64×48, `$80=$60` | `ocean-trader-sg6.wav/.cas` | `ocean-trader-sg6-basic.wav/.cas` |

Tamanhos dos binários e fim do BSS (limite duro de 16 KB,
BSS abaixo de `$4000` conferido no `build.sh`):

| Binário | Bytes | BSS_END |
| --- | ---: | --- |
| `ocean-trader.bin` | 11895 | `$2F77` |
| `ocean-trader-basic.bin` | 11648 | `$3155` |
| `ocean-trader-mono.bin` | 11932 | `$2F9C` |
| `ocean-trader-mono-basic.bin` | 11685 | `$317A` |
| `ocean-trader-sg6.bin` | 11873 | `$2F61` |
| `ocean-trader-sg6-basic.bin` | 11626 | `$313F` |

Na versão SG6 o A/S do MC6847 é global no MC-1000 de fábrica:
não há mistura de texto com blocos célula a célula, então as
telas SG6 usam letras de bloco 3×3 e as telas de título, ajuda,
evento e fim são condensadas em 8 linhas de bloco. O EMU1000
não renderiza SG6; a versão de blocos foi conferida pelo
datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassete), digite
`TLOAD`, aperte Play no Controle da Fita e espere (a tela fica
parada enquanto a máquina escuta). Alternativa BASIC: monte o
WAV `-basic`, digite `LOAD`, Play, depois `RUN`; rebobine
antes de repetir. As fitas usam `-Cz--fast`, pensado para
emulador; para hardware real, recompilar sem esse parâmetro.

## Adaptações e limites

- As descrições públicas não fixam valores, prazos nem condição
  de vitória; preços-base, fatores por porto, distâncias em
  dias, probabilidades dos eventos, parcela de 250 a cada 15
  dias com juros de 10%, meta de 4000 e prazo de 90 dias são
  valores próprios desta conversão, a partir das regras
  descritas.
- O "jogar o ilegal ao mar em problema" virou o evento dos
  piratas; neblina e tempestade têm efeitos próprios (atraso e
  perda de carga), e o vento bom é acréscimo desta conversão.
- Tomar empréstimo adicional e pagar adiantado em parcelas de
  100 são acréscimos para dar uso à linha da dívida entre
  vencimentos.
- Desenhos, sons e textos são próprios; o mapa da costa é
  estilizado, com os quatro portos abreviados (LIV, NEW, LON,
  SOU).
- Modo de jogo do MC-1000: página de variáveis reinicializada,
  placar (patrimônio) espelhado nas variáveis do modo, IRQ da
  ROM não encadeada, tick próprio de 368 Hz, desenho
  incremental (linha do porto que muda; navio apagado e
  redesenhado no mapa).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico,
simulando AY-3-8910 (com a direção do registrador 7 errada de
propósito) e a porta `$80`, digitando de verdade na matriz
simulada, com o mesmo roteiro nas três versões: título, ajuda,
início pelo teclado, preços, cursor com giro, quantidade
1/5/10, compra e venda, carga ilegal, empréstimo e pagamento,
destino, travessia com piratas (ilegal ao mar), venda em
Londres, mapa com neblina, tempestade perdendo carga, pausa,
vencimento sem dinheiro (navio tomado), meta de 4000, prazo de
90 dias, abandono e, em máquina fresca, início, cursor, compra,
venda, travessia e continuação pelo joystick.

Resultado: **49/49 verificações nas três versões** (CG6, RG6 e
SG6). Os previews `preview.png`, `preview-title.png`,
`preview-mono.png`, `preview-title-mono.png`, `preview-sg6.png`
e `preview-title-sg6.png` foram gerados do framebuffer pelo
próprio smoke test e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a renderização
SG6 no MAME (o EMU1000 não renderiza SG6). Se algo parecer
errado na tela, uma foto ajuda a diagnosticar.
