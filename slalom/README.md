# SLALOM — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 50 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Winter Games → Slalom

A sequência 50 pedia *Winter Games*, mas **nenhuma edição ZX81
dele se confirmou** nas descrições públicas consultadas:
*Winter Games* (Epyx, 1985) saiu para Commodore 64, Apple II,
Amiga, Atari ST/2600/7800, Amstrad CPC, MSX, ZX Spectrum 48K
(U.S. Gold, 1986), IBM PC e NES, sem ZX81 (Wikipedia;
Spectrum Computing/ZXDB e Sinclair Library, que registram a
edição Spectrum 48K). No lugar entra **Slalom**, clássico de
esqui com edição ZX81 confirmada e ainda não convertido
(conferido nos slugs do repositório, nas pastas já criadas da
sequência 50 — inclusive *Castle Colditz*, reservada por outro
agente da sequência — e sem repetir os demais pedidos da
sequência: Summer Games, World Games e California Games):
programa ZX81/TS1000 descrito publicamente como um slalom
horizontal em que o jogador guia o esquiador por **seis portas**
(portões) espalhadas pela tela, subindo e descendo com as
**teclas 7 e 6** (Timex/Sinclair Computers, descrição do
programa *Slalom*; também consta de coletâneas ZX81 de 1K como
*Slalom Ski*, da Artic Computing).

## O jogo

Cinco descidas horizontais, **seis portas por descida**, como
na descrição do original. O esquiador avança sozinho; subir e
descer guia o rumo para passar pela abertura de cada porta:

- **Passar pela porta:** 100 pontos (mais 25 se estiver em
  posição de corrida).
- **Bater no poste:** queda — perde uma das **3 vidas** e a
  porta, e retoma depois dela.
- **Fechar a descida:** bônus de tempo (descida rápida vale
  mais); a próxima é mais rápida e com abertura menor.
- **Completar as 5 descidas** vence, com medalha de bronze,
  prata ou ouro pelo placar; ficar sem vidas encerra.
- **Dificuldade ajustável no título** (tecla `A`, 1 a 3):
  velocidade maior e abertura da porta menor.

O placar mostra pontos, descida, portas, vidas e tempo da
descida; o rastro do esquiador fica marcado na neve.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a dificuldade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `7` sobe e `6` desce (as teclas do original;
  também `I`/`A`); `M` ou espaço é a posição de corrida
  (mais rápido, vale bônus na porta); `O` freia e `P` acelera.
- **Joystick 1:** cima/baixo guia (baixo é a linha do `Q`),
  fogo é a posição de corrida, esquerda freia.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `slalom.wav/.cas`, `slalom-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `slalom-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `slalom-sg6*.wav/.cas` |

Na versão CG6 a neve é amarela, as montanhas azuis, os
pinheiros verdes e as portas alternam vermelho e azul. Na
versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): placar e telas são
desenhados em letras de bloco. **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `slalom.bin` | 9361 | $2591 |
| `slalom-basic.bin` | 9114 | $276F |
| `slalom-mono.bin` | 9418 | $25CA |
| `slalom-mono-basic.bin` | 9171 | $27A8 |
| `slalom-sg6.bin` | 9544 | $2648 |
| `slalom-sg6-basic.bin` | 9297 | $2826 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A descrição pública é resumida; as 5 descidas, 3 vidas,
  posição de corrida/freio, bônus de tempo e de corrida,
  medalhas e dificuldade 1–3 são valores próprios desta
  conversão, fiéis ao núcleo confirmado — slalom horizontal
  por seis portas, guiando com 7 (sobe) e 6 (desce).
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só a caixa do esquiador, a porta sobreposta e
  os dígitos do tempo/placar que mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
dificuldade 1→2→3→1, ajuda, início pelo teclado (descida 1,
3 vidas), descer com `A`, subir com `7` e descer com `6` (as
teclas do original), posição de corrida com fogo, um piloto
que só observa variáveis e aperta teclas guiando o esquiador
pelas portas das 5 descidas até vencer (30/30 portas, 4900
pontos, medalha de ouro), em máquina fresca mirar longe das
portas e bater nos postes até perder as 3 vidas, volta ao
título e, em outra máquina fresca, início pelo fogo do
joystick, descer com `Q` (baixo do joystick 1), subir com `I`
e passar portas em posição de corrida — **23/23 verificações
em cada versão** (CG6, RG6 e SG6), com previews de título e
de jogo gerados do próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
