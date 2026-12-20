# Mines of Saturn — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 103 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Mina the Hollower**, o
action-adventure da Yacht Club Games lançado em 2026
para Linux, macOS, Nintendo Switch, Switch 2,
PlayStation 5, Windows e Xbox Series X/S — não há
edição ZX81 dele. O substituto é **Mines of Saturn**,
clássico com edição ZX81 16K (Mikro-Gen/Saturnsoft,
1982): nas descrições públicas, uma tempestade de
radiação força o pouso perto de uma base de mineração
abandonada e é preciso achar cristais de dilítio para
reabastecer a nave (a continuação era *Return to
Earth*). Slug `mines-of-saturn` e título "Mines of
Saturn" ausentes dos 406 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug)
e reservado nesta sequência, sem colisão com os demais
títulos dela. Recriação original a partir da descrição
pública, sem ROM, código, arte ou texto copiados: as
6 minas são novas.

## O jogo

O adventure de texto vira **exploração em grade**
(adaptação declarada): em cada uma das **6 minas**
originais, recolha **todos os cristais de dilítio**
(3 a 6 por mina, 25 no total) e **volte à nave** antes
que o **oxigênio** acabe — cada passo, tiro ou espera
consome 1, e pisar em **radiação** consome 5 a mais.
**Aranhas** patrulham as galerias andando a cada 4
turnos seus; encostar numa mata. A **arma de raio**
(+4 cargas) zap a aranha na sua linha de mira, alcance
6, com a rocha bloqueando o tiro; tentar andar já vira
o astronauta para mirar. **Remos** permitem cruzar a
**água**, a **ponte frágil quebra** ao sair dela e o
tanque de **oxigênio** devolve +40. Cristal vale
**100**, aranha **50**, limpar a mina **200 + oxigênio
restante**; vida extra a cada 1000 pontos, **3 vidas**.
No título, **A** gira a **mina inicial de 1 a 6** e
**2** alterna **normal/treino** (treino: 9 vidas e
oxigênio em dobro). As soluções das minas foram
conferidas por busca (51, 44, 50, 60, 50 e 58 passos).

Adaptações declaradas: grade em vez de texto, minas e
número delas, oxigênio por turno, aranhas em patrulha,
arma de raio, remos, ponte frágil, radiação, pontuação,
recorde e modo treino.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  esquerda/direita, **I** sobe, **Q** desce; **M**
  atira, **Z** espera um turno, **R** recomeça a mina
  (custa uma vida).
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** andam, **cima** sobe e **baixo**
  (o **Q** da matriz) desce.
- No título, **H** mostra a ajuda, **A** gira a mina
  inicial e **2** alterna normal/treino. **T** volta ao
  título durante a partida.

Segurar a direção repete o passo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `mines-of-saturn.wav/.cas` | `mines-of-saturn-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `mines-of-saturn-mono.wav/.cas` | `mines-of-saturn-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `mines-of-saturn-sg6.wav/.cas` | `mines-of-saturn-sg6-basic.wav/.cas` |

Na colorida, fundo azul, rocha vermelha, cristais e
itens amarelos, astronauta verde e aranhas vermelhas;
na fiel mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na SG6 o
fundo é preto com a cena em blocos coloridos. Na SG6 o
A/S é global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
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
16 KB) nos seis: CG6 `$3B75`/`$3D53`, RG6
`$3B92`/`$3D70`, SG6 `$3CF6`/`$3ED4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(mina inicial 1–6 e normal/treino no título, ajuda,
espera com Z consumindo oxigênio, recomeço com R
custando vida, bot Dijkstra que lê a grade da memória
e resolve as 6 minas pelo teclado — 25 cristais mais
recolhidos após uma morte, 4 aranhas zap, cerca de
4500 pontos —, tiro de raio na mina 6, ponte frágil
quebrando na mina 2, e o mesmo pelo joystick, com
Q=baixo descendo, fogo atirando e resolvendo a mina 1,
e recomeços levando ao fim de jogo) e gera os previews
PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
