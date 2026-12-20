# Space Mission — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 109 do conjunto **ZX 81 - MC 1000**. A pasta
reservada guarda o nome do substituto indicado
(`terror-daktil-4d`); o jogo convertido é o
**Space Mission** (slug `space-mission`), pela troca
declarada abaixo.

## Troca declarada

O título pedido era **Painkiller**, sem edição ZX81.
O substituto indicado, **Terror-Daktil 4D**
(Melbourne House, 1983), também **não tem edição
ZX81 confirmada**: as descrições públicas consultadas
o registram para o **ZX Spectrum 48K** (revistas da
época e catálogos: canhão contra pterodáctilos que
mergulham em formação, sobreviver seis dias até o
resgate — jogo de Spectrum, não de ZX81). Sem edição
ZX81, ele não foi convertido.

O substituto convertido é **Space Mission**, com
edição ZX81 confirmada em descrições públicas:
*Sinclair Programs*, agosto de 1983, de G. B. Duncan,
para **ZX81 16K** (também listado nos catálogos como
Gem Software, 1982, ZX81 16K). A mecânica descrita:
**coletar os satélites acima**; em cada viagem há
dois, o **mais alto é facilmente alcançável** e o
**mais baixo é fugidio**, com **pontos extras por
pousar corretamente na plataforma de lançamento**.
Título e slug `space-mission` conferidos com
`grep -i` contra as pastas do repositório (430
títulos) e contra o `CATALOGO-ZX81.md`: ausentes dos
dois (`super-space-mission`, da sequência 31, é outro
título, da Richard Shepherd). Recriação original a
partir da descrição pública, sem ROM, código ou arte
copiados; física, combustível, meteoros, valores e
ritmo são adaptação declarada.

## O jogo

Você pilota a nave a partir da plataforma, com
**empuxo e gravidade**: colete os **dois satélites**
de cada viagem — o alto vale **100 pontos** e o
baixo, que foge na horizontal, vale **250** — e
**pouse de volta na plataforma**, devagar e centrado,
para ganhar **200 pontos mais bônus de combustível**
e abrir a viagem seguinte (mais meteoros, menos
combustível). Pousar certo sem os dois satélites
reabastece e permite decolar de novo; pouso ruim,
fora da plataforma ou rápido demais, e bater num
**meteoro** custam uma das **3 naves**. O
**combustível é limitado** (o placar mostra em
dezenas): cada empuxo consome, e o freio consome 5.
No título escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (gravidade, meteoros e
combustível), **Z** combustível normal ou **extra** e
**2** empuxo de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **I/Q/O/P** aplicam empuxo
  (cima/baixo/esquerda/direita), **M** freia.
  Começa com **M**, espaço ou ENTER.
- **Joystick 1**: direções aplicam empuxo (o **Q**
  da matriz é o baixo do joystick 1) e o **fogo**
  freia. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `space-mission.wav/.cas` | `space-mission-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `space-mission-mono.wav/.cas` | `space-mission-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `space-mission-sg6.wav/.cas` | `space-mission-sg6-basic.wav/.cas` |

Na colorida, céu azul, nave e plataforma amarelas,
satélite alto vermelho e baixo verde; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é
preto e a cena vai em blocos coloridos, com o placar
em letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2EB8`/`$3096`, RG6
`$2ED5`/`$30B3`, SG6 `$3075`/`$3253` (gaming/BASIC);
binários de 11.457 a 12.149 bytes.
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado I/Q/O/P
dirigindo e M freando, bot piloto que coleta o
satélite alto, pausa, viagem completa no fácil com
combustível extra coletando os dois satélites e
pousando na plataforma subindo de nível, três pousos
ruins até o fim do jogo e o mesmo pelo joystick 1,
com Q=baixo e fogo freando) e gera os previews PNG:
**33/33 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real
(a SG6, em especial, não tem teste em hardware).
Também não foram conferidos os detalhes finos do
original além da descrição pública (física,
combustível, meteoros, valores e ritmo aqui são
adaptação).

Preparado por Marcelo Coelho Silva.
