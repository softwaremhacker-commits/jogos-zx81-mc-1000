# DALLAS — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 48 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: The Lords of Midnight → Dallas

A sequência 48 pedia *The Lords of Midnight*, mas **nenhuma
edição ZX81 dele se confirmou** nas descrições públicas
consultadas: as plataformas confirmadas são ZX Spectrum 48K
(1984, Beyond Software, de Mike Singleton), Amstrad CPC e
Commodore 64. No lugar entra **Dallas**, clássico com edição
ZX81 confirmada e ainda não convertido (conferido nos slugs do
repositório e sem repetir os demais da sequência 48 —
city-of-xon, micro-mouse-goes-debugging e star-defence): jogo
da **CCS (Cases Computer Simulations), de 1982**, descrito
publicamente assim — num mapa do Texas dividido em lotes, o
jogador faz **levantamentos sísmicos**, compra **concessões**,
move **torres**, **perfura**, monta **produção** e **oleodutos**
até a refinaria de Dallas, enfrentando tornados, sabotagem,
acidentes e impostos, com o preço do petróleo oscilando,
**três níveis de dificuldade** e a meta de **200 milhões em
ativos e 80 milhões em caixa** para tomar a Euing Associates.

## O jogo

Mapa próprio de **20×16 lotes**: planícies, **colinas** a oeste
(custos dobrados, como as colinas da descrição) e a **cidade
de Dallas**/refinaria. Cada lote tem riqueza oculta de 0 a 9
(colinas um pouco mais ricas). A ordem de desenvolvimento é a
clássica: **sísmica** (1, revela a riqueza), **concessão** (8),
**torre** (2), **perfuração** (3; riqueza ≥ 4 é petróleo,
senão poço seco), **produção** (6) e **oleoduto** até Dallas
(custo pela distância), que dobra a receita do campo. Valores
em milhões, em escala própria. Caixa inicial de **50** no
nível 1 (40 e 30 nos níveis 2 e 3, com perigos mais
frequentes). **F** financia +20 (dívida +24, juros mensais);
**N** fecha o mês: entra a receita dos campos (riqueza × preço
÷ 2 com oleoduto, ÷ 4 sem), sai a manutenção, o **preço do
barril passeia entre 1 e 3** e pode haver **tornado,
sabotagem ou imposto extra**, que rebaixam um lote ou cobram
caixa. Caixa negativo gera financiamento automático até o
limite da dívida; acima dele, **falência**. A meta é **ativo
≥ 200 e caixa ≥ 80 em até 48 meses** — ativo é caixa menos
dívida mais o valor dos lotes desenvolvidos. Pontos: ativo ×
10, mais bônus por petróleo achado e pela tomada da Euing.

O **nível é ajustável no título** (tecla `A`, 1 a 3), como os
três níveis da descrição pública.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço
  ou ENTER começa pelo **teclado**; o **fogo do joystick**
  começa pelo joystick.
- **Teclado:** `O`/`P`/`I`/`A` move o cursor (também
  `5`/`8`/`7`/`6`); `S` sísmica, `B` compra a concessão, `R`
  torre, `D` perfura, `E` produção, `L` oleoduto, `F`
  financia, `N` fecha o mês; `M` ou espaço faz **o passo
  seguinte** do lote sob o cursor (na cidade ou em lote
  completo, fecha o mês).
- **Joystick 1:** direções movem o cursor (baixo é a linha do
  `Q`), fogo faz o passo seguinte; fogo sobre a cidade de
  Dallas fecha o mês.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `dallas.wav/.cas`, `dallas-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `dallas-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `dallas-sg6*.wav/.cas` |

Na versão CG6 o Texas é um pergaminho amarelo com tinta azul,
riquezas verdes/vermelhas e detalhes vermelhos. Na versão SG6
a tela é toda de blocos (o pino A/S é global na porta $80, sem
misturar texto com blocos): placar e rodapé são desenhados em
letras de bloco, cada lote tem 2×2 elementos e a riqueza
sondada vira pontos coloridos. **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `dallas.bin` | 13148 | $345C |
| `dallas-basic.bin` | 12901 | $363A |
| `dallas-mono.bin` | 13207 | $3497 |
| `dallas-mono-basic.bin` | 12960 | $3675 |
| `dallas-sg6.bin` | 12896 | $3360 |
| `dallas-sg6-basic.bin` | 12649 | $353E |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A descrição pública é curta; mapa, riqueza 0–9 revelada pela
  sísmica, custos, receita, valores dos lotes, financiamento
  automático, prazo de 48 meses e pontos são valores próprios
  desta conversão, fiéis ao núcleo confirmado — sísmica,
  concessão, torre, perfuração, produção, oleoduto até Dallas,
  colinas mais caras, perigos, preço oscilante, três níveis e
  a meta de 200 em ativos e 80 em caixa.
- Não há leilão de concessões nem compra de lotes vizinhos da
  Euing: a concessão tem preço fixo e a disputa é contra o
  prazo, os perigos e a dívida.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só os lotes que mudam; o desenho inicial da
  partida redesenha o mapa).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando o nível
1→2→3→1, ajuda, início pelo teclado com caixa 50 e mês 1,
cursor `O`/`P`/`I`/`A`, financiamento `F`, um piloto (só
observa variáveis e aperta teclas na matriz) sondando 16
lotes, recusando passo fora de ordem, desenvolvendo os lotes
ricos sondados até o oleoduto e fechando meses até a meta
200/80 (vitória no mês 8, ativo 237 e caixa 86 no roteiro),
em máquina fresca um poço seco e o prazo de 48 meses
estourado (fim de jogo), volta ao título e, em outra máquina
fresca, início pelo fogo do joystick, cursor pelas direções
do joystick com `Q` como baixo descendo, fogo sondando e
comprando e fogo na cidade fechando o mês — **27/27
verificações em cada versão** (CG6, RG6 e SG6), com previews
de título e de jogo gerados do próprio teste e conferidos
visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
