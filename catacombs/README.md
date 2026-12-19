# Catacombs — CCE MC-1000

Conversão homebrew do clássico **Catacombs** (1981, J.K. Greye,
Sinclair ZX81) para o CCE MC-1000, em implementação original: nenhuma
ROM foi baixada e nenhum código, desenho ou som do original foi
copiado. Masmorra, letras e sons foram criados para o hardware do
MC-1000 a partir das regras publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 03 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Sozinho nas catacumbas: quanto ouro você encontra e quanto tempo
sobrevive antes de morrer de fome ou um monstro pegar você? Cada
nível é gerado ao acaso — até 9 salas ligadas por passagens — e só se
revela onde você já esteve: a sombra do mapa cresce sobre o vazio
inexplorado. No topo, dois números: **FORÇA**, que cai em tempo real
(1 por segundo) parado ou andando e só volta comendo comida (**F**)
ou vencendo monstros, e **OURO** (**$**), a pontuação.

Monstros por letra — **O** orc, **T** troll, **M** minotauro,
**D** dragão e, nos níveis fundos, **P** fantasma, que atravessa
parede — perseguem você e trocam golpes automaticamente ao encostar.
Dá para fugir (eles perseguem), lutar andando contra eles ou escavar
a parede para escapar ou achar comida. Armadilhas escondidas ferem e
prendem por alguns segundos, com a força caindo. Cada nível tem uma
saída (**X**, os degraus que monstro não cruza) para o nível
seguinte, mais fundo, com mais monstros (4 a 7) e mais fortes.
Níveis infinitos: sair vivo de cada um é o objetivo; força zero é
morte, e o ouro acumulado é o recorde a bater.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Fiel-colorida SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `catacombs-sg6.wav/.cas`, `catacombs-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6 256×192, branco sobre preto, porta `$80=$9E` | `catacombs-mono.wav/.cas`, `catacombs-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `catacombs.wav/.cas`, `catacombs-basic.wav/.cas` | `preview.png`, `preview-title.png` |

Escolha de vídeo: masmorra de grade pede as duas leituras coloridas.
O **SG6 é a versão fiel já colorida** — cada célula da masmorra
(32×21) é 2×2 elementos na grade de blocos do ZX81, com vazio
inexplorado azul, chão preto, parede vermelha, jogador e ouro
amarelos, comida e monstro verdes e saída em xadrez amarelo. A
**monocromática RG6** é a fiel ao original: vazio branco, salas
pretas reveladas, parede pontilhada e letras F/$/O/T/M/D/P/X em
branco. A **CG6** é a paralela colorida em pixel: vazio azul, chão
verde, parede e monstro vermelhos, jogador/ouro/comida/saída
amarelos. SG4 não foi usado: com 64×32 blocos ele achataria as 21
fileiras da masmorra mais o placar.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global** na
porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso placar
(F=força, O=ouro, N=nível) e mensagens da versão SG6 vão em letras de
bloco, sem troca de porta no meio do quadro. Cada célula de caractere
do SG6 (2×3 blocos) tem uma cor só. O **EMU1000 só renderiza SG4**: a
versão SG6 nele aparece como SG4; ela foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py ... sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela
fica parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce.
- Joystick 1: direções.
- Combinações dão as 8 direções (diagonais, como as teclas 1–8 do
  original).
- **M/espaço ou fogo + direção** escava a parede (o SHIFT+5–8 do
  original), custando 5 de força.
- Andar contra o monstro luta; encostado, os golpes trocam sozinhos.

## Construção e testes

Fonte único em `src/catacombs.c` (as três variantes por `-DMONO` /
`-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do MC-1000
(IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910, desenho incremental — só a célula que muda é
redesenhada). `./build.sh` recompila as três versões nas duas fitas.
Binários de 14,3–15,8 KB, BSS terminando antes de `$4000` nas três
variantes (cabe na máquina de 16 KB).

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
nível gerado (salas, comida, ouro, armadilhas, monstros, saída longe
da entrada), mapa quase todo inexplorado, força caindo parado, 4
sentidos + diagonal com o mapa crescendo, comida/ouro/armadilha,
parede barrando e escavação custando força, monstro perseguindo,
golpeando e morrendo, fantasma atravessando parede, monstro sem
pisar na saída, sair pelo X subindo de nível, morte por força zero,
fim de jogo e recomeço. **33/33 verificações em cada versão** (CG6,
SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

Limites conhecidos: movimento de célula em célula; gerar e desenhar
cada nível leva cerca de 1–2 segundos (o original levava cerca de 2
minutos); a perseguição do monstro é gulosa (ele pode ficar preso
atrás de uma parede, como nos jogos da época — o fantasma, não);
armadilha não tem o enigma de adivinhar o número do original, ela só
fere e prende; um jogador.
