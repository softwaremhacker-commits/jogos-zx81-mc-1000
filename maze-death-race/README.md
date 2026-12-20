# Maze Death Race — CCE MC-1000

**Troca declarada:** o título pedido para esta vaga era
**Dig Dug**, mas as descrições públicas não confirmam
edição ZX81 dele (as listas de plataformas não incluem o
ZX81; o anúncio da época era para o ZX Spectrum). O
substituto é **Maze Death Race** (PSS, Sinclair ZX81 16K,
1982), clássico confirmado do ZX81 ainda não convertido
neste conjunto: variante de Rally-X em que se dirige por
um labirinto gigante recolhendo bandeiras para completar
a fase, com carros perseguidores tentando bater no
jogador, armadilhas nas estradas (**pedras, óleo e
gelo**), **sem cortina de fumaça**; na versão ZX81 o
número de carros perseguidores é definido pelo jogador,
dá para escolher a velocidade dos carros da IA e se o
carro tem **momentum** (inércia) ou não. Recriação
original, escrita do zero a partir dessas descrições
públicas: nenhuma ROM foi baixada e nenhum código,
desenho, labirinto ou som do original foi copiado.

**Preparado por Marcelo Coelho Silva.**

Sequência 24 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Labirinto gigante de **47×45 células** (cerca de 9 vezes
a janela visível de 16×15, que segue o carro), gerado a
cada fase e sempre conexo. Recolha as **10 bandeiras**
(100 pontos cada; 1 ponto por célula nova percorrida)
para completar a fase (bônus 500 + 100 por fase + 50 por
vida). Os carros perseguidores caçam o jogador pelos
corredores; batida neles ou numa **pedra** custa uma das
**3 vidas** e relança na largada (a pedra sai na batida).
**Óleo** faz derrapar: o carro gira 90° e fica sem
controle por instantes. **Gelo** faz deslizar mais
rápido e sem virar. Não há cortina de fumaça; o fogo é
**freio** (adaptado e declarado). Fases seguintes geram
labirinto novo e, da fase 3, os perseguidores andam mais
rápido.

Opções no título, como no ZX81: **C** muda o número de
carros perseguidores (1–4, padrão 3), **V** a velocidade
da IA (1–3, padrão 2) e **B** liga/desliga o momentum
(padrão ligado: o carro continua no rumo até virar,
frear ou bater na parede; desligado, só anda com a
direção apertada). Acrescentados e declarados: 3 vidas,
valores de pontos, freio no fogo, pausa e suporte a
joystick.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `maze-death-race.wav/.cas`, `maze-death-race-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `maze-death-race-mono.wav/.cas`, `maze-death-race-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `maze-death-race-sg6.wav/.cas`, `maze-death-race-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
estradas verdes, paredes azuis, carro do jogador amarelo,
perseguidores vermelhos, bandeira vermelha, óleo
vermelho, gelo azul. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco. A **SG6** é o labirinto em
blocos sobre fundo preto, com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py maze-death-race-sg6`) e ainda não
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

No título: **C** carros, **V** velocidade da IA, **B**
momentum, **H** ajuda, **M**/espaço/ENTER começam pelo
teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na corrida:

- **Q** cima, **A** baixo, **O** esquerda, **P** direita
  (também **5** esquerda, **6** baixo, **7** cima, **8**
  direita).
- **M** ou **espaço** freia (teclado); **fogo** freia
  (joystick).
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/maze-death-race.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental dos carros; a janela redesenha ao
trocar de célula de câmera, com parede direto na VRAM).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 15463 bytes / `$3D67`, CG6 BASIC
15216 / `$3F45`; mono gaming 15494 / `$3D86`, mono BASIC
15247 / `$3F64`; SG6 gaming 14944 / `$3B60`, SG6 BASIC
14697 / `$3D3E`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título com opções padrão, C/V/B
mudando e voltando, ajuda e volta, início pelo teclado
com 10 bandeiras e 3 perseguidores, P com momentum
continuando após soltar, freio com M, O/Q/A, bandeira
recolhida (+100), pedra matando e relançando, óleo
derrapando e girando, gelo deslizando sem virar,
perseguidor matando e relançando, última bandeira
completando a fase e fase 2 começando, pausa e retomada
com ENTER, fim de jogo sem vidas com recorde, abandono
com T e, em máquina fresca, joystick (fogo começa,
quatro direções e freio). **36/36 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/maze-death-race.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `maze-death-race.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3D67`).
- `maze-death-race-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3F45`).
- `maze-death-race-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3D86`).
- `maze-death-race-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3F64`).
- `maze-death-race-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$3B60`).
- `maze-death-race-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$3D3E`).
- `maze-death-race*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem,
  da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.
