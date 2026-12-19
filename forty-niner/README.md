# Forty Niner — CCE MC-1000

Conversão homebrew do clássico **Forty Niner** (Software Farm,
Sinclair ZX81 16K, 1982, de Julian Chappell), o jogo de alta
resolução da corrida do ouro de 1849, para o CCE MC-1000, em
implementação original a partir das descrições públicas do
jogo: nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado. Mineiro, ratos, cobras, gremlin e sons
foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 10 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Você é o **mineiro**: desça pelo poço, **cave a terra** e
recolha **todas as pepitas de ouro** da tela. Recolhida a
última, uma **porta** aparece na superfície; atravessá-la leva
à próxima fase, com **mais ratos e menos cobras**. No título
escolhe-se o **nível de dificuldade de 1 a 5** (O/P), como os
cinco níveis do original. Três vidas, um jogador.

- **Ratos gigantes** perseguem o mineiro pela mina: cavam a
  terra devagar, mas **correm nos túneis que você cava** — o
  caminho de volta é também o caminho deles. Ser alcançado
  custa uma vida.
- **Tocas de cobra**: quem cava (ou pisa) numa toca solta a
  cobra, que **sobe devorando tudo no caminho** até a
  superfície — ratos e mineiro. Atrair um rato sobre uma toca
  é a forma clássica de se livrar dele; fuja da coluna depois
  de soltá-la.
- **O gremlin e o monte de terra**: na superfície, o gremlin
  come o monte de terra escavada para entrar na mina. Cavar
  carrega terra (até 30, mostrada como SOLO); voltar à
  superfície deposita a carga e **reabastece o monte** (barra
  TERRA). Se o monte zerar, o gremlin entra e persegue o
  mineiro.
- **Escoras**: as galerias pré-cavadas têm escoras de madeira.
  O quinto controle **derruba a escora da frente** e provoca
  um desmoronamento na coluna dela, esmagando ratos — cuidado
  para não estar embaixo.
- Pontuação desta conversão: cavar 5, pepita 100, rato morto
  por cobra ou desmoronamento 200, bônus de fase 500 mais 5
  por ponto restante do monte. **Vida extra a cada 5000
  pontos**. A mina é uma grade de 16×13 (superfície, 11
  fileiras de mina, rocha nas laterais e no fundo), gerada a
  cada fase com galerias, escoras, pepitas e tocas.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `forty-niner.wav/.cas`, `forty-niner-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `forty-niner-sg6.wav/.cas`, `forty-niner-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `forty-niner-mono.wav/.cas`, `forty-niner-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — terra
vermelha, túneis azuis, ouro e mineiro amarelos, grama, ratos
e cobras verdes. A **SG6** é a leitura em blocos sobre fundo
preto, no espírito dos blocos do ZX81 já coloridos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco,
com os mesmos desenhos em pixel (terra preta, túnel branco).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py forty-niner-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie
a máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do
`TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes de
tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção pelo
`build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo). No título, **O/P**
escolhe o nível 1–5.

- Teclado: **Q** sobe, **A** desce, **O/P** para os lados,
  **M/espaço** derruba a escora da frente.
- Joystick 1: as quatro direções movem/cavam, **fogo**
  derruba a escora da frente.

Segurar a direção repete o passo; cavar é mais lento que andar
pelo túnel.

## Construção e testes

Fonte único em `src/forty-niner.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho incremental
por célula). `./build.sh` recompila as três versões nas duas
fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15506 bytes / `$3D92`, CG6 BASIC 15259 /
`$3F70`; mono gaming 15508 / `$3D94`, mono BASIC 15261 /
`$3F72`; SG6 gaming 15358 / `$3CFE`, SG6 BASIC 15111 /
`$3EDC`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título e nível 1–5 com O/P,
mina gerada com pepitas/tocas/escoras/ratos, início por
teclado (M) descendo o poço e cavando com solo carregado,
pepita valendo 100, M derrubando escora e desmoronando, toca
soltando a cobra que sobe sem pegar quem foge, rato pegando o
mineiro, cobra devorando rato na toca por 200, depósito de
terra reabastecendo o monte, monte zerado soltando o gremlin
que pega o mineiro, última pepita abrindo a porta e subida de
fase com bônus, vida extra aos 5000, game over e recomeço,
início por fogo (joystick) movendo, cavando e usando o fogo.
**35/35 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). Se algo sair errado, uma
foto da tela ajuda a diagnosticar.
