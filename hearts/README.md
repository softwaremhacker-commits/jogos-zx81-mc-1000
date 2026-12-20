# Hearts — CCE MC-1000

Conversão homebrew em implementação original do **Hearts**
(copas) para o CCE MC-1000, sequência 23 do conjunto
ZX 81 - MC 1000. Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> não confirmou uma edição ZX81 do Hearts — só apareceram
> edições para ZX Spectrum. Nada foi presumido pelo nome: o
> que está implementado são as regras clássicas do Hearts
> (abaixo), em código, desenhos e sons 100% originais;
> nenhuma ROM foi baixada e nenhum código ou arte de
> qualquer original foi copiado. Antes de publicar,
> confirmar a edição ZX81 e, se as regras dela diferirem,
> ajustar ou trocar o título.

## O jogo

Você (sul) contra três CPUs (esquerda, norte e direita),
**meta 100, menor placar vence**. Cada mão:

1. **Distribuição:** 13 cartas para cada um. Sua mão vem
   ordenada por naipe (ouros, paus, espadas, copas).
2. **Passagem:** cada um passa **3 cartas** — na mão 1 para
   a esquerda, na 2 para a direita, na 3 para a frente e na
   4 não há passagem; o ciclo se repete. Marque as 3 e
   confirme com **ENTER**.
3. **Vazas:** quem tiver o **2 de paus** sai na primeira
   vaza, e é obrigatório sair com ele. É obrigatório
   **seguir o naipe**; sem o naipe, descarta qualquer carta,
   mas na **primeira vaza não caem pontos** (nada de copa
   nem dama de espadas, salvo só ter cartas de ponto).
   **Copas não sai** antes de ser quebrado (uma copa cair
   num descarte), salvo se você só tiver copas. Quem jogar
   a maior carta do naipe da saída leva a vaza e sai na
   seguinte (ás é a maior).
4. **Pontos:** cada **copa vale 1** e a **dama de espadas
   vale 13** — 26 pontos por mão. Quem pegar os 26 faz a
   **lua** e marca **−26** (os outros não marcam).

A partida acaba no fim da mão em que alguém bater **100**;
vence o **menor placar** (empate no menor: joga-se outra
mão). **ENTER** avança as telas de fim de mão e de partida.
**Q** encerra a sessão a qualquer momento.

Adaptações declaradas: lua vale −26 para quem a faz (sem a
opção de +26 para os outros); sem carta de troca nem
variantes (sem o valete de ouros valendo −10); a CPU passa
as/rei de espadas, copas altas e cartas altas (guarda a
dama se tiver mais de duas espadas de proteção), descarta
a dama/as/rei de espadas e copas altas quando está sem o
naipe, foge por baixo da carta que está ganhando a vaza e
sai com carta baixa fora de copas; baralho de 52
embaralhado a cada mão. Na sua mão, o 10 aparece como **T**
nas cartas estreitas.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `hearts.wav/.cas`, `hearts-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `hearts-sg6.wav/.cas`, `hearts-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `hearts-mono.wav/.cas`, `hearts-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, cartas amarelas, naipes vermelhos (copas/ouros) e
azuis (espadas/paus), sua mão em cartas estreitas ordenadas
com a tecla de cada uma embaixo, a vaza no centro da mesa e
os pontos da mão no topo. A **monocromática RG6** é a fiel
ao ZX81, preto sobre branco. A **SG6** é a leitura em blocos
sobre fundo preto, com HUD em fonte mini 3×3 de blocos e a
mão em faixa de blocos com o valor de cada carta.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py hearts-sg6`) e ainda não foi conferida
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

- Teclado: **ENTER** distribui; na passagem, **1–9, 0, A,
  B, C** marcam/desmarcam as cartas (exatamente 3) e
  **ENTER** confirma; nas vazas, a mesma tecla joga a carta
  daquela posição (carta ilegal — fora do naipe, copa antes
  de quebrar, ponto na primeira vaza, sair sem o 2 de paus
  — é recusada com som de erro); **ENTER** avança o fim da
  mão/partida; **Q** encerra a sessão.
- Joystick 1: esquerda/direita passeia pelo cursor
  (sublinhado na tela; na passagem há uma posição extra de
  confirmar depois da última carta), **fogo** distribui,
  marca/desmarca, confirma a passagem, joga a carta do
  cursor e avança as telas de fim.

## Construção e testes

Fonte único em `src/hearts.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15427 bytes / `$3D43`, CG6 BASIC
15180 / `$3F21`; mono gaming 15385 / `$3D19`, mono BASIC
15138 / `$3EF7`; SG6 gaming 14548 / `$39D4`, SG6 BASIC
14301 / `$3BB2`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): **partida
completa** jogada de verdade na matriz simulada — título,
ajuda e volta, início por teclado; mão 1 com passagem para
a esquerda (confirmar com 2 cartas e quarta carta
recusados; as/rei de espadas e ás de copas conferidos na
mão da esquerda), saída obrigatória com o 2 de paus do
jogador (outra carta recusada) e as **13 vazas** jogadas
carta a carta, com soma dos pontos da mão = 26 e placar
conferido (17/2/0/7); mão 2 com passagem para a direita
(cartas conferidas na mão da direita) e placar adiantado
pelo harness para 70 a 100/100/100 (declarado; o baralho de
cada mão também é arranjado pelo harness antes de
distribuir, todo o jogo é pela matriz — o harness lê a mão
e a vaza da memória para escolher a carta legal, como quem
vê a tela), fechando a partida com vitória do jogador pelo
menor placar; volta ao título e, em máquina fresca, início
por fogo (joystick) com distribuição, marcação das 3 cartas
pelo cursor/fogo, confirmação na posição extra e carta
jogada pelo fogo. **37/37 verificações em cada versão**
(CG6, SG6 e mono RG6). Previews de título e de jogo (vaza
em andamento, sua vez) das três versões gerados pelo
harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
