# Peloponnesian War — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 81 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Stellar Blade**, jogo de
2024 para PlayStation 5 e Windows — não há
edição ZX81 dele. O substituto é **Peloponnesian
War** (M.C. Lothlorien, 1982/83), confirmado para
o **ZX81 com 16K** (o manual da fita diz
"COMPUTER: ZX 81 16K") e ainda não convertido
neste conjunto (slug `peloponnesian-war` ausente
dos 320 títulos do repositório e das demais
pastas da sequência 81). A descrição pública diz
que é o jogo de guerra entre Atenas e Esparta de
431 a 404 a.C., com o jogador do lado ateniense,
usando diplomatas, forças navais e comandantes
para garantir o apoio de aliados antes da
batalha final campal, com três níveis e os
exércitos mostrados em proporção com as letras
H (hoplitas), P (peltastas), A (arqueiros) e C
(cavalaria). Recriação original dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Mapa da Grécia com 14 cidades-estado e um cursor.
Cada ação consome **um ano**, de 431 até 404 a.C.:
cidade **neutra** vira aliada por diplomacia
(custa tesouro e um enviado), **Atenas** treina
tropas e navios, cidade **aliada** paga tributo,
cidade **espartana** pode ser tomada à força se
Atenas estiver forte o bastante, e agir sobre
**Esparta** dispara a **batalha final**, com as
fileiras H/P/A/C dos dois exércitos em proporção
à força de cada um. Esparta recruta todo ano e
de tempos em tempos ganha um aliado neutro; a
peste de 430 a.C. enfraquece Atenas. Adaptações
declaradas: o mapa de cidades, os números de
força/tesouro/enviados e os eventos acima. Sem
vitória até 404 a.C., Atenas cai. Três níveis de
habilidade (tecla **A** no título gira 1–3).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e age
  na cidade do cursor; **O** esquerda, **P**
  direita, **A** cima e **Z** baixo movem o cursor.
- **Joystick 1**: o **fogo** começa e age;
  **esquerda/direita/sobe/desce** movem o cursor
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda e **A** gira o
  nível. **T** volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `peloponnesian-war.wav/.cas` | `peloponnesian-war-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `peloponnesian-war-mono.wav/.cas` | `peloponnesian-war-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `peloponnesian-war-sg6.wav/.cas` | `peloponnesian-war-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só, o
mar é preto e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
por turno) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível no título,
ajuda, cursor nos dois eixos, treino em Atenas, diplomacia
em Argos/Megara/Macedônia e batalha final vitoriosa em
Esparta pelo teclado, e a mesma campanha pelo joystick, com
Q=baixo) e gera os previews PNG. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
