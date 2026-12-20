# Valkirie — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 78 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Final Fantasy XVI**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2023 da
Square Enix para PlayStation 5, Windows e Xbox Series X/S.
O substituto é **Valkirie**, da Ciberne (Divino C. R.
Leitão, 1985), confirmado para o **ZX81** e ainda não
convertido neste conjunto. A descrição pública da época diz:
pilotar a nave Valkirie em busca de **dez castelos
perdidos**. Recriação original dessas regras públicas, sem
ROM, código ou arte copiados.

## O jogo

Pilote a nave em quatro direções e alcance os **dez
castelos perdidos**, um de cada vez (100 pontos e +20 de
energia por castelo; a seta de radar na faixa inferior
aponta para o castelo atual). Adaptações declaradas:
**guardiões** que perseguem a nave e atiram (25 pontos),
**meteoros** à deriva (10), **cristais** de energia para
recolher (+25 de energia e 15 pontos), rochas que bloqueiam
o caminho, **energia** que drena com o tempo, 3 vidas,
recorde, vitória ao achar os dez castelos e três
velocidades (tecla **A** no título gira 1–3). O laser sai
na direção para a qual a nave está virada.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A** sobe,
  **Z** desce, **O** esquerda, **P** direita e **M**
  segurado dispara o laser.
- **Joystick 1**: o **fogo** começa e dispara;
  **cima/baixo/esquerda/direita** movem a nave (baixo é o
  **Q** da matriz).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `valkirie.wav/.cas` | `valkirie-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `valkirie-mono.wav/.cas` | `valkirie-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `valkirie-sg6.wav/.cas` | `valkirie-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (atira no guardião,
alcança o primeiro castelo e move nas quatro direções pelo
teclado até o fim das 3 vidas, e o mesmo pelo joystick, sem
pokes) e gera os previews PNG. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
