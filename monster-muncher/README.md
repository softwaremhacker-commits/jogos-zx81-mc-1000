# Monster Muncher — CCE MC-1000

Conversão homebrew do clássico **Monster Muncher** (labirinto tipo
Pac-Man dos micros Sinclair da época) para o CCE MC-1000, em
implementação original: nenhuma ROM foi baixada e nenhum código,
desenho, som ou labirinto do original foi copiado. O labirinto de
16×21 células, os desenhos e os sons foram criados para o hardware
do MC-1000 a partir das regras publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 06 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Coma todos os 166 pontos e as 4 pílulas do labirinto fugindo dos
quatro monstros. As pílulas dos cantos deixam o Muncher
superpoderoso por pouco tempo: os monstros ficam assustados,
fogem e podem ser comidos — e piscam quando o poder está
acabando. A fruta de bônus aparece no meio do labirinto aos 70 e
aos 140 pontos comidos da fase. O túnel lateral atravessa a tela
(os monstros andam devagar nele). Limpar o labirinto sobe de
fase, mais rápido e com poder mais curto.

Os monstros têm personalidades próprias e saem da casa central um
de cada vez: um persegue direto, um embosca à frente do Muncher,
um flanqueia espelhando a posição dele e um é tímido — persegue
de longe e foge para o canto quando chega perto. Eles alternam
ondas de perseguição e de dispersão para os cantos, invertendo o
sentido a cada troca de onda e ao comer a pílula.

Pontos: ponto 10, pílula 50, monstro comido em sequência na
mesma pílula 100/200/400/800, fruta 100 na fase 1 subindo 200
por fase (teto 900). Três vidas, Muncher extra aos 2000 pontos e
a cada 4000 depois. A direção pedida fica guardada e vira na
primeira esquina possível; meia-volta é imediata.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `monster-muncher.wav/.cas`, `monster-muncher-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `monster-muncher-mono.wav/.cas`, `monster-muncher-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `monster-muncher-sg6.wav/.cas`, `monster-muncher-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: jogo de grade pede as três leituras. A **CG6**
é a paralela colorida em pixel (fundo azul, paredes verdes
vazadas, pontos e Muncher amarelos, monstros vermelhos e
amarelos, assustados verdes piscando para amarelo). A **RG6** é
a fiel ao ZX81, preto sobre branco, com os mesmos desenhos
(monstro assustado branco com contorno e olhos pretos). A **SG6**
é a de blocos: cada célula do labirinto (8×8 lógicos) vira 4×2
elementos sobre fundo preto, paredes e pontos azuis — mesma cor
de propósito, porque cada célula de caractere do SG6 (2×3
elementos) tem uma cor só e ponto de outra cor tingiria a parede
vizinha; mesmo assim, Muncher e monstros tingem temporariamente
os blocos da parede encostada neles.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem
misturar texto com blocos** (a mistura é fiação CoCo/Dragon). Por
isso placar e mensagens da versão SG6 vão em letras de bloco, sem
troca de porta no meio do quadro. O **EMU1000 não renderiza
SG6**: a versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py monster-muncher-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte Play
no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de
novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do
joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce.
- Joystick 1: as quatro direções.

## Construção e testes

Fonte único em `src/monster-muncher.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo
do MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910, desenho incremental — o
labirinto só redesenha a célula que muda e as entidades apagam
redesenhando as células sob elas). `./build.sh` recompila as
três versões nas duas fitas. Todas cabem nos 16 KB: o fim do BSS
fica abaixo de `$4000` nas seis fitas (pior caso, SG6 BASIC,
`$3D3D`).

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
comer pontos e mover nos quatro sentidos nos dois modos, parede
que para e esquina que vira, pílula de poder com sequência de
monstros 100/200, volta para a casa e expiração do poder, fruta
que aparece e é comida, túnel lateral, saída escalonada e
perseguição dos monstros, vida extra aos 2000, fase limpa
subindo de nível, morte, game over e recomeço.
**37/37 verificações em cada versão** (CG6, mono RG6 e SG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do
MAME renderiza o modo). Se algo sair errado, uma foto da tela
ajuda a diagnosticar.

Limites conhecidos: um jogador (sem os dois jogadores alternados
nem a escolha de nível de habilidade das descrições da época);
monstro comido volta direto para a casa e espera para sair, sem
a animação dos olhos retornando; o labirinto é o mesmo em todas
as fases, mudando velocidade, tempo de poder e valor da fruta.
