# MISSION OF THE DEEP — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 60 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: X-COM: UFO Defense → Mission of the Deep

O pedido era **X-COM: UFO Defense**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: X-COM (1994,
também *UFO: Enemy Unknown*) saiu para DOS, Amiga, Amiga CD32 e
PlayStation — sem ZX81. Por isso houve **troca** para um clássico
ZX81 confirmado ainda não convertido: **Mission of the Deep**
(Macronics, ZX81 de 16K, 1981, de Don Priestley; a fita consta
hoje como MIA — não localizada — nas listas públicas), cujo slug
`mission-of-the-deep` estava livre nos slugs do repositório e na
pasta da sequência 60.

Nas descrições públicas (lista de jogos do ZX81, página do autor
e resenha da época na *Popular Computing Weekly*, que fala em
chegar ao fundo), **Mission of the Deep** é um jogo de descida
ao fundo do mar. É esse núcleo — pilotar o submersível pela
caverna até o fundo — que esta conversão recria, com regras
próprias declaradas abaixo, já que a fita original está MIA e
não há descrição detalhada das regras.

## O jogo

- **Caverna:** grade própria de 16×18 casas, 3 cavernas que se
  alternam a cada profundidade, com 35–39 tesouros, 4 bolhas de
  ar, minas e a escotilha no fundo.
- **Objetivo:** recolher todos os tesouros (50 pontos cada) para
  abrir a escotilha do fundo e descer à profundidade seguinte
  (+500), com tubarões mais rápidos e menos ar.
- **Tubarões:** 3 patrulham na horizontal e matam no contato;
  **minas** também matam no contato.
- **Ar:** limitado (cerca de 45 s no nível 1, menos nos níveis
  2–3 e nas profundidades maiores); cada bolha repõe ar e vale
  25 pontos. Sem ar, perde uma vida.
- **Torpedo:** o fogo lança um torpedo na direção do
  submersível; destrói mina (100 pontos) ou tubarão (200, que
  volta à patrulha).
- **Vidas:** 3; perder as três encerra o jogo com o resumo
  (tesouros, alvos, profundidade e total).
- **Nível:** 1–3, tecla `A` no título (tubarões mais rápidos e
  menos ar).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` esquerda, `L`/`P` direita, `K` sobe,
  `S` desce, `M` torpedo.
- **Joystick 1:** direções movem, fogo lança o torpedo.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `mission-of-the-deep.wav/.cas`, `mission-of-the-deep-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `mission-of-the-deep-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `mission-of-the-deep-sg6*.wav/.cas` |

Na versão CG6 a água é azul, as rochas e bolhas são verdes, o
submersível e os tesouros são amarelos e tubarões, minas e a
escotilha fechada são vermelhos (aberta, fica amarela). Na
versão SG6 a tela é toda de blocos (o pino A/S é global na porta
$80, sem misturar texto com blocos): placar, painel e mensagens
são desenhados em letras de bloco. **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `mission-of-the-deep.bin` | 12221 | $30BD |
| `mission-of-the-deep-basic.bin` | 11974 | $329B |
| `mission-of-the-deep-mono.bin` | 12260 | $30E4 |
| `mission-of-the-deep-mono-basic.bin` | 12013 | $32C2 |
| `mission-of-the-deep-sg6.bin` | 12090 | $303A |
| `mission-of-the-deep-sg6-basic.bin` | 11843 | $3218 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca X-COM: UFO Defense → Mission of the Deep está
  declarada acima e no cabeçalho do fonte: X-COM não teve edição
  ZX81 confirmada nas descrições públicas.
- Como a fita original está MIA e as descrições públicas não
  detalham as regras, os valores são próprios desta conversão:
  cavernas 16×18, 35–39 tesouros, 3 tubarões em patrulha, minas,
  ar limitado com bolhas de reposição, torpedo pelo fogo,
  escotilha que só abre sem tesouros, 50/25/100/200/500 pontos,
  3 vidas e nível 1–3. Mantido das descrições públicas: o tema
  da descida ao fundo do mar em caverna, no ZX81 de 16K.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as casas do submersível, dos tubarões,
  do torpedo e o painel redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **caverna com tesouros, ar e 3 vidas**,
**L movendo o submersível**, **fogo lançando torpedo e
destruindo a mina**, **A recolhendo tesouro**, **K/S subindo e
descendo**, **parado perdendo uma vida**, em máquina fresca
**as 3 vidas perdidas encerrando o jogo** e volta ao título e,
em outra máquina fresca, início pelo fogo do joystick, movimento,
torpedo destruindo a mina, tesouro recolhido e sobe/desce (I/Q) —
**22/22 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
