# Wumpus Adventure — CCE MC-1000

## Troca declarada

O título pedido para esta sequência, **The Wrath of
Magra** (Carnell Software, 1984, sequência de Black
Crystal e Volcanic Dungeon), **não teve edição ZX81**:
as descrições públicas (Wikipedia, Spectrum Computing,
anúncios e resenhas da época) o mostram só para o
**ZX Spectrum 48K**, em três programas de 48K com o
livro *The Book of Shadows*. Como a regra do conjunto é
converter clássicos do ZX81, o substituto é outro
clássico da mesma Carnell no ZX81: **Wumpus Adventure**
(Carnell Software, Sinclair ZX81 16K, 1982; depois
incluído no ZX Compendium, 1983).

Nas descrições públicas do original (Sinclair User,
agosto de 1982; resenhas do ZX Compendium): de **1 a 4
jogadores** caçam o Wumpus por um labirinto de
cavernas, rastreando-o **pelo cheiro e pelo grito**;
antes da caçada escolhe-se o padrão de caverna
(**Novice, Random Cave Pattern ou Professional
Hunter**), o número de jogadores e se a caçada é **até
a morte ou até matar uma certa quantidade de Wumpus**;
cada caçador tem **5 flechas, com mais para coletar**;
**goblins** podem amarrar o caçador como oferenda ao
Wumpus, **morcegos** carregam o caçador para outra
caverna (que pode ter um **poço sem fundo**, uma
**serpente gigante** ou só um **pântano**), e quem pisa
na sujeira do Wumpus pode ser confundido com o monstro
pelos outros caçadores.

Implementação original a partir dessas descrições:
nenhuma ROM foi baixada e nenhum código, texto, desenho
ou som do original foi copiado. A caverna tem **20
salas com 3 túneis cada** (o dodecaedro clássico do
gênero), os textos são em português, os comandos são
digitados (**IR n**, **ATIRAR n n n**, **PEGAR**,
**ESPERAR**, **OLHAR**, **AJUDA**) e desenhos e sons
foram criados para o MC-1000.

**Preparado por Marcelo Coelho Silva.**

Sequência 18 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, escolha as opções e comece:

- **1–4**: número de caçadores (turnos alternados no
  mesmo teclado).
- **C**: padrão de caverna — **NOVATO** (mapa e perigos
  fixos, para aprender), **ALEATORIA** (mapa e perigos
  sorteados) ou **PROFISSIONAL** (mapa sorteado e mais
  perigos: 3 poços, 3 morcegos, 2 goblins, 2 serpentes,
  2 pântanos; o Wumpus acorda e foge com mais
  facilidade).
- **A**: alvo — **1, 2 ou 3 abates** por caçador, ou
  **até a morte** (novos Wumpus surgem; vence quem
  tiver mais abates quando todos caírem).
- **M** (ou espaço/ENTER) começa pelo teclado, **H**
  ajuda, **fogo** começa pelo joystick (não misture no
  meio da partida; a tecla 9 divide a linha do fogo).

Todos começam na caverna 1, com 5 flechas. A tela
mostra a caverna atual, os **3 túneis** e os sinais do
que está nas cavernas vizinhas — sem dizer em qual
túnel: **CHEIRO FORTE** (Wumpus, a sujeira dele ou um
companheiro sujo por perto), **GRITO LONGE** (Wumpus a
duas cavernas), **CORRENTE AR** (poço), **ASAS
BATENDO** (morcegos), **RISADA BAIXA** (goblin),
**SILVO FINO** (serpente), **CHEIRO LAMA** (pântano) e
**FLECHAS AQUI** (reserva para **PEGAR**, +2).

Comandos digitados (ENTER confirma, DEL corrige;
abreviaturas de 1 letra — I, A, P, E, O, H — também
valem, e só o número anda para aquela caverna):

- **IR n** — anda pelo túnel para a caverna n.
- **ATIRAR n [n n n n]** — flecha torta: ela segue o
  caminho de até 5 cavernas que você nomear; se nomear
  uma caverna sem túnel a partir de onde a flecha está,
  ela desvia por um túnel ao acaso — e pode acertar
  você ou um companheiro. Acertar o Wumpus vale 500
  pontos; goblin ou serpente, 50. Flecha que erra
  acorda o Wumpus, que costuma fugir para uma caverna
  vizinha (deixando a sujeira onde estava) — e pode
  cair em cima de um caçador.
- **PEGAR** — coleta a reserva de flechas (+2).
- **ESPERAR** — passa o turno. **OLHAR** e **AJUDA**
  não gastam turno; comando inválido e túnel
  inexistente também não.

