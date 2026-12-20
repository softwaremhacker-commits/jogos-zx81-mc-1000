# Rigel — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 76 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Legend of Zelda: Breath of the
Wild**, mas as descrições públicas **não confirmam edição
ZX81**: é um jogo de 2017 da Nintendo para Wii U e Switch.
O substituto é **Rigel**, de Olivier Malinur, publicado
pela Ère Informatique em novembro de 1984 para o
**ZX81 16K** e ainda não convertido neste conjunto.
Recriação original a partir das regras públicas, sem ROM,
código ou arte copiados; o mapa é próprio.

## O jogo

Com uma **nave armada**, patrulhe o planeta a partir do QG
no canto noroeste e destrua **14 bases piratas** (marcadas
com **+**) para vencer. Entrar numa base — ou ser alcançado
pela **patrulha pirata** que persegue a nave — abre o
**combate de reflexo**: atire quando a linha de mira passa
pela linha do alvo; são **3 acertos** com munição limitada
por combate. Errar fere a **tripulação** (a vida da nave) e
pode avariar o canhão (8 tiros por combate até reparar);
ficar sem munição perde o combate e recua. **Bases
pré-fabricadas** implantadas reparam a nave de graça e
chamam **ataque aéreo para o sul** (até 3 bases por raide);
**cidades** recrutam tripulação e o QG também repara.
No título, **A** escolhe o kit de equipamento (equilíbrio,
blindagem ou artilharia: tripulação, munição e bases
pré-fabricadas mudam) e **H** mostra a ajuda.

Adaptações declaradas: mapa próprio 16×14 com 21 bases,
compra de equipamentos resumida aos três kits, raides
limitados a 3 e tolerância de uma linha no tiro.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e é a ação
  (atirar no combate; implantar base ou, sobre QG/base
  própria, chamar o raide). **A/L** ou **O/P** voam para os
  lados, **K** para cima e **S** para baixo. **B** implanta
  base pré-fabricada e **R** chama o raide ao sul.
- **Joystick 1**: o **fogo** começa, atira e faz a ação; as
  direções voam (**baixo é o Q** da matriz).
- **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `rigel.wav/.cas` | `rigel-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `rigel-mono.wav/.cas` | `rigel-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `rigel-sg6.wav/.cas` | `rigel-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes: voa até uma base pirata, erra um tiro de
propósito, vence o combate de reflexo, implanta base
pré-fabricada e chama o raide ao sul) e gera os previews
PNG. Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`). O smoke não prova carga de
fita, cores exatas, ritmo nem teclado/joystick no aparelho —
isso fica para o teste no MAME4droid ou hardware real.

Preparado por Marcelo Coelho Silva.
