# Snakes and Ladders — CCE MC-1000

Conversão homebrew em implementação original do **Snakes
and Ladders** (cobras e escadas clássico) para o CCE
MC-1000, sequência 23 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Confirmação e ressalva:** a busca em descrições
> públicas achou um anúncio de época (Popular Computing
> Weekly, 1982) de fita ZX81 16K com jogos de tabuleiro
> para dois jogadores incluindo snakes and ladders, mas a
> edição ZX81 específica e as regras exatas dela **não
> foram confirmadas**. O que está implementado são as
> regras clássicas do jogo de tabuleiro (abaixo), em
> código, desenhos e sons 100% originais; nenhuma ROM foi
> baixada e nenhum código ou arte de qualquer original foi
> copiado. Antes de publicar, confirmar a edição ZX81 e,
> se as regras dela diferirem, ajustar ou trocar o título.

## O jogo

Um jogador contra a CPU, corrida até a **casa 100**.
Tabuleiro 10×10 numerado em zigue-zague da casa 1
(embaixo à esquerda) à 100 (em cima à esquerda); as
peças começam fora do tabuleiro. Na sua vez, **role o
dado** (ENTER) e ande o número de casas; a CPU rola em
seguida, automaticamente.

- Parar no **pé de uma escada** sobe direto ao topo;
  parar na **cabeça de uma cobra** desce à cauda. Só a
  casa final do movimento conta, e saltos não encadeiam.
- Tirar **6 joga de novo** (a mensagem marca `+`).
- **Passar de 100**: a peça fica onde está.
- Vence quem pousar **exatamente no 100** — inclusive
  pela escada 80→100.

Tabuleiro clássico implementado — escadas: 1→38, 4→14,
9→31, 21→42, 28→84, 36→44, 51→67, 71→91, 80→100;
cobras: 16→6, 47→26, 49→11, 56→53, 62→19, 64→60,
87→24, 93→73, 95→75, 98→78. As escadas vão em amarelo
pontilhado e as cobras em vermelho ondulado (na versão
monocromática, os dois em preto; as cabeças das cobras
são os quadrados maiores). Sua peça é a da esquerda da
casa, a da CPU a da direita. O HUD mostra as casas dos
dois, quantas escadas/cobras cada um pegou e o último
dado, que também aparece desenhado com pips.

Adaptações declaradas: um jogador contra a CPU (o
anúncio de época falava em dois jogadores), o layout
clássico acima, 6 joga de novo sem limite de seis
seguidos, passar de 100 fica onde está e 100 exato para
vencer. Encerrar a partida com **Q**.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `snakes-and-ladders.wav/.cas`, `snakes-and-ladders-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `snakes-and-ladders-sg6.wav/.cas`, `snakes-and-ladders-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `snakes-and-ladders-mono.wav/.cas`, `snakes-and-ladders-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
tabuleiro verde/azul quadriculado com os números das
casas, escadas amarelas, cobras vermelhas. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco com grade. A **SG6** é a leitura em blocos sobre
fundo preto, com HUD em fonte mini 3×3 de blocos e o
dado no painel direito; as casas não levam número (não
cabem) e as posições vão no HUD.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título e ajuda da versão SG6 vão em letras de bloco.
Cada célula de caractere do SG6 (2×3 blocos) tem uma cor
só, então as linhas das escadas/cobras tingem as células
vizinhas e o tabuleiro sai em mosaico. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
snakes-and-ladders-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

O tabuleiro é desenhado uma vez no início da partida; a
cada rolagem só HUD, dado, mensagens e peças são
atualizados (o fundo sob cada peça é guardado e
restaurado), para a vez não demorar redesenhando as 100
casas.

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

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda.

- Teclado: **ENTER** (ou M/espaço) rola o dado, **Q**
  encerra a partida.
- Joystick 1: **fogo** rola o dado.

## Construção e testes

Fonte único em `src/snakes-and-ladders.c` (as três
versões saem de `-DMONO` e `-DSG6`), compilado com
z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o registrador 7 reescrito a cada
varredura). `./build.sh` recompila as três versões nas
duas fitas (WAV+CAS com `-Cz--fast`) e confere o limite
duro de 16 KB. Sem soma de comparações booleanas no
fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13120 bytes / `$3440`, CG6 BASIC
12873 / `$361E`; mono gaming 13358 / `$352E`, mono BASIC
13111 / `$370C`; SG6 gaming 11468 / `$2DCC`, SG6 BASIC
11221 / `$2FAA`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões;
precisa do pacote Python `z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, tecla sem uso
recusada e **partida completa até alguém pousar no 100**
— só ENTER digitado na matriz simulada, CPU automática —
com placar espelhado no modo de jogo; depois cenários
arranjados pelo harness (posições e semente do dado) e
jogados pela matriz: **escada 4→14, cobra 16→6, 6 joga
de novo sem a CPU rolar, passar de 100 fica onde está e
100 exato vence**; encerramento com Q, volta ao título
e, em máquina fresca, início e rolagem pelo fogo
(joystick). **25/25 verificações em cada versão** (CG6,
SG6 e mono RG6). Previews de título e de jogo das três
versões gerados pelo harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
