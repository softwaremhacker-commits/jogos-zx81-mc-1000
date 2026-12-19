# Darts — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Darts para Sinclair ZX81 16K**
(edição ZX81 16K catalogada nas bases de software
Sinclair; a KMC Programs teve um Darts para o TS1000,
clone do ZX81, descrito como jogo realista de dardos
contra o computador; houve também uma listagem DARTS na
*Sinclair Programs* de junho de 1983) e das regras
públicas do 501. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; alvo,
balanço da mão, desenhos, sons e o adversário foram
criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 17 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Alvo completo visto de frente: 20 setores na ordem
clássica (20 entre 1 e 5, 3 embaixo), simples, **duplo**
no anel externo, **triplo** no anel do meio, **25** no
anel do centro e **bull 50** (que conta como duplo para
fechar). A mira é uma cruz que você move sobre o alvo,
mas a mão **balança** sem parar — o lançamento soma o
balanço do instante e uma dispersão pequena, então
fechar no duplo é questão de ritmo.

- Visitas de **3 dardos** subtraindo de 501 (tecla **V**
  alterna 301/501/701) até **zero exato**, com o último
  dardo em duplo ou no bull.
- **Bust** — passar do que falta, ficar em 1 ou zerar
  sem duplo: a visita inteira volta e a vez passa.
- HUD com o que falta para cada um, legs, dardo da
  visita, pontos da visita, último dardo (T20, D16,
  BULL...) e aviso de fechamento a 170 ou menos.
- Fim do leg com média de 3 dardos, visitas e dardos
  de cada um; legs acumulam entre partidas.

Modos (teclas **1–3** no título): **1** solo (treino,
conta dardos e visitas até fechar), **2** dois
jogadores e **3** contra o computador (padrão). **D**
escolhe o nível do computador (1–3, erro de mira
decrescente). O computador mira no triplo 20, procura
triplo que deixe duplo fechável a 170 ou menos e fecha
no duplo (ou no bull com 50 faltando).

Adaptações declaradas: um leg por partida (sem sets,
legs acumulam no placar), sem *double-in*, sem regra
de quem começa pelo bull, mira por cruz com balanço em
vez de força/ângulo de lançamento, e o alvo é uma
leitura própria nas cores do MC6847 (setores
azul/amarelo e anéis vermelho/verde na CG6).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `darts-zx81.wav/.cas`, `darts-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `darts-zx81-sg6.wav/.cas`, `darts-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `darts-zx81-mono.wav/.cas`, `darts-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
setores azul/amarelo, anéis vermelho/verde, bull
vermelho e números dos setores ao redor do alvo. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com os mesmos números. A **SG6** é a leitura
em blocos: alvo redondo em elementos, sem os números
ao redor (não cabem) e HUD em fonte mini 3×3 — a ordem
dos setores é a mesma, com o 20 no topo.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py darts-zx81-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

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

Quem começa escolhe o modo de entrada: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo).
No título, **1–3** escolhem o modo, **V** o início
(301/501/701), **D** o nível do computador e **H** abre a ajuda.

- Teclado: **O/P** move a cruz para os lados, **Q/A**
  para cima/baixo, **ENTER/M/espaço** lança o dardo.
  **T** abandona e volta ao título.
- Joystick 1: direções movem a cruz e **fogo** lança.

## Construção e testes

Fonte único em `src/darts-zx81.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). Setor do
dardo por CORDIC inteiro a partir do topo; o alvo é
pré-renderizado em RLE na ROM a partir da mesma geometria
(desenhar com a aritmética do sccz80 levava segundos).
`./build.sh` recompila as três versões nas duas fitas.
Sem soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14218 bytes / `$388A`, CG6 BASIC
13971 / `$3A68`; mono gaming 14253 / `$38AD`, mono BASIC
14006 / `$3A8B`; SG6 gaming 12520 / `$31E8`, SG6 BASIC
12273 / `$33C6`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, início V e
nível D, **partida solo completa de 501** digitada de
verdade (mira movida pelas teclas e depois posicionada
na memória compensando o balanço da mão lido da memória:
180 + 180 + T20/T19/D12 fechando em duplo, 9 dardos),
bust montado em 2 jogadores (40 faltando, T20 estoura e
a visita volta), fechamento D16 do jogador 2, visita
automática do computador no modo 3, abandono com T e, em
máquina fresca, início, mira nas 4 direções e lançamento
por fogo do joystick.
**27/27 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.
