# Meteors ZX81 — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 67 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Red Dead Redemption 2**. Nas descrições públicas
consultadas não se confirmou edição para o Sinclair ZX81: é o jogo da
Rockstar lançado para PlayStation 4 e Xbox One em 2018 (PC em 2019),
sem versão para o ZX81 (1981). O substituto é um clássico confirmado
do ZX81 e ainda não convertido neste conjunto: **Meteors**, da
*Cassette 1 - Games* da Sinclair Research para o ZX81 (1981), ao lado
de Orbit, Sniper, Life, Wolfpack e Golf. A troca também está
declarada no cabeçalho da fonte.

## O jogo

Sua nave cruza o espaço quando uma **tempestade de meteoros** irrompe
sobre ela. A nave fica no topo da tela e os meteoros **sobem** em sua
direção: manobre entre eles, olhando adiante e traçando a rota. Cada
**batida** reduz o **fator warp** — inicialmente **5**, desenhado no
casco da nave — de um em um, até **zero**, quando a nave está avariada
demais para continuar. Ao fim da viagem, o placar é quantos
**anos-luz** você percorreu; desvios e recorde também são contados.

Adaptações declaradas desta recriação original (nenhuma ROM, código,
desenho ou texto do original foi copiado):

- **faixa vertical curta** de manobra (subir/descer um pouco), além
  dos lados do original;
- **escudo warp** breve no botão de fogo, com recarga longa;
- **dificuldade com Z/X** no título (densidade e velocidade da
  tempestade), que também **aperta com a distância** percorrida;
- breve invulnerabilidade piscante depois de cada batida.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da partida:

- **Teclado:** **M** (ou espaço/ENTER) começa; **O/P** lados, **I/A**
  sobe/desce na faixa, **M**/espaço escudo warp.
- **Joystick 1:** **fogo** começa e dispara o escudo; **esquerda/
  direita** manobram, **cima** sobe e **baixo** (tecla **Q** na
  matriz) desce na faixa. No MAME4droid, a opção de mapeamento
  JOYSTICK A precisa estar ligada nas configurações da máquina.
- **H** ajuda no título, **Z/X** dificuldade, **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de jogo
(**TLOAD**) e a alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS (12 fitas, geradas com `-Cz--fast`, para emulador):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `meteors-zx81.wav/.cas`, `meteors-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (`$80=$9E`) | `meteors-zx81-mono.wav/.cas`, `meteors-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `meteors-zx81-sg6.wav/.cas`, `meteors-zx81-sg6-basic.wav/.cas` |

Na versão SG6 o A/S é global na porta `$80`: a tela inteira é de
blocos, sem mistura de texto com blocos, e o placar vai em letras
de bloco. O EMU1000 não renderiza SG6; essa versão foi conferida
pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos/Cassette, digite
`TLOAD`, depois Play no Controle da Fita e aguarde (a tela fica
parada enquanto a máquina escuta). Alternativa: monte a fita
`-basic`, digite `LOAD`, Play, e depois `RUN`, rebobinando antes
de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila as seis variantes com z88dk `+mc1000`
(modo de jogo com página reinicializada, placar espelhado, IRQ
própria de 368 Hz sem encadear a da ROM, matriz de teclado pelo
AY com o registrador 7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos seis
builds.

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer os módulos Python `z80` e Pillow):
título, ajuda, dificuldade, início pelo teclado, manobra nas
quatro direções, escudo warp, anos-luz acumulando, batidas
dirigindo a nave contra os meteoros só pela matriz (sem pokes no
essencial) até o warp zero e o fim da viagem e, em máquina
fresca, início, manobra, escudo e batida pelo joystick. Os
previews `preview*.png` (título e partida das três versões) saem
desse smoke. O teste não prova carga por fita, cores exatas,
ritmo nem leitura de teclado no aparelho; isso só o teste no
MAME4droid ou no hardware confirma.
