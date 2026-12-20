# Ludo — CCE MC-1000

Conversão homebrew em implementação original do **Ludo**
(clássico jogo de tabuleiro de corrida e captura) para o
CCE MC-1000, sequência 23 do conjunto ZX 81 - MC 1000.
Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições
> públicas indicou um Ludo num compêndio de jogos ZX81 da
> Dymond Software (compendium recuperado de fita da época,
> citado em matéria sobre o acervo), mas a edição ZX81 em
> si e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome. O que está implementado
> são as regras clássicas do Ludo (abaixo), em código,
> desenhos e sons 100% originais; nenhuma ROM foi baixada
> e nenhum código ou arte de qualquer original foi
> copiado. Antes de publicar, confirmar a edição ZX81 e,
> se as regras dela diferirem, ajustar ou trocar o título.

## O jogo

Um jogador contra a CPU, **quatro peões para cada lado**
(você no canto superior esquerdo, CPU no inferior
direito). Na sua vez, **role o dado** e mova um peão:

- Sair da base **só com 6**, para a casa de saída.
- Tirar **6 joga de novo**.
- O circuito tem **52 casas**; depois dele, cada lado
  entra na sua **reta final** de cinco casas e precisa da
  **chegada exata** — passar do ponto não move aquele
  peão.
- Pousar numa casa do circuito ocupada por peão
  adversário **captura**: ele volta para a base. As casas
  **seguras** (saídas e estrelas, marcadas com ponto
  vermelho na CG6) protegem da captura.
- Sem nenhum peão jogável, **passe** a vez.
- Vence quem trouxer os **quatro peões** para casa.

A CPU escolhe, nesta ordem: chegada, captura, sair da
base, entrar na reta final e o peão mais avançado (empate
pelo primeiro peão). A tela mostra peões em casa de cada
lado, dado, capturas e o número da vez; os peões levam o
número 1–4 nas versões CG6 e monocromática.

Adaptações declaradas: dois lados em vez dos quatro do
tabuleiro clássico (um jogador contra a CPU), sem
bloqueio de dois peões na mesma casa, jogada extra só
pelo 6 (não por captura ou chegada) e a leitura
automática da CPU como acima. Encerrar a partida com
**Q**.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `ludo.wav/.cas`, `ludo-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `ludo-sg6.wav/.cas`, `ludo-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `ludo-mono.wav/.cas`, `ludo-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
tabuleiro em cruz amarelo sobre verde, seus peões e sua
reta final vermelhos, os da CPU azuis. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com a grade da cruz desenhada. A **SG6** é a
leitura em blocos sobre fundo preto: cada casa do
tabuleiro é um byte de caractere (2×3 blocos, para a cor
não vazar para a casa vizinha), tabuleiro à esquerda e
placar em fonte mini 3×3 à direita; os peões não levam
número e o peão do cursor fica amarelo.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título e ajuda da versão SG6 vão em letras de bloco. O
**EMU1000 não renderiza SG6**: a versão foi testada em
harness próprio que decodifica o SG6
(`tests/smoke_z80.py ludo-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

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

- Teclado: **ENTER** rola o dado, **1–4** move o peão
  direto (ou **Z/X** passeia pelo cursor e **ENTER**
  confirma), **ENTER** passa quando não há jogada, **Q**
  encerra a partida.
- Joystick 1: **fogo** rola, confirma o peão do cursor e
  passa quando não há jogada; esquerda/direita passeia
  pelo cursor.

## Construção e testes

Fonte único em `src/ludo.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o registrador 7 reescrito a cada varredura). `./build.sh`
recompila as três versões nas duas fitas (WAV+CAS com
`-Cz--fast`) e confere o limite duro de 16 KB. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12100 bytes / `$3044`, CG6 BASIC
11853 / `$3222`; mono gaming 12509 / `$31DD`, mono BASIC
12262 / `$33BB`; SG6 gaming 11280 / `$2D10`, SG6 BASIC
11033 / `$2EEE`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões;
precisa do pacote Python `z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado e **partida completa
até os quatro peões chegarem** — com o roteiro de dados
do harness (`dice_script`, vazio no jogo normal) e todo
o jogo digitado na matriz simulada, a escolha do peão
lida do estado a cada vez — cobrindo **sair da base sem
6 recusado, passagem, CPU saindo da base e andando,
capturas dos dois lados (2 × 2), 6 jogando de novo, a
CPU terminando com peões em 0/34/0/base e a vitória**;
segunda partida encerrada com Q; volta ao título e, em
máquina fresca, início por fogo (joystick) com rolagem
sem jogada, passagem pelo fogo, CPU saindo da base,
cursor pelo joystick, peão na base sem 6 recusado e peão
movido pelo fogo. **29/29 verificações em cada versão**
(CG6, SG6 e mono RG6). Previews de título e de jogo (vez
24, um peão em casa e capturas 2 × 1) das três versões
gerados pelo harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
