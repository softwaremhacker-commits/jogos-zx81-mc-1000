# Dan's Revenge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 92 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Borderlands 4** (Gearbox/2K, lançado
em 2025 para PC e consoles atuais) — não há edição ZX81
dele. O substituto é **Dan's Revenge** (1986), clássico
ZX81 16K de Steven McDonald, sequência em alta resolução
de *Rock Crush*: guiar Diamond Dan pelas cavernas
coletando diamantes e fugindo dos monstros e das pedras.
Slug `dans-revenge` ausente dos 364 títulos do repositório
e reservado nesta sequência. Recriação original, sem ROM,
código ou arte copiados.

## O jogo

Caverna vista de cima: **pegue os 6 diamantes** (+100
pontos cada) fugindo dos **monstros em patrulha** e
empurrando **pedras** pelo caminho (+10 por empurrão).
Com todos os diamantes, a **porta de saída abre**: saia
por ela para limpar a caverna (+200 pontos mais o tempo
restante) e abrir a seguinte, com desenho alternado, mais
monstros, mais rápidos e menos tempo. Encostar num
monstro ou estourar o tempo custa uma vida (3 por
jogador, diamantes já coletados e pedras movidas ficam
como estão). Adaptações declaradas: grade de caverna com
três desenhos que se alternam, 4 a 6 monstros em patrulha
de ida e volta, pedras empurráveis, porta de saída, tempo,
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3; muda velocidade dos monstros e tempo) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com sua caverna.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P** esquerda/direita, **A** sobe, **Z** desce e
  **M** empurra a pedra à frente.
- **Joystick 1**: o **fogo** começa e empurra a pedra;
  **esquerda/direita** e **sobe/desce** movem o Dan
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `dans-revenge.wav/.cas` | `dans-revenge-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `dans-revenge-mono.wav/.cas` | `dans-revenge-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `dans-revenge-sg6.wav/.cas` | `dans-revenge-sg6-basic.wav/.cas` |

Na colorida, a caverna é azul, as paredes verdes, o Dan
amarelo e vermelho, os diamantes amarelos e os monstros
vermelhos; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`);
na SG6 a caverna é preta e paredes, diamantes e monstros
vão em blocos. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o placar vai em letras de
bloco numa linha só e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só entidades que mudam de célula são
redesenhadas) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$3AAF`/`$3C8D`, RG6 `$3AD4`/`$3CB2`, SG6
`$3B9A`/`$3D78` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
move nas quatro direções, empurra a pedra, autopiloto BFS
coleta os 6 diamantes e sai pela porta chegando à caverna
2 pelo teclado, fim das 3 vidas sem pokes, e caverna limpa
pelo joystick, com Q=baixo descendo) e gera os previews
PNG: **23/23 verificações nas três versões**, sem mortes
na limpeza da caverna. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
