# Napoleon at Austerlitz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 123 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Risk**, mas não se confirmou edição
ZX81: as buscas só encontram o jogo de tabuleiro, o
*Risk* da Leisure Genius para ZX Spectrum 48K (1989,
Sinclair Library) e uma fita caseira de utilitário de
automação do Risk para ZX81/TS1000 recuperada em 2026
(Timex/Sinclair Computers) — não é uma edição do
jogo. Nada nas listas NVG/WOS, Sinclair Library ou
zx81stuff. O `grep -iw risk` no `CATALOGO-ZX81.md` e
no `repo/` não encontrou nada.

Entrou, no lugar, **Napoleon at Austerlitz**, de Ken
Wright / KW Software, publicado para ZX81 em 1982
(lista de jogos perdidos do Wargaming Scribe; artigo
do mesmo autor cita 1983) e hoje perdido, como os
demais títulos ZX81 do autor. Slug
`napoleon-at-austerlitz` conferido contra o
`CATALOGO-ZX81.md`, o `repo/` e as pastas já
existentes da sequência 123 (diplomacy,
trivial-pursuit, jeopardy): ausente/livre nos três.
A pasta reservada `risk/` foi renomeada para
`napoleon-at-austerlitz/`.

Recriação original: como o original se perdeu, mapa,
corpos, forças, dados, reforços, pontuação e IA são
desta conversão, a partir da batalha de 1805 e de
descrições públicas dos wargames posteriores do
autor. Sem ROM, código, mapa ou arte copiados.
Textos do jogo em pt-BR sem acentos.

## O jogo

Batalha de Austerlitz (2/12/1805) em mapa reduzido
de 8×6: você comanda **6 corpos franceses** (oeste —
Lannes, Soult, Davout, Bernadotte, Murat e a Guarda)
contra **6 corpos aliados** da CPU (leste — Bagration,
Kutuzov, Buxhowden, Langeron, Liechtenstein e a
Guarda). As **alturas de Pratzen** (H) e as **aldeias**
(V) são objetivos; rio/lago é intransponível.

A cada rodada você ativa cada corpo uma vez: **mover
até 2 casas** ortogonais (com caminho livre) ou
**atacar um vizinho** ortogonal; selecionar o corpo
de novo passa a vez dele, e o turno acaba sozinho
quando todos agem (ou com **N**). Depois joga a CPU.

Combate com dados, no espírito da conquista de
territórios: o atacante rola até **3 dados** e o
defensor até **2**, conforme a força; pares ordenados
do maior para o menor, **empate do defensor**, e cada
par perdido tira **1 de força** (mil homens). Defensor
em altura ou aldeia soma **+1 ao maior dado**. Corpo
com força 0 sai do mapa; se o defensor cai, o
atacante avança para a casa dele.

**Reforços**: do início da 2ª rodada, cada lado ganha
+1 por objetivo ocupado (teto 3 por rodada), sempre
no corpo mais fraco. Vence quem eliminar o outro ou,
no fim das rodadas, tiver mais pontos: força total
mais **5 por objetivo**.

Adaptações declaradas: sem artilharia a distância,
moral separada, névoa de guerra nem ordens por
escrito; mapa, forças iniciais, dados, reforços e
pontuação são desta conversão. No título: **A** nível
da CPU **FÁCIL/NORMAL/DIFÍCIL** (muda a força aliada
e a hesitação da CPU), **Z** rodadas **8/12** e **2**
velocidade da CPU **1 a 4**. **H** mostra a ajuda.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P/A/Z** move o cursor, **M** (ou
  espaço) seleciona o corpo e depois a casa de
  destino ou o inimigo vizinho, **N** encerra o
  turno, **ENTER** pausa (ENTER retoma) e **T** volta
  ao título. Começa com **M**. O **Q** não é baixo no
  teclado: é o baixo do joystick 1.
- **Joystick 1**: direções movem o cursor (**Q** é o
  baixo), fogo seleciona/move/ataca. Começa com fogo
  ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `napoleon-at-austerlitz.wav/.cas` | `napoleon-at-austerlitz-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `napoleon-at-austerlitz-mono.wav/.cas` | `napoleon-at-austerlitz-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `napoleon-at-austerlitz-sg6.wav/.cas` | `napoleon-at-austerlitz-sg6-basic.wav/.cas` |

Na colorida, planície verde, objetivos amarelos, rio
e lago azuis, franceses vermelhos e aliados azuis,
com a força de cada corpo na caixa; na fiel mono,
tudo preto sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`), com alturas
pontilhadas, aldeias pretas e rio tracejado; na SG6
o fundo é preto, o mapa e o placar vão em blocos e a
força de cada corpo é o número em furo preto na caixa
colorida (a cor na SG6 é por par de elementos). Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos célula a célula) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental — só as casas
alteradas, o cursor e o placar) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3916`/`$3AF4`, RG6 `$3BAB`/`$3D89`, SG6
`$3A5F`/`$3C3D` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões, sem pokes,
só leitura de variáveis (opções A/Z/2 valendo, ajuda,
pausa e volta, posições e forças iniciais, selecionar
inimigo e mover/atacar longe recusados, passar a vez,
bot que joga a partida inteira conferindo a
conservação da força — inicial mais reforços menos
baixas igual ao total em campo —, os dados e as
perdas de cada combate recalculados em Python, os
reforços por objetivos com teto por rodada, a CPU
jogando, o vencedor contra a regra de pontos e o
mesmo pelo joystick 1, com fogo selecionando e
movendo, Q como baixo e o teclado sem misturar) e
gera os previews PNG: **40/40 verificações em cada
uma das três versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste de Marcelo no
MAME4droid ou em hardware real, e a versão SG6 não
teve teste em hardware (o EMU1000 não a renderiza).
Também não foram conferidos os detalhes do original
perdido da KW Software além da existência da edição
ZX81; mapa, regras, opções, heurísticas da CPU e as
adaptações acima são declaradas. Na SG6 as letras de
bloco são menos legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
