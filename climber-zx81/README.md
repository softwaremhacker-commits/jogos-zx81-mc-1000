# Climber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 69 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **BioShock**, mas as descrições públicas
**não confirmam edição ZX81**: BioShock é um jogo de 2007
(Windows e Xbox 360 no lançamento; depois PlayStation 3,
Mac OS X e iOS). O substituto é **Climber**, da Unicorn,
confirmado para o ZX81 em resenha da revista Sinclair
Programs: uma versão de Kong em que o jogador sobe de nível
em nível numa única tela, pulando os monstros e pegando
pontos pelo caminho, até alcançar o ponto certo no nível de
cima para passar à tela seguinte. Ainda não convertido neste
conjunto. (Um primeiro substituto cogitado, Blitz, já tinha
pasta reservada nesta mesma sequência, por isso Climber.)
Recriação original a partir dessas regras públicas, sem ROM,
código ou arte copiados.

## O jogo

Cinco andares ligados por escadas alternadas. Você começa no
térreo e precisa chegar à **porta no andar de cima**.

- Monstros patrulham os três andares do meio: **pule por cima**
  deles (+25 pontos); encostar sem estar no alto do pulo custa
  **1 vida** (3 vidas) e você volta ao térreo.
- **Moedas** valem +50 pontos (13 por tela).
- Chegar à porta completa a tela (+200) e a seguinte tem
  monstros mais rápidos. Completar a **tela 3** vence.
- Nível 1–3 (tecla `A` no título): começa na tela 1, 2 ou 3,
  com monstros mais rápidos nos níveis altos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `A`/`O`
  esquerda, `L`/`P` direita, `K` sobe a escada, `S` desce,
  `M` pula.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita
  anda, cima/baixo sobe e desce as escadas (baixo é a linha do
  `Q`) e o fogo pula.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `climber-zx81`, `climber-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `climber-zx81-mono`, `climber-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `climber-zx81-sg6`, `climber-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

Na versão SG6 a tela inteira é de blocos (o pino A/S é global na
porta `$80`, sem misturar texto com blocos): placar, painel e
mensagens vão em letras de bloco. O EMU1000 não renderiza SG6;
use essa versão no MAME4droid ou em hardware real.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos → Cassette, digite
`TLOAD` e aperte Play no Controle da Fita. Na alternativa BASIC,
monte o WAV `-basic`, digite `LOAD`, aperte Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila as três versões (z88dk `+mc1000`, modo de
jogo com IRQ própria e matriz de teclado lida direto pelo
AY-3-8910) e confere o limite de 16 KB: BSS abaixo de `$4000`
nos seis builds.

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico
(módulos Python `z80` e `pillow`), com o mesmo roteiro nas três
versões e sem pokes: título, ajuda, início por teclado e por
joystick, andar, pular, pegar moeda, subir e descer escada
(inclusive com o `Q` = baixo do joystick 1), completar a tela 1,
vencer na tela 3 e gerar os previews. O teste não prova a carga
da fita nem o ritmo/cores exatos no MAME4droid.
