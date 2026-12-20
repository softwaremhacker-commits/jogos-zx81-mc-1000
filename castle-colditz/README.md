# CASTLE COLDITZ — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 50 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: World Games → Castle Colditz

O pedido era **World Games**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: é o jogo da
Epyx/U.S. Gold de 1986, com plataformas confirmadas Commodore
64, ZX Spectrum 48K/128K, Amstrad CPC, MSX, NES, Master System,
Amiga, Atari ST, Apple II e IBM PC — sem ZX81. Por isso houve
**troca** para um clássico ZX81 confirmado ainda não convertido:
**Castle Colditz** (Felix Software, 1983, na lista pública de
jogos do ZX81). O slug `castle-colditz` estava livre nos slugs
do repositório e na pasta da sequência 50, sem repetir Summer
Games, Winter Games e California Games.

Nas descrições públicas do tema Colditz, o prisioneiro aliado
tenta escapar do castelo-prisão coletando **equipamento** —
**cordas, passes/passaportes, chaves e alicates de arame** —
que abre os obstáculos correspondentes (muros altos, postos de
inspeção, portas e arame farpado), enquanto os **guardas**
capturam quem encontram. É esse núcleo que esta conversão
recria em forma arcade.

## O jogo

No labirinto do castelo, colete os **5 itens do kit de fuga**,
na ordem que o castelo impõe: a **chave (K)** abre a porta, o
**alicate (C)** corta o arame, a **corda (R)** vence o muro
alto, o **passe (P)** passa pelo posto de inspeção e o
**mapa (M)** completa o kit — só então a **saída (E)** abre.
Cada item vale **100 pontos** e cada obstáculo aberto, **50**.
Três **guardas** patrulham os corredores: encostar num deles
custa uma vida e você volta ao início (o kit e os caminhos
abertos ficam). O **relógio** corre; zerado, também custa uma
vida. Escapar rende **500 + bônus do tempo restante**. São
**3 vidas** e **3 fugas vencem** (liberdade), cada fuga com
guardas mais rápidos e menos tempo. O **nível é ajustável no
título** (tecla `A`, 1 a 3; nível maior = guardas mais rápidos
e menos tempo).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço
  ou ENTER começa pelo **teclado**; o **fogo do joystick**
  começa pelo joystick.
- **Teclado:** `A` esquerda, `L` direita, `K` sobe, `S` desce
  (também `O`/`P` para esquerda/direita); `M`, espaço ou `Z`
  é o **fogo** (mostra o estado do kit).
- **Joystick 1:** direções andam (baixo é a linha do `Q`);
  fogo mostra o kit.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `castle-colditz.wav/.cas`, `castle-colditz-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `castle-colditz-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `castle-colditz-sg6*.wav/.cas` |

Na versão CG6 a noite é azul, as muralhas são verdes, os itens
e guardas são vermelhos e o fugitivo é amarelo. Na versão SG6
a tela é toda de blocos (o pino A/S é global na porta $80, sem
misturar texto com blocos): placar e rodapé são desenhados em
letras de bloco. **O EMU1000 não renderiza SG6**; essa versão
foi conferida no harness próprio do smoke test, pelo datasheet
do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `castle-colditz.bin` | 10796 | $2B2C |
| `castle-colditz-basic.bin` | 10549 | $2D0A |
| `castle-colditz-mono.bin` | 10844 | $2B5C |
| `castle-colditz-mono-basic.bin` | 10597 | $2D3A |
| `castle-colditz-sg6.bin` | 10579 | $2A53 |
| `castle-colditz-sg6-basic.bin` | 10332 | $2C31 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca World Games → Castle Colditz está declarada acima e
  no cabeçalho do fonte: World Games não teve edição ZX81
  confirmada nas descrições públicas.
- Valores próprios desta conversão, fiéis ao núcleo do tema:
  labirinto único de 14×16 casas, kit de 5 itens em cadeia
  (chave → alicate → corda → passe → mapa), 3 guardas em
  patrulha fixa de vaivém, relógio por fuga, 3 vidas, 3 fugas
  para vencer e níveis 1–3. Não há os turnos, dados e cartas
  das versões de tabuleiro/estratégia do tema Colditz.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio; matriz do
  teclado lida direto pelo AY-3-8910, com o registrador 7
  reescrito a cada varredura; desenho incremental (só
  fugitivo, guardas e as casas atingidas).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando o nível
1→2→3→1, ajuda, início pelo teclado com 3 vidas, kit zerado e
relógio cheio, parede barrando o passo, porta sem a chave não
abrindo, fogo mostrando o kit, um piloto BFS (só observa
variáveis e aperta teclas na matriz, esperando a patrulha
passar) coletando os 5 itens, abrindo porta, arame, muro e
posto com o equipamento certo e escapando 3 vezes até a
liberdade, em máquina fresca os guardas capturando até acabar
as 3 vidas (fim de jogo), volta ao título e, em outra máquina
fresca, início pelo fogo do joystick, as 4 direções com `Q`
como baixo, fogo e fuga completa pelo joystick — **21/21
verificações em cada versão** (CG6, RG6 e SG6), com previews
de título e de jogo gerados do próprio teste e conferidos
visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
