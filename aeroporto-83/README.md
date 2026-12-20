# Aeroporto 83 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 91 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Donkey Kong Bananza** (Nintendo,
exclusivo do Switch 2 em 2025) — não há edição ZX81
dele. O substituto é **Aeroporto 83** (1983), clássico
ZX81 brasileiro de Renato Degiovani, publicado na
*Micro Sistemas* nº 22 (julho de 1983): pousar o avião
bombardeando os obstáculos para limpar a pista. Slug
`aeroporto-83` ausente dos 360 títulos do repositório
e reservado nesta sequência. Recriação original, sem
ROM, código ou arte copiados.

## O jogo

Voo de lado, da esquerda para a direita: **bombardeie
os 6 prédios-obstáculo** (+100 pontos cada) e, com a
pista livre, **pouse devagar na faixa** à direita
(+200 pontos mais o tempo restante), abrindo a pista
seguinte, com mais prédios, mais altos e menos tempo.
Cada passagem completa desce um pouco (aproximação);
bater num prédio ou no chão, ou estourar o tempo,
custa uma vida (3 por jogador, prédios já destruídos
continuam destruídos). Adaptações declaradas: altitude
livre, velocidade ajustável, aproximação que desce a
cada passagem, pouso na faixa só devagar e com a
pista limpa, tempo, 3 vidas, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3; muda
altura dos prédios e tempo) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título
alterna 1/2 jogadores), cada um com sua pista.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **A** sobe, **Z** desce, **O** freia, **P** acelera
  e **M** solta a bomba.
- **Joystick 1**: o **fogo** começa e solta a bomba;
  **sobe/desce** controlam a altitude (baixo é o **Q**
  da matriz) e **esquerda/direita** freiam/aceleram.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `aeroporto-83.wav/.cas` | `aeroporto-83-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `aeroporto-83-mono.wav/.cas` | `aeroporto-83-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `aeroporto-83-sg6.wav/.cas` | `aeroporto-83-sg6-basic.wav/.cas` |

Na colorida, o céu é azul, o chão verde, a pista
vermelha, o avião amarelo e os prédios vermelhos e
amarelos; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`);
na SG6 o céu é preto e prédios, chão e pista vão em
blocos. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o placar vai em letras
de bloco numa linha só e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só avião e bombas são redesenhados) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2E23`/`$3001`, RG6 `$2E33`/`$3011`, SG6
`$2EEE`/`$30CC` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
freia/acelera, sobe/desce, bomba, bombardeia os 6
prédios e pousa chegando à pista 2 pelo teclado, fim
das 3 vidas sem pokes, e pouso completo pelo joystick,
com Q=baixo descendo) e gera os previews PNG:
**24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
