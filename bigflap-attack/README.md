# BIGFLAP ATTACK — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 43 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Sinistar não é ZX81

O título pedido para esta vaga era *Sinistar*, mas ele **não
tem edição ZX81 confirmada** nas descrições públicas: é o
arcade da Williams (1982/1983) e as listas de plataformas não
trazem ZX81. Por isso esta vaga é de outro clássico ZX81
confirmado e ainda não convertido neste conjunto (conferido
na lista do repositório, sem repetir nenhum dos 168 anteriores
nem os demais da sequência 43 — Robotron 2084, Star Wars e
Tron): **Bigflap Attack** (1982, Timex Computer Corporation,
ZX81/TS1000 16K, cassete 03-4007), que consta dos catálogos
públicos de software Sinclair/ZX81 e da lista de jogos do
ZX81.

Regras das descrições públicas: o jogador é **atacado por
pássaros gigantes** e, para se defender e marcar pontos,
deve **atirar no pássaro bem entre os olhos**; **10 níveis
de habilidade** e **pontuação sem limite**.

## O jogo

Arena própria de **20×15 casas** de céu com nuvens que
derivam devagar. Cada pássaro ocupa **três casas**: a cabeça
no meio, com os dois olhos e o bico, e uma asa de cada lado,
**batendo as asas** enquanto voa atravessando o céu. A
**mira** se move pela arena e o tiro sobe da parte de baixo
da tela até ela. **Só o tiro na casa da cabeça — bem entre
os olhos — mata**, valendo **10 vezes o nível de habilidade**
(10 a 100 pontos). Tiro na **asa não mata**: vale **1 ponto**,
atordoa o pássaro por um instante e o empurra uma fileira
para cima. A cada travessia completa do céu, o pássaro
**desce duas fileiras**; quem chega embaixo **ataca e tira
uma das 3 vidas**, voltando para o alto. Destruído o bando
inteiro (**4 aves** no primeiro, **5** no segundo, até **6**),
vem outro bando, sem limite de tiros nem de pontos, até
acabarem as vidas. No título, as teclas `1`–`8` e `0`
escolhem o **nível de habilidade** de 1 a 8 e 10 (`S` gira o
nível de 1 a 10 — o nível 9 é só pelo `S`, porque a tecla
`9` é o fogo do joystick 1 na matriz); nível mais alto, aves
mais rápidas e cada abate valendo mais. Placar, vidas,
recorde, nível, bando e aves restantes no cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`–`8` e `0` escolhem o nível (1–8 e 10), `S`
  gira o nível de 1 a 10, `H` ajuda; `M`, espaço ou ENTER
  começa pelo **teclado**; o **fogo do joystick** começa pelo
  joystick.
- **Teclado:** `O`/`P` mira para esquerda/direita, `I`/`A`
  mira para cima/baixo (também `5`/`6`/`7`/`8`), `M` ou
  espaço atira.
- **Joystick 1:** direções movem a mira (baixo é `Q`), fogo
  atira.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `bigflap-attack.wav/.cas`, `bigflap-attack-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `bigflap-attack-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `bigflap-attack-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): painel e cabeçalho
são desenhados em letras de bloco e cada casa tem 2×2 elementos
alinhados à largura do byte semigráfico (o byte cobre 2×3, por
isso casas vizinhas na vertical dividem a cor do byte e são
redesenhadas para restaurar a sua). **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `bigflap-attack.bin` | 12011 | $2FEB |
| `bigflap-attack-basic.bin` | 11764 | $31C9 |
| `bigflap-attack-mono.bin` | 12054 | $3016 |
| `bigflap-attack-mono-basic.bin` | 11807 | $31F4 |
| `bigflap-attack-sg6.bin` | 11054 | $2C2E |
| `bigflap-attack-sg6-basic.bin` | 10807 | $2E0C |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Arena própria 20×15** com mira móvel casa a casa e nuvens
  que derivam; as descrições públicas não detalham o tamanho
  da vista nem o passo da mira.
- **Pássaro de três casas** (asa, cabeça, asa) batendo as
  asas; só a casa da cabeça mata, como manda a regra pública
  do tiro entre os olhos. O tiro na asa, o atordoamento, a
  descida de duas fileiras por travessia, as **3 vidas**, os
  bandos de **4, 5 e até 6 aves** e o valor de **10× o nível**
  por abate (1 ponto pela asa) são adaptações próprias — as
  descrições confirmam os 10 níveis e a pontuação sem limite,
  sem dar esses números.
- O nível 9 é escolhido só pelo `S`: a tecla `9` é o fogo do
  joystick 1 na matriz do MC-1000 e começa a partida pelo
  joystick.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só as casas que mudam, vizinhos verticais no SG6 e o
  cabeçalho).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título com nível 3 padrão,
tecla `5` escolhendo o nível 5, `S` girando para 6, tecla `0`
escolhendo o nível 10, `S` girando do 10 ao 1, ajuda, início
pelo teclado com 3 vidas, 4 aves e a mira na cabeça da
primeira, tiro na asa sem matar (+1, ave atordoada sobe uma
fileira), tiro bem entre os olhos matando (+10 no nível 1),
mira `O`/`P`/`I`/`A`, um piloto (só observa variáveis e
aperta teclas na matriz) destruindo o bando inteiro (4
abates, 3 vidas intactas), bando novo com 5 aves, em máquina
fresca o nível 10 sem atirar até as aves descerem, atacarem
e acabarem as 3 vidas (fim de jogo), volta ao título e, em
outra máquina fresca, início pelo fogo do joystick, aves se
movendo, mira pelas direções do joystick com `Q` como baixo
e fogo atirando —
**31/31 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
