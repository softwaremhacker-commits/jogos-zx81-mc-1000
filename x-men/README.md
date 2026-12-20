# X-Men — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 90 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Deltarune** (Toby Fox, 2018,
GameMaker; Windows/macOS e consoles) — não há edição
ZX81 dele. O substituto é **X-Men** (Amba Software,
1982), confirmado para o **ZX81 16K** na lista de jogos
do ZX81 e no Sinclair Library. Slug `x-men` ausente dos
356 títulos do repositório e reservado nesta sequência.
Recriação original, sem ROM, código ou arte copiados.

## O jogo

O **herói mutante** atravessa a sala de perigo atrás dos
**alunos** (50 pontos cada): juntada a cota do nível, a
porta do **Pássaro Negro** abre e entrar nela fecha a
sala (200 pontos mais o tempo restante), com a sala
seguinte espelhada e pedindo mais alunos. O mapa inteiro
aparece por alguns segundos no início; depois a **névoa**
esconde tudo além de perto do herói, ficando só o
**rastro** das células já visitadas. O fogo dispara a
**rajada óptica**: sentinela na linha de mira, sem parede
no caminho, cai por 100 pontos; sem alvo, o fogo vira
**pulso do Cérebro** (3 por sala), que revela o mapa de
novo por instantes e congela os **sentinelas**, que
patrulham a sala e perseguem pelo caminho mais curto —
se encostarem, é uma vida a menos, e os alunos já salvos
permanecem. Adaptações declaradas: sala de perigo vista
de cima com névoa, vista geral breve, rajada óptica,
pulso do Cérebro limitado, rastro, alunos que abrem o
Pássaro Negro, sentinelas perseguidores (dois nos níveis
mais altos), tempo por vida, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no
título gira 1–3; muda névoa, tempo, cota e velocidade
do sentinela) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna
1/2 jogadores), cada um com seu nível e seus alunos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam e **M** dispara a rajada
  óptica (ou pulsa o Cérebro, sem alvo na mira).
- **Joystick 1**: o **fogo** começa e dispara;
  **esquerda/direita/sobe/desce** andam
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `x-men.wav/.cas` | `x-men-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `x-men-mono.wav/.cas` | `x-men-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `x-men-sg6.wav/.cas` | `x-men-sg6-basic.wav/.cas` |

Na colorida, o chão é amarelo, as paredes verdes, o
herói vermelho, os alunos azuis e a névoa azul; na
fiel mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na SG6 o
chão é amarelo, as paredes azuis e a névoa preta. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental — névoa redesenhada em fatias para não comer
tecla — e sentinela, Cérebro e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3D57`/`$3F35`, RG6 `$3DA5`/`$3F83`, SG6
`$3D67`/`$3F45` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
rajada óptica derrubando o sentinela alinhado, anda nas
quatro direções e bate na parede, pulsa o Cérebro,
resgata os alunos e sai guiado por BFS — evitando o
sentinela — até o nível 2 pelo teclado, fim das 3 vidas
sem pokes, e travessia completa pelo joystick, com
Q=baixo) e gera os previews PNG: **24/24 verificações
nas três versões**. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
