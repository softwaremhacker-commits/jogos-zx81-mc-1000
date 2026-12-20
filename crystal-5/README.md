# Crystal 5 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 104 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Beast of Reincarnation**, o
action RPG da Game Freak lançado em 2026 para
PlayStation 5, Xbox Series X/S e PC (Steam) — nas
descrições públicas não há edição ZX81 dele. O
substituto é **Crystal 5**, clássico com edição ZX81
(A.G.B., 1985, na lista pública de jogos do ZX81; RPG
francês da época). Slug `crystal-5` e título "Crystal
5" ausentes dos 410 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug)
e reservado nesta sequência, sem colisão com os demais
títulos dela. Recriação original a partir da descrição
pública, sem ROM, código, arte ou texto copiados: os
5 reinos são novos.

## O jogo

O RPG vira **exploração em grade** (adaptação
declarada): em cada um dos **5 reinos** originais,
pegue **o cristal** e **volte ao portal** antes que a
**mana** acabe — cada passo, golpe ou espera consome
1, e pisar em **espinhos** consome 5 a mais.
**Sombras** patrulham os corredores andando a cada 4
turnos seus; encostar numa mata. A **espada** (+4
cargas) atinge a sombra na sua linha de mira, alcance
6, com a pedra bloqueando o golpe; tentar andar já
vira o herói para mirar. As **botas** permitem cruzar
a **lava**, a **ponte frágil quebra** ao sair dela e a
**poção** devolve +40 de mana. Cristal vale **500**,
sombra **50**, limpar o reino **200 + mana restante**;
vida extra a cada 1000 pontos, **3 vidas**. No título,
**A** gira o **reino inicial de 1 a 5** e **2** alterna
**normal/treino** (treino: 9 vidas e mana em dobro).
As soluções dos reinos foram conferidas por busca
(28, 56, 58, 44 e 58 passos).

Adaptações declaradas: grade em vez de RPG, reinos e
número deles, mana por turno, sombras em patrulha,
espada, botas, ponte frágil, espinhos, pontuação,
recorde e modo treino.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  esquerda/direita, **I** sobe, **Q** desce; **M**
  golpeia com a espada, **Z** espera um turno, **R**
  recomeça o reino (custa uma vida).
- **Joystick 1**: o **fogo** começa e golpeia;
  **esquerda/direita** andam, **cima** sobe e **baixo**
  (o **Q** da matriz) desce.
- No título, **H** mostra a ajuda, **A** gira o reino
  inicial e **2** alterna normal/treino. **T** volta ao
  título durante a partida.

Segurar a direção repete o passo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `crystal-5.wav/.cas` | `crystal-5-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `crystal-5-mono.wav/.cas` | `crystal-5-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `crystal-5-sg6.wav/.cas` | `crystal-5-sg6-basic.wav/.cas` |

Na colorida, fundo azul, pedra e lava vermelhas,
cristal e itens amarelos, herói verde e sombras
vermelhas; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto com a cena em blocos coloridos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3AE3`/`$3CC1`, RG6
`$3B00`/`$3CDE`, SG6 `$3C64`/`$3E42` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(reino inicial 1–5 e normal/treino no título, ajuda,
espera com Z consumindo mana, recomeço com R custando
vida, bot Dijkstra que lê a grade da memória e resolve
os 5 reinos pelo teclado — 5 cristais, 5 sombras
atingidas, 4127 pontos —, golpe de espada no reino 1,
ponte frágil quebrando no reino 4, e o mesmo pelo
joystick, com Q=baixo descendo, fogo golpeando e
resolvendo o reino 1, e recomeços levando ao fim de
jogo) e gera os previews PNG: **23/23 verificações nas
três versões**. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
