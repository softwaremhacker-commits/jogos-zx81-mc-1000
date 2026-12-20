# CAMELOT — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 47 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Knight Lore → Camelot

A sequência 47 pedia *Knight Lore*, mas **nenhuma edição ZX81
dele se confirmou** nas descrições públicas consultadas: as
plataformas confirmadas são ZX Spectrum (1984, Ultimate Play
the Game), BBC Micro, Amstrad CPC, MSX e Family Computer Disk
System. No lugar entra **Camelot**, clássico com edição ZX81
confirmada e ainda não convertido (conferido nos slugs do
repositório e sem repetir os demais da sequência 47 — Sabre
Wulf, Jet Set Willy e Underwurlde): jogo da **CCS (Cases
Computer Simulations), de 1983**, descrito publicamente assim
— Artur, banido de Camelot com **10 guerreiros, 50 sacos de
ouro e 10 de comida**, deve encontrar os **sete itens** da
lista do programa e reentrar em Camelot para ser coroado rei,
com **três níveis de habilidade**, mapa e telas gráficas.

## O jogo

Mapa próprio de **20×16 casas**: planícies, florestas,
montanhas e lagos que bloqueiam o caminho, seis **aldeias**,
os **7 itens** espalhados e o **castelo de Camelot** no canto
superior direito; Artur parte do canto inferior esquerdo com
**10 guerreiros, 50 de ouro e 10 de comida** (no nível de
habilidade 1; nos níveis 2 e 3 a comida inicial é 8 e 6 e há
mais inimigos, mais rápidos). Andar consome comida (1 a cada
20 passos); ficar sem comida mata. **Cavaleiros e dragões**
vagueiam pelo mapa e às vezes perseguem Artur: encostar num
deles é **batalha** — custa 1 guerreiro (cavaleiro) ou 2
(dragão), às vezes 1 a mais, e rende ouro (10 ou 20) e pontos
(100 ou 150). A **espada** (fogo) golpeia o inimigo na casa
ao lado, na direção para onde Artur olha, com o mesmo custo
de batalha. Nas **aldeias**, se a comida estiver baixa
(≤ 4), Artur compra 5 de comida por 10 de ouro; senão, se a
comitiva estiver abaixo de 10, recruta 2 guerreiros por 20
de ouro. Cada item vale **250 pontos**; com os 7, voltar ao
castelo **coroa Artur** (bônus de 500 + 25 por guerreiro +
ouro restante) e começa uma nova busca, com mais inimigos.
São **3 vidas**, vida extra a cada 5000 pontos; ao morrer
(sem guerreiros ou de fome), Artur volta à partida com 6
guerreiros, mantendo os itens já achados. Placar, vidas,
guerreiros, ouro, itens e barra de comida no cabeçalho e
rodapé.

A **habilidade é ajustável no título** (tecla `A`, 1 a 3),
como os três níveis da descrição pública.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a habilidade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` esquerda/direita, `I` cima, `A` baixo
  (também `5`/`8`/`7`/`6`); `M` ou espaço **golpeia com a
  espada** na direção do olhar.
- **Joystick 1:** direções andam (baixo é a linha do `Q`),
  fogo golpeia com a espada.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `camelot.wav/.cas`, `camelot-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `camelot-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `camelot-sg6*.wav/.cas` |

Na versão CG6 o mapa é um pergaminho amarelo com tinta azul,
florestas verdes e detalhes vermelhos. Na versão SG6 a tela
é toda de blocos (o pino A/S é global na porta $80, sem
misturar texto com blocos): placar e rodapé são desenhados
em letras de bloco e cada casa tem 2×2 elementos amostrados
do desenho 6×6. **O EMU1000 não renderiza SG6**; essa versão
foi conferida no harness próprio do smoke test, pelo
datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `camelot.bin` | 12146 | $3072 |
| `camelot-basic.bin` | 11899 | $3250 |
| `camelot-mono.bin` | 12203 | $30AB |
| `camelot-mono-basic.bin` | 11956 | $3289 |
| `camelot-sg6.bin` | 11885 | $2F6D |
| `camelot-sg6-basic.bin` | 11638 | $314B |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A descrição pública é curta; mapa, terreno, aldeias com
  compra/recrutamento automáticos, cavaleiros e dragões como
  inimigos móveis, custos de batalha, consumo de comida por
  passos, espada na casa ao lado, pontos, rodadas repetidas
  após a coroação e as 3 vidas são valores próprios desta
  conversão, fiéis ao núcleo confirmado — comitiva inicial de
  10 guerreiros, 50 de ouro e 10 de comida, sete itens, mapa,
  três níveis de habilidade e coroação ao reentrar em Camelot.
- Os inimigos perseguem por caminho guloso (metade das vezes
  andam em direção a Artur, metade vagueiam); não é busca de
  caminho completa, então às vezes ficam presos atrás de
  montanhas e lagos — parte do jogo.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só as casas que mudam; o desenho inicial da
  rodada redesenha o mapa).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
habilidade 1→2→3→1, ajuda, início pelo teclado com 10
guerreiros, 50 de ouro, 10 de comida e 0 de 7 itens,
inimigos andando, andar `O`/`P`/`I`/`A`, espada com `M`, um
piloto BFS (só observa variáveis e aperta teclas na matriz;
desvia de montanhas, lagos e inimigos) achando 3 itens,
depois os 7 e voltando ao castelo para a coroação e a
rodada 2 (comitiva e itens refeitos), em máquina fresca um
piloto suicida perseguindo inimigos até acabarem as 3 vidas
(fim de jogo), volta ao título e, em outra máquina fresca,
início pelo fogo do joystick, andar pelas direções do
joystick com `Q` como baixo descendo e fogo golpeando —
**29/29 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
