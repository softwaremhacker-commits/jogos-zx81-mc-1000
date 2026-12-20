# Polaris — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 79 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Persona 3 Reload**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2024 da
Atlus para PlayStation 4/5, Xbox Series, PC e Nintendo Switch 2,
remake de Persona 3 (2006). O substituto é **Polaris**, da
Ciberne Software (Brasil, 1984), confirmado na lista pública de
jogos do ZX81 e ainda não convertido neste conjunto (slug
`polaris` ausente dos 312 jogos do repositório e das demais
pastas da sequência 79). As regras públicas do Polaris clássico:
o submarino atira mísseis para cima contra os aviões, evitando
bombas, minas lançadas por submarinos inimigos e cargas de
profundidade dos barcos, com vida extra por pontos. Recriação
original dessas regras públicas, sem ROM, código ou arte
copiados.

## O jogo

Você comanda o **submarino** sob a superfície e dispara
**mísseis** que atravessam a água contra **aviões** (100 pontos)
e **barcos** (200). Os aviões soltam **bombas**, os barcos
soltam **cargas de profundidade** e o **submarino inimigo** do
fundo persegue você e solta **minas** ascendentes (destruí-las
vale 50). Adaptações declaradas: cota de abates por nível, 3
vidas, vida extra aos 2000 pontos, três níveis de habilidade
(tecla **A** no título gira 1–3) e **dois jogadores** alternando
a cada vida perdida (tecla **2** no título alterna 1/2
jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** sobe, **Z** desce e **M** segurado
  dispara.
- **Joystick 1**: o **fogo** começa e dispara; as quatro
  direções movem o submarino (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `polaris.wav/.cas` | `polaris-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `polaris-mono.wav/.cas` | `polaris-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `polaris-sg6.wav/.cas` | `polaris-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (nível e jogadores no
título, ajuda, acerta avião e move o submarino nas quatro
direções pelo teclado até o fim das 3 vidas, e acerta e move
pelo joystick, sem pokes) e gera os previews PNG. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
