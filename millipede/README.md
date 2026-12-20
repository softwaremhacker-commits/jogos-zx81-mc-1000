# MILLIPEDE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 44 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Edição ZX81 confirmada

Existe edição ZX81 de *Millipede*, distinta do *Centipede* já
convertido neste conjunto: o pacote **Toddy Forth** (kmurta,
2011) para o ZX81 traz um *Millipede* (UDG, placa de som
compatível com ZONX-81) entre seus programas de exemplo,
conforme o catálogo público de software ZX81 da RWAP. Não é
repetição dos 172 jogos anteriores (conferido na lista do
repositório) nem dos demais da sequência 44 (Dig Dug,
Ms. Pac-Man e Stargate).

Regras das descrições públicas do *Millipede* (sequência do
*Centipede*): o arqueiro, na faixa inferior, atira para cima
num jardim de cogumelos; a cadeia desce serpenteando, desce
uma fileira e inverte ao bater em cogumelo ou parede;
segmento atingido vira cogumelo e parte a cadeia (o seguinte
vira cabeça); a **aranha** ziguezagueia na faixa do jogador
comendo cogumelos; a **abelha** desce semeando cogumelos e
leva dois tiros; a **libélula** desce em ziguezague semeando;
o **mosquito** desce na diagonal rebatendo nas paredes e, ao
morrer, sobe os cogumelos uma fileira; a **tesourinha**
envenena cogumelos e a cabeça que toca um mergulha reto até
embaixo; o **besouro** transforma cogumelos em flores
indestrutíveis e, ao morrer, desce os cogumelos uma fileira;
a **lagarta** atravessa a tela e, atingida, retarda os
inimigos; as **bombas de DDT** (até 4) explodem ao tiro
destruindo insetos, cogumelos e flores na nuvem, com pontos
triplicados; ondas de **enxame** substituem a cadeia de
tempos em tempos; ao limpar a onda, os cogumelos descem uma
fileira e entra bomba nova no alto.

## O jogo

Jardim próprio de **20×19 casas**, faixa do jogador nas 5
fileiras de baixo. A cadeia começa com **12 segmentos**
(cabeça vale **100**, corpo **10**); a cada onda um segmento
vira cabeça solta, até o ciclo recomeçar. Cogumelo leva 4
tiros e vale **1** ao sumir; cogumelo envenenado vale **5**;
flor não fura. Um inseto especial por vez, na ordem aranha
(**300/600/900** pela distância), abelha (**200**, dois
tiros — o primeiro a deixa furiosa e rápida), tesourinha
(**1000**), libélula (**500**), besouro (**300**), mosquito
(**400**) e lagarta (**100**, retarda todos por ~10 s),
liberados conforme as ondas avançam. A cada **4ª onda** vem
o enxame: 8 insetos em fila (abelhas, libélulas e mosquitos)
sem cadeia. Bomba de DDT vale **800** e a nuvem de **9×3
casas** mata com pontos **triplicados**, inclusive flores.
**3 vidas**, vida extra a cada **10000** pontos, placar com
teto de 30000. Tocar em segmento ou inseto tira uma vida e
limpa a faixa do jogador. Placar, vidas, recorde, onda e
segmentos restantes no cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `M`, espaço ou ENTER começa pelo
  **teclado**; o **fogo do joystick** começa pelo joystick.
- **Teclado:** `O`/`P` arqueiro para esquerda/direita,
  `I`/`A` para cima/baixo dentro da faixa (também
  `5`/`6`/`7`/`8`), `M` ou espaço atira (segurar repete).
- **Joystick 1:** direções movem o arqueiro (baixo é `Q`),
  fogo atira.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `millipede.wav/.cas`, `millipede-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `millipede-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `millipede-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): placar e rodapé
são desenhados em letras de bloco e cada casa tem 2×2
elementos alinhados à largura do byte semigráfico (o byte
cobre 2×3, por isso casas vizinhas na vertical dividem a cor
do byte). **O EMU1000 não renderiza SG6**; essa versão foi
conferida no harness próprio do smoke test, pelo datasheet
do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `millipede.bin` | 15575 | $3DD7 |
| `millipede-basic.bin` | 15328 | $3FB5 |
| `millipede-mono.bin` | 15626 | $3E0A |
| `millipede-mono-basic.bin` | 15379 | $3FE8 |
| `millipede-sg6.bin` | 15320 | $3CD8 |
| `millipede-sg6-basic.bin` | 15073 | $3EB6 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Jardim próprio 20×19** com faixa do jogador de 5
  fileiras; as descrições públicas não detalham o tamanho
  da vista da edição ZX81.
- **Um inseto especial por vez** (além da cadeia), na ordem
  e com os valores acima; o enxame a cada 4ª onda tem 8
  insetos em fila. A nuvem do DDT é de 9×3 casas.
- **3 vidas**, vida extra a cada 10000 e teto de placar de
  30000 são adaptações próprias; os valores de pontos
  seguem os clássicos das descrições públicas.
- Para caber nos 16 KB, os desenhos são sprites 6×6 em
  tabela, amostrados em 2×2 na versão SG6; nenhum elemento
  de regra foi cortado.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só as casas que mudam; a rolagem dos cogumelos e a nuvem
  do DDT redesenham o jardim).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, ajuda, início pelo
teclado com 3 vidas, cadeia de 12, 4 bombas de DDT e jardim
de cogumelos, cadeia se movendo, arqueiro `O`/`P`/`I`/`A`,
tiro, um piloto (só observa variáveis e aperta teclas na
matriz) alinhando com um barril e explodindo o DDT (+800),
piloto destruindo um segmento da cadeia (vira cogumelo),
aranha aparecendo como primeiro inseto especial, em máquina
fresca um piloto suicida perseguindo a cadeia na faixa do
jogador até acabarem as 3 vidas (fim de jogo), volta ao
título e, em outra máquina fresca, início pelo fogo do
joystick, arqueiro pelas direções do joystick com `Q` como
baixo e fogo atirando —
**27/27 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