Perigos ao entrar numa caverna: **poço** e **serpente
gigante** matam; entrar na caverna do **Wumpus** o
acorda — se ele não fugir, ele come o caçador;
**morcego** carrega o caçador para uma caverna ao
acaso (que pode ser pior); **goblin** amarra o caçador,
que gasta o próximo turno se soltando (o goblin foge
para outra caverna); **pântano** rouba 1 flecha e suja
o caçador; pisar na **sujeira do Wumpus** deixa o
caçador cheirando a monstro por alguns turnos — os
companheiros sentem o cheiro e uma flecha torta pode
acertá-lo por engano. Sem flechas e sem reserva, a
caçada está perdida. O placar do modo de jogo espelha
pontos÷10 e recorde÷10.

Uma solução curta no modo NOVATO, 1 jogador, alvo 1
(há outras): **IR 5**, **IR 4**, **PEGAR** (7 flechas),
**IR 5**, **IR 1**, **ATIRAR 2 3 12**.

Adaptações declaradas: os comandos em português e as
abreviaturas são desta conversão; os três padrões de
caverna viram fixo/sorteado/sorteado-com-mais-perigos;
o alvo "até a morte" termina quando todos os caçadores
caem (ou ficam sem flechas e sem reserva), vencendo o
de mais abates; a reserva de flechas é única por
Wumpus (um novo Wumpus traz uma nova reserva); pontos
e recorde são desta conversão. O desenho do monstro e
do caçador são originais.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `wumpus-adventure.wav/.cas`, `wumpus-adventure-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `wumpus-adventure-sg6.wav/.cas`, `wumpus-adventure-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `wumpus-adventure-mono.wav/.cas`, `wumpus-adventure-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
caverna azul, túneis e estalactites verdes, texto
amarelo e o Wumpus vermelho. A **monocromática RG6** é
a fiel ao ZX81, preto sobre branco. A **SG6** é a
leitura em blocos sobre fundo preto, só com texto e
HUD em letras de bloco (sem o desenho da caverna).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só. O
**EMU1000 não renderiza SG6**: a versão foi testada em
harness próprio que decodifica o SG6
(`tests/smoke_z80.py wumpus-adventure-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Teclado (quem começa pelo teclado joga pelo teclado):
digite o comando e aperte **ENTER**; **DEL** corrige e
o espaço separa as palavras. No título, **1–4**, **C**,
**A**, **H** e **M** como descrito acima.

Joystick 1 (quem começa pelo fogo): no jogo, **esquerda
e direita** escolhem o túnel (marcado com `*` e com a
faixa sobre a boca do túnel), **cima** arma o tiro,
**baixo** volta a andar e o **fogo** executa — andar
para o túnel escolhido ou atirar nele (tiro de uma
caverna só; a flecha torta de caminho longo é do
teclado). As opções do título (jogadores, caverna,
alvo) valem também para a partida de joystick se forem
escolhidas antes do fogo. Atenção ao conflito conhecido
do MC-1000: o **Q é o "baixo" do joystick 1** (e I/Y/1/9
dividem linha com cima/esquerda/direita/fogo) — quem
começa escolhe o dispositivo e não mistura no meio.

## Construção e testes

Fonte único em `src/wumpus-adventure.c` (as três
versões saem de `-DMONO` e `-DSG6`), compilado com
z88dk `+mc1000`, modo de jogo do MC-1000 (página de
variáveis reinicializada, IRQ da ROM não encadeada,
tick próprio de 368 Hz, matriz lida direto pelo
AY-3-8910 com o registrador 7 reescrito a cada
varredura). `./build.sh` recompila as três versões nas
duas fitas e confere o limite de 16 KB. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming `$3DF5`, CG6 BASIC `$3FD3`; mono
gaming `$3E03`, mono BASIC `$3FE1`; SG6 gaming
`$3B24`, SG6 BASIC `$3D02`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
comandos digitados de verdade na matriz): título, ajuda
e volta, opções de caverna e alvo girando, comando
inválido e túnel inexistente sem gastar turno, OLHAR,
correção com DEL, IR até a reserva, PEGAR +2 e a
flecha torta **ATIRAR 2 3 12** com vitória (500 pontos,
placar espelhado); 2 jogadores em turnos, goblin
amarrando, soltar-se gastando o turno e os dois caindo
no poço; morcego carregando, pântano roubando flecha e
serpente matando; flecha sem túnel desviando e
acordando o Wumpus, flecha no goblin (+50); sujeira
deixando cheiro de Wumpus; caverna profissional com 4
jogadores e alvo até a morte, caverna aleatória; e
joystick (fogo começa, direção escolhe o túnel, cima
arma o tiro, fogo atira e anda). **45/45 verificações
em cada versão** (CG6, SG6 e mono RG6) — a vitória é
alcançável pelo roteiro completo.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
