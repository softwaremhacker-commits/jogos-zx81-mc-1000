# Thro' the Wall — CCE MC-1000

Conversão homebrew do clássico **Thro' the Wall** (Psion/Mikro-Gen,
Sinclair ZX81, 1982, pacote duplo *Thro' The Wall also Scramble*; o
mesmo clássico de raquete e bola da fita de demonstração *Horizons*)
para o CCE MC-1000, em implementação original a partir das descrições
públicas do jogo: nenhuma ROM foi baixada e nenhum código, desenho ou
som do original foi copiado. Parede, raquete, bola e sons foram
criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 08 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

O Breakout do pacote de demonstração: você move a **raquete** na base
da tela, rebate a **bola** para cima e derruba os tijolos da
**parede**. Se a bola passa pela raquete, perde uma de **três vidas**.
Como no clássico, há **escolha de velocidade da bola** no título, com
O/P: **NORMAL**, **RÁPIDA** e **SUPER** (Normal, Fast e Superfast).

- Parede de **9×6 tijolos**: a fileira de cima vale 60 pontos,
  descendo de 10 em 10 até a de baixo, que vale 10.
- A bola espera sobre a raquete no **saque** (M/espaço ou fogo
  lança); o **ângulo de saída** depende do ponto da raquete onde a
  bola bate — centro sobe reto, pontas saem bem inclinadas.
- **Fases** com desenhos de parede diferentes, em ciclo: cheia,
  xadrez com buracos, pirâmide, colunas com topo duro e fortaleza
  (borda de tijolos de **dois golpes**, miolo xadrez). Limpar a
  parede paga bônus de 100 × fase e a próxima vem com a bola um
  pouco mais rápida; a bola também acelera a cada 12 tijolos.
- Quando a bola **atravessa a parede e bate no teto**, a raquete
  **encolhe** (24 → 16) até o saque seguinte, como no Breakout de
  fliperama.
- **Vida extra a cada 3000 pontos**. Um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `thro-the-wall.wav/.cas`, `thro-the-wall-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `thro-the-wall-sg6.wav/.cas`, `thro-the-wall-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `thro-the-wall-mono.wav/.cas`, `thro-the-wall-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo azul,
fileiras de tijolos vermelhas, amarelas e verdes, paredes verdes,
raquete e bola amarelas. A **SG6** é a leitura em blocos sobre fundo
preto, no espírito dos blocos do ZX81 já coloridos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco, com os
mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar
texto com blocos** (a mistura é fiação CoCo/Dragon). Por isso
placar e mensagens da versão SG6 vão em letras de bloco, sem troca
de porta no meio do quadro. Cada célula de caractere do SG6 (2×3
blocos) tem uma cor só, então fileiras de tijolos vizinhas herdam a
cor uma da outra nas células compartilhadas (as fileiras ganham
faixas da cor vizinha). O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py thro-the-wall-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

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
joystick (não misture no meio do jogo). No título, **O/P** escolhe a
velocidade da bola.

- Teclado: **O/P** move a raquete, **M/espaço** saca a bola.
- Joystick 1: esquerda/direita move a raquete, fogo saca a bola.

## Construção e testes

Fonte único em `src/thro-the-wall.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz
lida direto pelo AY-3-8910, desenho incremental — bola e raquete
apagam só o retângulo anterior e o tijolo apaga ao cair; física da
bola em 1/16 de pixel com 4 subpassos por quadro).
`./build.sh` recompila as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS < `$4000`):
CG6 gaming 9574 bytes / `$2666`, CG6 BASIC 9327 / `$2844`;
mono gaming 9573 / `$2665`, mono BASIC 9326 / `$2843`;
SG6 gaming 9626 / `$269A`, SG6 BASIC 9379 / `$2878`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título e escolha de velocidade com O/P,
início por teclado (M) e por fogo (joystick), raquete andando com
O/P e com o joystick e a bola acompanhando no saque, saque por M e
por fogo (inclusive na velocidade SUPER), tijolo derrubado
pontuando e rebatendo a bola, raquete rebatendo com ângulo pelo
ponto de impacto, parede lateral rebatendo, teto encolhendo a
raquete, bola perdida custando vida e voltando ao saque, parede
limpa subindo de fase com desenho novo (xadrez de 40 tijolos),
vida extra aos 3000, game over e recomeço. **36/36 verificações em
cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.
