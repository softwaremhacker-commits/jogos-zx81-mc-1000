# Munchees — CCE MC-1000

**Troca declarada.** O título pedido para a sequência
35, *The Sorcerer*, **não teve edição ZX81 confirmada**
em descrições públicas: as buscas só encontram
*Sorcerer's Castle* e *Sorcerer's Island* (ambos já
convertidos neste conjunto, sequências 07 e 12) e o
*Sorcerer* da Infocom (1984), sem versão ZX81. O
substituto é **Munchees**, clássico confirmado do
**ZX81 16K** pela **Quicksilva** (1983, autor A. Laird),
ainda não convertido. As descrições públicas registram
as regras: labirinto de pontos para limpar comendo
todos, **1 a 4 fantasmas à escolha do jogador**, **3
Munchees** (vidas), **power pills** que permitem comer
os fantasmas por instantes, **portas laterais** (túnel),
**fruta**, **Munchee extra** por pontuação, **recorde**
e **velocidade crescente**. Fontes públicas consultadas:
<https://techplay.gg/games/munchees>,
<https://www.zx-spectrum-archive.uk/titles/27477-galaxians-gloops>
(resenha da Sinclair User citada no catálogo: Munchees
para o ZX81 16K, escolha do número de fantasmas) e
<https://archive.org/stream/Personal-Computer-News/PersonalComputerNews003-01Apr1983_djvu.txt>
(anúncio da Quicksilva: 1 a 4 fantasmas, 3 Munchees,
power pills, portas laterais, fruta, recorde, Munchee
extra, velocidade crescente).

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
o labirinto, os desenhos e os sons foram criados para
o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 35 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você é o Munchee amarelo num labirinto de **151 pontos**
(147 pontos comuns e 4 power pills nos cantos). Coma
todos para limpar o labirinto e passar ao nível
seguinte, mais rápido. No título, as teclas **1–4**
escolhem quantos **fantasmas** caçam você (padrão 4);
eles saem um a um do centro e cada um caça do seu
jeito — direto, emboscando à frente, flanqueando e
recuando quando você chega perto — alternando fases de
caça e de dispersão para os cantos. Toque de fantasma
custa um dos **3 Munchees**.

A **power pill** inverte a caça por instantes (o tempo
encurta a cada nível): os fantasmas fogem e podem ser
comidos em cadeia por **200/400/800/1600**; os olhos
voltam ao centro e o fantasma renasce. Ponto vale
**10**, power pill **50**, limpar o labirinto **500**.
As **portas laterais** da fileira central são um túnel:
sai de um lado, entra pelo outro. A **fruta** aparece
no centro depois de 40 e de 100 pontos comidos e vale
bônus crescente com o nível (200 a 500). Aos **10000
pontos** ganha-se um **Munchee extra** (uma vez por
partida). O recorde fica guardado só na sessão. A
velocidade dos fantasmas cresce com o nível: no nível
1 eles andam a 3/4 do seu ritmo, no nível 2 a 7/8 e do
nível 3 em diante no mesmo ritmo.

Adaptações declaradas: as descrições públicas não
detalham pontuação, disposição do labirinto nem o
comportamento exato dos fantasmas — os valores acima,
o labirinto 15×19, as personalidades dos fantasmas, a
fruta aos 40/100 pontos, o extra aos 10000 e a
progressão de velocidade são escolhas desta conversão.
O ZX81 não tinha som; os efeitos pelo AY-3-8910 são
acréscimo desta versão. Note que o conjunto já tem
outros jogos de labirinto do ZX81 (Puckman, Gobbleman,
Monster Muncher, Super Glooper); este é o da Quicksilva
com a escolha de 1 a 4 fantasmas.

## Controles

Quem começa escolhe o modo: no título, **1–4** (ou
**G**, que gira) escolhem o número de fantasmas,
**M**/espaço/ENTER começam pelo **teclado** e o **fogo**
do joystick começa no modo **joystick** (não misture os
dois no meio da partida; **Q** é o baixo do joystick 1).

- Teclado: **5** esquerda, **6** baixo, **7** cima,
  **8** direita (como as teclas de cursor do ZX81). O
  Munchee segue andando na direção escolhida; a nova
  direção vale na próxima esquina livre.
- Joystick 1: direções movem; fogo só começa no título.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/munchees.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `munchees.wav/.cas`, `munchees-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `munchees-mono.wav/.cas`, `munchees-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `munchees-sg6.wav/.cas`, `munchees-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e o labirinto em pilares de
bloco, mais grosseiro que nas outras versões. O
**EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 14121 B / $3829 (BASIC 13874 B / $3A07);
mono 14155 B / $384B (BASIC 13908 B / $3A29);
SG6 14696 B / $3A68 (BASIC 14449 B / $3C46).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as caixas dos personagens são
restauradas e redesenhadas a cada quadro).

## Como carregar

Copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`. Inicie a máquina até o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa BASIC: monte o arquivo
`-basic`, digite `LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Testes

`tests/smoke_z80.py` roda o binário gaming num
emulador Z80 com AY, porta $80 e interrupt de 368 Hz
simulados, digitando de verdade na matriz, com o mesmo
roteiro nas três versões: título, escolha de 2
fantasmas, ajuda, partida pelo teclado, movimentos nas
quatro direções comendo pontos, parede bloqueando,
porta lateral envolvendo para o outro lado, power pill
assustando os fantasmas, fantasma assustado comido
virando olhos, morte e renascimento, fruta de bônus,
Munchee extra aos 10000, último ponto limpando o
labirinto e avançando o nível, pausa, abandono, fim de
jogo e, em máquina fresca, escolha de 3 fantasmas e
joystick (fogo começa, I/Q/Y/1 movem, ENTER pausa).
Resultado: **34/34 verificações em cada versão** (CG6,
RG6/HGR e SG6).

Isso não prova: carregamento real da fita, cores e
ritmo exatos, leitura do teclado/joystick no aparelho
nem a renderização SG6 fora do harness — falta o teste
no MAME4droid/hardware. As previews (`preview*.png`)
saíram do harness de teste.

## Reconstruir

`./build.sh` recompila as seis fitas com o z88dk
(`+mc1000`) e confere o BSS de cada uma.
