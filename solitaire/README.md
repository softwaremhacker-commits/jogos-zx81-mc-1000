# Solitaire — CCE MC-1000

Conversão homebrew em implementação original do
**Solitaire** (paciência clássica, Klondike) para o CCE
MC-1000, sequência 22 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão, então a edição ZX81 do
> Solitaire e as regras exatas dela **não foram confirmadas**
> — nada foi presumido pelo nome. O que está implementado
> são as regras clássicas da paciência Klondike (abaixo),
> em código, desenhos e sons 100% originais; nenhuma ROM foi
> baixada e nenhum código ou arte de qualquer original foi
> copiado. Antes de publicar, confirmar a edição ZX81 e, se
> as regras dela diferirem, ajustar ou trocar o título.

## O jogo

Baralho de 52 cartas, **sete colunas** de 1 a 7 cartas
(só a do topo virada), **monte e descarte** virando **uma
carta por vez** e **quatro fundos** que sobem do ás ao rei
por naipe. Nas colunas as cartas descem **alternando a
cor**; **coluna vazia só recebe rei**. Carta exposta da
coluna vira automaticamente. Reciclar o descarte de volta
ao monte é **ilimitado**, com penalidade.

Pontos: descarte→coluna **5**, descarte→fundo e
coluna→fundo **10**, virar carta da coluna **5**,
fundo→coluna **−15**, reciclar **−20** (piso zero). A
partida vence com as 52 cartas nos fundos; **N** embaralha
uma nova e **X** volta ao título.

Adaptações declaradas: virada de uma carta (sem opção de
três), reciclagem ilimitada com penalidade em vez de
limite de passagens, pontuação como acima, seleção de
sequência estendendo carta a carta com ENTER repetido na
mesma coluna, tecla **F** mandando o topo direto ao fundo
e cursor por pilhas (monte, descarte, fundos e colunas).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `solitaire.wav/.cas`, `solitaire-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `solitaire-sg6.wav/.cas`, `solitaire-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `solitaire-mono.wav/.cas`, `solitaire-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
feltro verde, cartas amarelas, naipes vermelhos
(copas/ouros) e azuis (espadas/paus), versos azuis
xadrez, seleção com moldura vermelha e cursor sublinhado.
A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco, versos em xadrez. A **SG6** é a leitura em blocos
sobre fundo preto: versos verdes sólidos, cartas viradas
com valor em letra de bloco e linha de base na cor do
naipe (vermelha ou amarela para os naipes pretos) e HUD
em fonte mini 3×3 de blocos. Em colunas muito altas o
deslocamento entre cartas encolhe para caber na tela (na
SG6, valores de cartas do meio podem ficar parcialmente
cobertos).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py solitaire-sg6`) e ainda não foi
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

- Teclado: **Q/A/O/P** move o cursor entre as pilhas,
  **ENTER** pega a carta (ou a sequência: ENTER de novo na
  mesma coluna pega mais uma carta virada) e solta na
  pilha do cursor; ENTER no monte vira carta. **D** vira
  do monte (ou recicla o descarte), **F** manda o topo da
  pilha do cursor para um fundo, **C** cancela a seleção,
  **N** nova partida, **X** volta ao título.
- Joystick 1: direções movem o cursor e **fogo** equivale
  ao ENTER (pega, estende a sequência, solta e vira do
  monte com o cursor nele).

## Construção e testes

Fonte único em `src/solitaire.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14256 bytes / `$38B0`, CG6 BASIC
14009 / `$3A8E`; mono gaming 14265 / `$38B9`, mono BASIC
14018 / `$3A97`; SG6 gaming 13269 / `$34D5`, SG6 BASIC
13022 / `$36B3`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões;
precisa do pacote Python `z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado conferindo a
distribuição real (monte 24, colunas 1–7 com versos
0–6), **D** virando carta, e cenários com a mesa arranjada
pelo harness — todo o jogo digitado de verdade na matriz
simulada — cobrindo **descarte→coluna com cores
alternadas, mesma cor recusada e cancelamento com C,
sequência de 3 estendendo a seleção e virando a carta
exposta, dama recusada e rei aceito em coluna vazia, ás e
2 para o fundo com F, F sem destino recusado, fundo→coluna
com penalidade de 15, reciclagem do descarte com a ordem
se repetindo e vitória montada (fundos A–D de cada naipe,
reis nas colunas, F quatro vezes até as 52 cartas)**;
volta ao título e, em máquina fresca, início por fogo
(joystick) com virada do monte, seleção e movimento pelo
fogo. **33/33 verificações em cada versão** (CG6, SG6 e
mono RG6). Previews de título e de jogo (distribuição
real após virar uma carta) das três versões gerados pelo
harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
