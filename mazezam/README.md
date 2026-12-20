# MazezaM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 102 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Nioh 3**, o action RPG da Team
Ninja/Koei Tecmo lançado em 2026 para PlayStation 5 e
Windows (Xbox Series X/S depois) — não há edição ZX81
dele. O substituto é **MazezaM**, clássico com edição
ZX81: o quebra-cabeça de Malcolm Tyrrell com versão de
1K para o ZX81, descrito publicamente como entrar pela
esquerda de uma parede de tijolos cortada por corredores
e sair pela direita empurrando fileiras de blocos,
subindo e descendo onde o piso permite; blocos só se
empurram, não se puxam, e recomeçar custa uma vida.
Slug `mazezam` e título "MazezaM" ausentes dos 402
títulos do repositório e do catálogo (conferido com
`grep -i` no título e no slug) e reservado nesta
sequência, sem colisão com os demais títulos dela.
Recriação original a partir da descrição pública, sem
ROM, código, arte ou níveis copiados: os 8 níveis são
novos.

## O jogo

Você entra pela **esquerda** da parede e precisa sair
pela **direita**. Os **blocos** nos corredores só andam
**empurrados** — inclusive em **cadeia**, fileira
inteira de uma vez — e bloco empurrado sobre um **poço**
**cai para o corredor de baixo**. Suba e desça pelos
poços (as escadas) para alcançar o outro lado de cada
bloco. São **8 níveis** originais, do tutorial de um
bloco só às cadeias e aos estágios empurrando para a
esquerda; nenhum se resolve sem empurrar (conferido por
busca: soluções de 14, 16, 16, 40, 18, 40, 18 e 40
movimentos, com 4, 5, 7, 5, 5, 10, 6 e 10 empurrões).
Você tem **3 vidas** (vida extra a cada 1000 pontos);
**recomeçar** o nível custa uma vida. Cada **queda** de
bloco vale **10 pontos** e limpar o nível vale **100**
mais bônus pelo **par** de movimentos. No título, **A**
gira o **nível inicial de 1 a 8** e **2** alterna
**normal/treino** (no treino, recomeços são grátis).

Adaptações declaradas: os níveis e o número deles, o
bloco cair pelo poço para o corredor de baixo, o
jogador sem gravidade (sobe e desce pelos poços), a
saída protegida de blocos, pontuação, par, recorde e
modo treino.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  esquerda/direita, **I** sobe, **Q** desce; **R** ou
  **M** recomeça o nível.
- **Joystick 1**: o **fogo** começa e recomeça o nível;
  **esquerda/direita** andam, **cima** sobe e **baixo**
  (o **Q** da matriz) desce.
- No título, **H** mostra a ajuda, **A** gira o nível
  inicial e **2** alterna normal/treino. **T** volta ao
  título durante a partida.

Segurar a direção repete o passo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `mazezam.wav/.cas` | `mazezam-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `mazezam-mono.wav/.cas` | `mazezam-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `mazezam-sg6.wav/.cas` | `mazezam-sg6-basic.wav/.cas` |

Na colorida, fundo azul, tijolos vermelhos, blocos e
escadas amarelos e jogador verde; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é
preto com a cena em blocos coloridos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com blocos),
o painel vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3527`/`$3705`, RG6
`$3544`/`$3722`, SG6 `$36A8`/`$3886` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(nível inicial 1–8 e normal/treino no título, ajuda,
recomeço com R custando vida, bot BFS que lê a grade
da memória e resolve os 8 níveis pelo teclado —
52 empurrões, 18 quedas, 1300 pontos —, subir/descer
com I/Q no nível 5, e o mesmo pelo joystick, com
Q=baixo descendo, fogo recomeçando e recomeços levando
ao fim de jogo) e gera os previews PNG:
**22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
