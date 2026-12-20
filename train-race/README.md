# Train Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 76 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Mario Kart 8 Deluxe**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo
de 2017 da Nintendo para o Switch (a série começou no SNES,
também sem ZX81). O substituto é **Train Race**, da ICL na
fita **Super Programs 3** (1981/82), confirmado para o
**ZX81** (programas de 1K) e ainda não convertido neste
conjunto. Recriação original a partir das regras públicas,
sem ROM, código ou arte copiados.

## O jogo

Três trens largam da esquerda da tela e você **aposta em
qual chega primeiro** ao outro lado. O ritmo (o
"combustível") de cada trem é sorteado a cada corrida e
varia no caminho, então a liderança troca e só na bandeira
se sabe o vencedor. Acerto vale **100 pontos**. Adaptações
declaradas: partida de **cinco corridas**, placar com
recorde e três velocidades de corrida (tecla **A** no
título gira 1–3).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e confirma a
  aposta; **A/L** ou **O/P** escolhem o trem (1–3).
- **Joystick 1**: o **fogo** começa e confirma; **esquerda/
  direita** escolhem o trem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida. Ao fim de cada corrida, confirme para
  a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `train-race.wav/.cas` | `train-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `train-race-mono.wav/.cas` | `train-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `train-race-sg6.wav/.cas` | `train-race-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (aposta e as cinco
corridas pelo teclado até o fim da partida, e aposta/corrida
pelo joystick, sem pokes) e gera os previews PNG. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
