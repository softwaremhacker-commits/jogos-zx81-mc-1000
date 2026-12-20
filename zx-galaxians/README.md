# ZX Galaxians — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 118 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Moon Cresta** (shooter de naves
em formação), mas não se confirmou edição ZX81
dele: as descrições públicas listam o arcade da
**Nichibutsu (1980)** e as conversões da
**Incentive Software (1985)** para ZX Spectrum,
Commodore 64, Amstrad CPC, Dragon 32 e BBC
Micro — sem ZX81 (Wikipedia, MobyGames e
LaunchBox concordam na lista de plataformas).
O `grep -i cresta` no `CATALOGO-ZX81.md`
encontrou só o registro de uma troca anterior
("Invasion Force (Moon Cresta não é ZX81)") e o
`repo/` não tem nenhum slug com "cresta".

Entrou, no lugar, **ZX Galaxians**, shooter de
formação com edição ZX81 confirmada: **Artic
Computing, 1982, ZX81 16K** (Sinclair Library/
Spectrum Computing e Timex/Sinclair Computers:
formação de alienígenas que quebra e mergulha
no canhão, bombas, 4 vidas indicadas no placar,
recorde com nome; resenhas da época falam dos
mergulhos em formações aleatórias, das bombas,
das 4 vidas e dos reforços que chegam quando a
formação está quase limpa). É o ZX-Galaxians da
Artic, distinto do Galaxians da Quicksilva já
convertido na sequência 01 deste conjunto. Slug
`zx-galaxians` conferido contra o
`CATALOGO-ZX81.md` e o `repo/`: ausente dos
dois. A pasta reservada `moon-cresta/` foi
renomeada para `zx-galaxians/`.

Recriação original a partir das descrições
públicas, sem ROM, código ou arte copiados.
Adaptações declaradas: comandante com duas
escoltas na fileira do topo, pontos em dobro no
mergulho, reforços uma vez por onda (4 aves nas
fileiras de baixo quando restam 6 ou menos),
placar no topo (no original, à direita), opções
de dificuldade/vidas/velocidade no título, vida
extra a cada 2000 pontos e ritmo/valores são
desta conversão. Textos do jogo em pt-BR sem
acentos.

## O jogo

A formação de aves alienígenas em V balança no
topo da tela, sem descer — quem ataca é o
**mergulho**: membros quebram a formação e
descem em curva atrás do canhão, soltando
bombas, e voltam pelo topo à vaga deles. O
**comandante** fica no centro da fileira de
cima, entre duas escoltas, e vale bônus (60 na
formação, 200 mergulhando). Abate na formação
vale 30/20/20/10/10 por fileira; **no mergulho
vale o dobro**. Um tiro por vez; tiro e bomba
se anulam. Perde vida por bomba ou por colisão
com quem mergulha — não há escudos nem pouso.
Quando a formação fica rala, **reforços**
chegam uma vez por onda. Limpar a onda abre
outra, com mergulhos e bombas mais frequentes.
No título: **A** dificuldade
**FÁCIL/NORMAL/DIFÍCIL** (formações de 15, 24 e
35 alienígenas, 1 a 3 mergulhos simultâneos),
**Z** vidas **4/6** (4 é o original) e **2**
velocidade do canhão **1 a 4**. **H** mostra a
ajuda.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** move o canhão, **M**
  atira, **ENTER** pausa (ENTER retoma) e **T**
  volta ao título. Começa com **M**. O **Q** não
  é usado no teclado: é o baixo do joystick 1.
- **Joystick 1**: esquerda/direita move, o
  **fogo** atira; cima/baixo (Q) sem uso, jogo
  horizontal. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `zx-galaxians.wav/.cas` | `zx-galaxians-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `zx-galaxians-mono.wav/.cas` | `zx-galaxians-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `zx-galaxians-sg6.wav/.cas` | `zx-galaxians-sg6-basic.wav/.cas` |

Na colorida, céu azul, aves vermelhas e verdes
em V, comandante e canhão amarelos; na fiel
mono, aves, canhão e placar pretos sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e
aves, canhão, bombas e placar vão em blocos
coloridos, com letras e dígitos em blocos. Na
SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos célula a célula) e o
**EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura e desenho
incremental — só entidades na posição anterior
e a formação quando anda, quando um membro
sai/volta do mergulho ou quando um cai) e
confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$3A95`/`$3C73`, RG6 `$3ABE`/`$3C9C`,
SG6 `$3CF7`/`$3ED5` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes, só leitura de variáveis
(opções A/Z/2 valendo no jogo — formação de 24
no normal e 15 no fácil, 4/6 vidas —, ajuda,
teclado O/P e M atirando, mergulho lançado,
bot abatendo alienígena e pontuando,
comandante presente, pausa e volta, **onda
completa** limpa no fácil com 6 vidas incluindo
os reforços, parado sob bombas e mergulhos
perdendo as 4 vidas até o fim, e o mesmo pelo
joystick 1, com Q=baixo sem mover o canhão e
fogo abatendo) e gera os previews PNG:
**29/29 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste no MAME4droid ou em hardware real, e
a versão SG6 não teve teste em hardware (o
EMU1000 não a renderiza). Também não foram
conferidos os detalhes finos do original além
das descrições públicas; comandante/escoltas,
pontos em dobro no mergulho, reforços, opções
e vida extra aqui são adaptação declarada. Na
SG6 as letras de bloco são menos legíveis que
nas outras versões e as fileiras da formação
ficam encostadas.

Preparado por Marcelo Coelho Silva.
