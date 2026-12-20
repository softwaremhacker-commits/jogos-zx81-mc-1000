# Quest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 96 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Octopath Traveler 0** (2025, Nintendo
Switch, Switch 2, PlayStation 4/5, Xbox Series X|S e PC) —
não há edição ZX81 dele. O substituto, no mesmo tema de
RPG de fantasia, é **Quest**, da Serious Software,
resenhado para o ZX81 na *Sinclair User* nº 2 (maio/1982):
RPG no estilo Dungeons & Dragons, com força, constituição
e destreza contra vampiros, ratos e lobisomens, poções,
chaves e tesouros, com movimento e luta por tecla única.
Slug `quest-zx81` ausente dos 380 títulos do repositório e
reservado nesta sequência. Recriação original, sem ROM,
código ou arte copiados (a fita original consta como MIA
nos arquivos do ZX81).

## O jogo

Explore a masmorra **16×8** por turnos. Seus atributos são
sorteados no início — **força** (dano corpo a corpo),
**constituição** (pontos de vida) e **destreza** (esquiva
e flecha mágica). **Ratos, vampiros e lobisomens** erram
pela masmorra e perseguem você de perto; encostar num
monstro ataca, e ele morde de volta se sobreviver. Pegue
a **chave** para abrir a porta de saída, junte os **3
tesouros** e as **poções** pelo caminho e fuja com o ouro.
Matar monstros e achar tesouros dá **XP** e sobe o nível.
Adaptações declaradas: masmorra desenhada em grade (o
original era texto), HP e magia, flecha mágica ou poção
na mesma tecla de ação, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3; muda o número e a força
dos monstros) e **dois jogadores** alternando a busca
inteira (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/Z/O/P**
  movem (cima/baixo/esquerda/direita, inclusive atacar ao
  encostar) e **M** lança a flecha mágica no monstro mais
  próximo (até 4 casas, gasta magia) ou bebe uma poção se
  o HP estiver baixo; sem monstro por perto, **M** bebe
  poção se estiver ferido, senão espera um turno.
- **Joystick 1**: o **fogo** começa e faz a ação do **M**;
  as direções movem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `quest.wav/.cas` | `quest-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `quest-mono.wav/.cas` | `quest-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `quest-sg6.wav/.cas` | `quest-sg6-basic.wav/.cas` |

Na colorida, chão verde, paredes e monstros vermelhos,
herói e itens amarelos sobre azul; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$329D`/`$347B`, RG6 `$32C0`/`$349E`, SG6
`$33C8`/`$35A6` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, movimento nas quatro direções e parede,
ação, e um bot BFS sem pokes que pega a chave, luta com
magia e corpo a corpo e sai pela porta — pelo teclado e
pelo joystick, com Q=baixo) e gera os previews PNG:
**20/20 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
