# Trojan Dragon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 83 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Metaphor: ReFantazio** (Atlus, 2024,
PlayStation 4/5, Xbox Series X|S e PC) — não há edição ZX81
dele. O substituto é **Trojan Dragon** (Fawkes Computing,
1983, na fita *Gamestape 1*), confirmado para o **ZX81 com
16K** e ainda não convertido neste conjunto (slug
`trojan-dragon` ausente dos 328 títulos do repositório e
reservado nesta sequência). Recriação original do gênero
público (defesa de castelo), sem ROM, código ou arte
copiados.

## O jogo

O bruxo manda seus homens em duas direções: pela **ponte
levadiça** e pelo dorso do **dragão de madeira**, rumo às
ameias. Baixe a ponte para os **reforcos aliados** (de
bandeira) entrarem no castelo e levante-a para os
**inimigos** (de elmo) caírem no fosso; ao mesmo tempo,
mova o **arqueiro** pelas ameias e derrube flechas nos
escaladores do dragão. Adaptações declaradas: cota de
aliados por cerco (4 no nível 1, crescendo até 7; 30
pontos por aliado que entra, 20 por inimigo no fosso, 25
por escalador derrubado, 100 mais o tempo restante pelo
cerco vencido), tempo por vida (75/60/45 s conforme a
habilidade), homens mais frequentes e rápidos nos cercos
seguintes, 3 vidas por jogador, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu cerco e sua
cota. Inimigo que entra pelo portão, escalador que toma
as ameias ou tempo esgotado custa uma vida; os aliados já
admitidos ficam. Aliado derrubado no fosso ou pela flecha
não custa vida, mas não conta para a cota.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  movem o arqueiro (segurando anda), **A** levanta a
  ponte, **Z** baixa a ponte e **M** derruba a flecha.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem o arqueiro, **sobe** levanta
  a ponte e **desce** baixa (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `trojan-dragon.wav/.cas` | `trojan-dragon-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `trojan-dragon-mono.wav/.cas` | `trojan-dragon-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `trojan-dragon-sg6.wav/.cas` | `trojan-dragon-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, homens e flecha pelo relógio de ticks para o
ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$362B`/`$3809`,
RG6 `$3652`/`$3830`, SG6 `$3709`/`$38E7` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, arqueiro nos dois sentidos, ponte sobe e
desce, flecha, defesa do cerco com ponte e flecha até
vencer o nível pelo teclado, fim das 3 vidas sem pokes, e
o mesmo pelo joystick, com Q=baixo) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
