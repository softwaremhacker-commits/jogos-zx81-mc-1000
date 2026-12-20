# London Bridge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 99 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Warhammer 40,000: Dawn of War IV**,
RTS da King Art Games / Deep Silver para Windows PC via
Steam (2026 nas descrições públicas) — não há edição ZX81
dele. O substituto é **London Bridge**, jogo de ponte de
pedras para ZX81/TS1000 com 16K publicado em 1983
(descrição pública da Timex/Sinclair): grade de 5 colunas
por 10 fileiras de pedras numeradas de 1 a 5, atravessar
até a outra margem; a cada turno o computador anuncia um
número e uma pedra desse tipo está para cair — pisar nela
é arriscar, jogar seguro é pisar em outro número; pontos
10 por passo à frente, 20 de lado e 50 para trás,
triplicados no risco, recorde de 1.700. Slug
`london-bridge` ausente dos títulos do repositório e do
catálogo (`grep -i`; só "Bridge Software" como editora de
outro jogo) e reservado nesta sequência, sem colisão com
as pastas já presentes. Recriação original a partir de
descrições públicas, sem ROM, código ou arte copiados.

## O jogo

Você começa na margem de baixo e precisa **atravessar a
ponte** de pedras numeradas de **1 a 5** (5×10). A cada
turno o cabeçalho anuncia o **número-perigo** (pedras
destacadas): pisar numa pedra desse número é **arriscar**
— se ela aguentar, os pontos do passo **triplicam**; se
cair, você perde uma vida, a pedra vira **buraco**
intransponível e você volta à margem inicial. Passo à
**frente vale 10, de lado 20 e para trás 50** (diagonais
valem pelo componente frente/trás), então voltar
arriscando é o caminho para passar do **recorde de
1.700**. Adaptações declaradas: chance de queda por
nível (tecla **A** no título: 1/4, 1/3 ou 1/2; 3 vidas,
2 no nível 3), limite de movimentos antes de a maré
subir (40/35/30 por nível), margens sem pontos, bônus de
travessia de 500 mais movimentos e vidas restantes,
esperar um turno para sortear novo perigo e **dois
jogadores** alternando a travessia inteira (tecla **2**
no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **A** passo à frente, **Z** passo para
  trás, **O/P** passos de lado; combine (A+O, A+P, Z+O,
  Z+P) para as diagonais. **M** (ou espaço/ENTER) começa
  e, durante o jogo, espera um turno.
- **Joystick 1**: direções (inclusive diagonais) dão os
  passos — **baixo** (o **Q** da matriz) é o passo para
  trás — e o **fogo** começa e espera um turno.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `londonbridge.wav/.cas` | `londonbridge-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `londonbridge-mono.wav/.cas` | `londonbridge-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `londonbridge-sg6.wav/.cas` | `londonbridge-sg6-basic.wav/.cas` |

Na colorida, rio azul com pedras coloridas numeradas e
perigo com borda contrastante; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81, com as
pedras-perigo invertidas em preto (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a cena vai
em blocos coloridos, com o valor de cada pedra em pontos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a cada
varredura) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$2AAB`/`$2C89`, RG6 `$2C67`/`$2E45`, SG6
`$2CD2`/`$2EB0` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, espera, passo à frente, bot
sem pokes atravessando a ponte fugindo do número-perigo
e fim de partida — pelo teclado e pelo joystick, com
Q=baixo passo para trás) e gera os previews PNG:
**22/22 verificações nas três versões**, com travessia
completa do bot nos dois controles. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
