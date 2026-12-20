# Rummy — CCE MC-1000

Conversão homebrew em implementação original do **Rummy**
(jogo de cartas de formar jogos) para o CCE MC-1000,
sequência 22 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão, então a edição ZX81 do
> Rummy e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome. O que está implementado são
> as regras clássicas do Rummy (abaixo), em código, desenhos
> e sons 100% originais; nenhuma ROM foi baixada e nenhum
> código ou arte de qualquer original foi copiado. Antes de
> publicar, confirmar a edição ZX81 e, se as regras dela
> diferirem, ajustar ou trocar o título.

## O jogo

Um jogador contra a CPU, **7 cartas para cada lado** e uma
carta aberta no descarte. Na sua vez, **compre do monte ou
do topo do descarte e descarte uma carta**, formando jogos:

- **Trinca/quadra**: 3–4 cartas do mesmo valor.
- **Sequência**: 3 ou mais cartas do mesmo naipe em ordem,
  com o **ás baixo** (A-2-3 vale; Q-K-A não).

As cartas fora de jogo são os **pontos soltos** (deadwood,
mostrados na tela como SOLTAS): ás = 1, J/Q/K = 10, demais
o valor. O cálculo é exato — o programa procura a
combinação de jogos que deixa o menor total solto.

- **Bater**: aperte **K** antes de descartar para bater com
  no máximo **10 pontos soltos** após o descarte. Bater com
  0 é **gin** (automático, sem precisar do K) e soma **+25**.
- Quem bate leva a **diferença** dos pontos soltos; se o
  defensor tiver igual ou menos, ele leva a diferença
  **+10** (undercut).
- Se o **monte acabar**, a rodada fecha comparando os
  pontos soltos: o menor leva a diferença, empate não
  pontua.
- **Partida até 100 pontos**; Q encerra a partida.

A CPU compra o descarte quando isso reduz os pontos soltos
dela, senão compra do monte; descarta a carta que deixa o
menor total solto e bate quando fica com 7 ou menos.

Adaptações declaradas: mão de 7 cartas (o clássico a dois
usa 10), bater estilo gin com limite de 10 e undercut, sem
baixar jogos na mesa nem encaixar cartas nos jogos do
adversário, ás só baixo, mãos ordenadas por valor, monte
que fecha a rodada ao acabar e meta de 100 como moldura da
partida.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `rummy.wav/.cas`, `rummy-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `rummy-sg6.wav/.cas`, `rummy-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `rummy-mono.wav/.cas`, `rummy-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, cartas amarelas, naipes vermelhos (copas/ouros) e
azuis (espadas/paus), versos xadrez. A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco. A **SG6** é a
leitura em blocos sobre fundo preto, com HUD e rótulos em
fonte mini 3×3 de blocos e cartas em bloco com o valor em
letra de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py rummy-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda.

- Teclado: **S** compra do monte, **D** compra do descarte
  (ou **O/P** move o cursor e **ENTER** compra), **1–8**
  descarta a carta, **K** arma/desarma o bater antes do
  descarte, **ENTER** avança de rodada, **Q** encerra a
  partida.
- Joystick 1: esquerda/direita escolhe monte/descarte e
  passeia o cursor pelas cartas, **cima** arma/desarma o
  bater, **fogo** compra, descarta a carta do cursor e
  avança de rodada.

## Construção e testes

Fonte único em `src/rummy.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15550 bytes / `$3DBE`, CG6 BASIC
15303 / `$3F9C`; mono gaming 15540 / `$3DB4`, mono BASIC
15293 / `$3F92`; SG6 gaming 13506 / `$35C2`, SG6 BASIC
13259 / `$37A0`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado e **partida completa em
quatro rodadas** jogadas de verdade na matriz simulada —
com mãos, descarte e topo do monte arranjados pelo harness
após a distribuição — cobrindo **compra do descarte, bater
ilegal com 20 soltas recusado, bater com 1 solta (+40),
compra do monte com undercut da CPU (+16 para ela), vez da
CPU pegando o descarte e batendo (+9 para ela) e gin
(+66) fechando a partida em 106 × 25**, com placar
conferido rodada a rodada e fim de partida; volta ao
título e, em máquina fresca, início por fogo (joystick)
com cursor de compra, compra, cursor de descarte,
armar/desarmar o bater com cima e descarte pelo fogo.
**30/30 verificações em cada versão** (CG6, SG6 e mono
RG6). Previews de título e de jogo (8 cartas na mão, 11
soltas) das três versões gerados pelo harness e conferidos
visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
