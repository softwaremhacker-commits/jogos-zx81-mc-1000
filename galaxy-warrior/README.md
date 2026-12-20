# GALAXY WARRIOR — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 41 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Moon Patrol não é ZX81

O título pedido para esta vaga era *Moon Patrol*, mas ele **não
tem edição ZX81 confirmada** nas descrições públicas: as listas
de plataformas trazem o arcade de 1982 (Irem/Williams) e portes
para Apple II, Atari 2600/5200/8-bit/ST, Commodore 64, VIC-20,
IBM PC, MSX, TI-99/4A etc., e uma versão **ZX Spectrum**
concluída mas nunca lançada — nenhum ZX81. Por isso esta vaga é
de outro clássico ZX81 confirmado e ainda não convertido neste
conjunto (conferido na lista do repositório, sem repetir nenhum
dos 160 anteriores nem os demais da sequência 41):
**Galaxy Warrior** (1981, Artic Computing, ZX81 16K), que consta
dos catálogos públicos de software Sinclair/ZX81.

Regras das descrições públicas: batalha espacial vista de cima
contra os **Klingons**; **girar a nave e disparar foguetes**
neles, **sem bater neles**; derrotados todos, usar um **buraco
de minhoca** para ir à próxima galáxia; dá para **configurar a
velocidade e se os Klingons se movem ou não**; **três naves**.

## O jogo

Arena própria de **20×15 casas** com estrelas. A nave gira em
**8 direções**, voa com propulsão (e ré) e dispara até 3
foguetes por vez na direção do bico. Klingon destruído vale
**100 pontos**; bater num Klingon perde uma das **3 naves**.
Mortos todos, o **portal** (buraco de minhoca) abre numa casa
da arena: entrar nele vale **500 pontos** e leva à galáxia
seguinte, com um Klingon a mais (4 na galáxia 1, até 8) e
Klingons mais rápidos. No título, `S` configura a **velocidade**
(1–3) e `K` liga/desliga o **movimento dos Klingons**, como nas
descrições públicas. Placar, vidas, galáxia, Klingons restantes
e recorde no cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `H` ajuda, `S`
  velocidade, `K` Klingons se movem/param.
- **Teclado:** `O`/`P` giram a nave, `I` propulsão, `A` ré,
  `M` ou espaço dispara o foguete.
- **Joystick 1:** esquerda/direita giram, cima propulsão,
  baixo (`Q`) ré, fogo dispara.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `galaxy-warrior.wav/.cas`, `galaxy-warrior-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `galaxy-warrior-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `galaxy-warrior-sg6*.wav/.cas` |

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
| `galaxy-warrior.bin` | 12834 | $3322 |
| `galaxy-warrior-basic.bin` | 12587 | $3500 |
| `galaxy-warrior-mono.bin` | 12865 | $3341 |
| `galaxy-warrior-mono-basic.bin` | 12618 | $351F |
| `galaxy-warrior-sg6.bin` | 11837 | $2F3D |
| `galaxy-warrior-sg6-basic.bin` | 11590 | $311B |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Arena própria 20×15** e movimento casa a casa, com giro em
  8 direções; as descrições públicas não detalham o tamanho da
  arena nem o passo do movimento.
- **Propulsão e ré** além do giro e do foguete das descrições:
  sem elas a nave não sairia do lugar para alcançar o portal.
- **Pontuação própria** (Klingon 100, galáxia 500): as
  descrições não trazem pontos.
- Klingons: **4 na galáxia 1, +1 por galáxia até 8**, perseguindo
  a nave pelo eixo maior com desvio ao acaso quando o movimento
  está ligado; parados quando desligado no título.
- O portal abre **ao matar o último Klingon**, numa casa ao
  acaso da arena, e a nave precisa entrar nele para avançar.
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
jogando de verdade e sem pokes: título, configuração `S`
(velocidade) e `K` (Klingons parados), ajuda, início pelo
teclado com 3 naves e 4 Klingons, foguete destruindo o Klingon
da mesma coluna (+100), giro `P`/`O`, propulsão `I` e ré `A`,
um piloto (só observa variáveis e aperta teclas na matriz)
destruindo todos os Klingons, o portal abrindo, o piloto
entrando nele para a galáxia 2 (+500, 5 Klingons), abandono com
`T` e, em máquina fresca, início pelo fogo do joystick com
Klingons se movendo na configuração padrão, giro pelo joystick,
propulsão, `Q` como baixo/ré e fogo disparando —
**26/26 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Morte por colisão e fim de jogo estão implementados mas
não foram exercitados pelo roteiro. Isso só o teste na
máquina/emulador do usuário confirma.
