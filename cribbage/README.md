# Cribbage — CCE MC-1000

Conversão homebrew em implementação original do **Cribbage**
para o CCE MC-1000, sequência 22 do conjunto ZX 81 - MC 1000.
Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão, então a edição ZX81 do
> Cribbage e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome. O que está implementado são
> as regras clássicas do cribbage de dois jogadores (abaixo),
> em código, desenhos e sons 100% originais; nenhuma ROM foi
> baixada e nenhum código ou arte de qualquer original foi
> copiado. Antes de publicar, confirmar a edição ZX81 e, se
> as regras dela diferirem, ajustar ou trocar o título.

## O jogo

Você contra a CPU, **meta 121 pontos**, com barras de placar
na tela no lugar do tabuleiro de pinos. Cada mão:

1. **Distribuição:** seis cartas para cada um. O dealer
   alterna a cada mão (você dá a primeira).
2. **Descarte:** cada um manda duas cartas para o **crib**
   do dealer, ficando com quatro.
3. **Vira:** abre-se a carta inicial. Se for um valete, o
   dealer marca 2 na hora (*his heels*).
4. **Pegging:** quem não deu sai, e os dois alternam jogando
   uma carta por vez somando até **31** (figura vale 10).
   Pontua quem fizer **15 ou 31 (2)**, **par/trinca/quadra
   (2/6/12)** ou **sequência de 3 ou mais** com as últimas
   cartas jogadas, em qualquer ordem (vale o comprimento).
   Quem não puder jogar sem passar de 31 dá *"go"*
   automaticamente: o outro continua, e a última carta da
   série vale **1** (o 31 já vale 2 e quem não o jogou sai
   na série seguinte).
5. **Contagem**, nesta ordem: mão de quem não deu, mão do
   dealer e o crib — sempre as quatro cartas mais a vira,
   com a conta aberta na tela: **quinzes** (2 por combinação
   somando 15), **pares** (2 por par), **sequências**,
   **flush** (4 na mão, 5 com a vira; no crib só vale com
   as cinco) e **nobs** (valete do naipe da vira, 1). A mão
   máxima, 29, é três 5 e um valete com o quarto 5 virado
   no naipe do valete.

Quem bater **121 em qualquer fase vence na hora** — no
pegging, nos *heels* ou no meio da contagem, que para onde
estiver (se quem não deu fechar na contagem, o dealer não
conta). **ENTER** fecha a tela final. **Q** encerra a sessão
a qualquer momento.

Adaptações declaradas: sem corte para decidir o primeiro
dealer (você dá a primeira mão e alterna); distribuição
simplificada (suas seis, as seis da CPU, a vira é a carta
seguinte, sem corte ritual); *"go"* automático, sem botão de
passar; a CPU descarta guardando as quatro cartas de maior
valor próprio, com ajuste simples pelo crib (par ou quinze
descartado vale +2 se o crib é dela, −2 se é seu), e no
pegging joga a carta de maior ponto imediato (empate: a
primeira da mão); baralho de 52 embaralhado a cada mão.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `cribbage.wav/.cas`, `cribbage-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `cribbage-sg6.wav/.cas`, `cribbage-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `cribbage-mono.wav/.cas`, `cribbage-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, cartas amarelas, naipes vermelhos (copas/ouros) e
azuis (espadas/paus), descartes marcados com barra vermelha
e cartas já jogadas no pegging em bloco azul. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco.
A **SG6** é a leitura em blocos sobre fundo preto, com HUD
em fonte mini 3×3 de blocos e cartas em bloco com o valor
em letra de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py cribbage-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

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

- Teclado: **ENTER** distribui; **1–6** marca/desmarca o
  descarte (exatamente 2) e **ENTER** confirma; no pegging,
  **1–4** joga a carta (carta que não cabe é recusada);
  **ENTER** avança a contagem e fecha a partida; **Q**
  encerra a sessão.
- Joystick 1: esquerda/direita passeia pelo cursor
  (cartas e a posição de confirmar o descarte, sublinhados
  na tela), **fogo** distribui, marca/desmarca, confirma o
  descarte, joga a carta do cursor no pegging e avança a
  contagem.

## Construção e testes

Fonte único em `src/cribbage.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15631 bytes / `$3E0F`, CG6 BASIC
15384 / `$3FED`; mono gaming 15630 / `$3E0E`, mono BASIC
15383 / `$3FEC`; SG6 gaming 14899 / `$3B33`, SG6 BASIC
14652 / `$3D11`. A fita BASIC colorida fica a 19 bytes do
limite — qualquer acréscimo de código pede novo corte.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): **partida
completa até 121** jogada de verdade na matriz simulada —
título, ajuda e volta, início por teclado; mão 1 com
descartes recusados (confirmar com 1 carta, terceira
carta), pegging completo com par de 5, *"go"* e sequência
de 3 + última carta da CPU, e contagem 8 (CPU) / **29**
(jogador) / 8 (crib); mão 2 com dealer trocado, *his heels*
da CPU, jogada ilegal recusada, **31 exato**, quinze e
última carta, contagem 2 / 28 / 9; mão 3 com o placar
adiantado pelo harness para 100 a 100 (declarado) e o mesmo
baralho arranjado da mão 1 — o baralho de cada mão é
arranjado pelo harness antes de distribuir, todo o jogo é
pela matriz — fechando a partida na contagem do dealer sem
contar o crib; volta ao título e, em máquina fresca, início
por fogo (joystick) com distribuição, descarte pelo
cursor/fogo e carta jogada pelo fogo no pegging. **54/54
verificações em cada versão** (CG6, SG6 e mono RG6).
Previews de título e de jogo (pegging da mão 1, sua vez com
o J na mão) das três versões gerados pelo harness e
conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
