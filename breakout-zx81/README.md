# Breakout — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Breakout** do Sinclair ZX81
(J.K. Greye Software, 1981; outras edições ZX81 da CDS e
da Macronics, 1981–82): a raquete embaixo rebate a bola
contra uma parede de tijolos. Mantida a regra distintiva
descrita para a versão ZX81: cada tijolo nasce **libra**
(£) — o primeiro acerto o transforma em **dólar** ($) e
o segundo o remove —, com **dez bolas** e o objetivo de
limpar a parede inteira somando o máximo de dinheiro.
Nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado; desenhos, padrões de parede e
sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 15 do conjunto ZX 81 - MC 1000. Nota de
catálogo: não houve *The Hobbit* para ZX81 (o jogo da
Melbourne House/Beam, 1982, é do ZX Spectrum 48K e de
outras máquinas, não do ZX81); este clássico ZX81
confirmado entra no lugar dele. Não publicado no GitHub.

## O jogo

Parede de **7×5 tijolos**. Libra vale **+$5** ao virar
dólar e **+$10** ao sumir; limpar a parede rende bônus
de **$1000**. A partida é limpar **1, 3 ou 5 paredes**
(escolha no título), com **10 bolas** para a partida
inteira: perder a bola desconta uma e a próxima nasce
presa na raquete, esperando o saque. Limpar todas as
paredes escolhidas é a vitória; acabar as bolas encerra
a partida. Recorde da sessão na tela final e placar do
modo de jogo espelhando o dinheiro.

Regras desta conversão, declaradas onde as descrições
públicas não detalham:

- Cinco padrões de parede em ciclo: **cheia** (35
  tijolos), **xadrez com base** (21), **pirâmide** (23),
  **colunas** (26) e **fortaleza** (moldura e cruz, 27).
- **Sete ângulos** de rebatida conforme o ponto da
  raquete que a bola toca, com efeito do movimento dela;
  a bola acelera um pouco a cada 10 acertos e a cada
  parede, e a raquete encolhe nas paredes seguintes.
- Três velocidades no título (**lenta, normal, rápida**;
  na lenta a raquete é um pouco maior), como nas edições
  ZX81 com escolha de velocidade.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `breakout-zx81.wav/.cas`, `breakout-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `breakout-zx81-mono.wav/.cas`, `breakout-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `breakout-zx81-sg6.wav/.cas`, `breakout-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, parede verde, fileiras de tijolos vermelhas,
amarelas e verdes com a libra desenhada em azul, dólar
em moldura com `$` amarelo, raquete amarela e bola
vermelha. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco, libra em branco sobre tijolo preto
e dólar em moldura preta. A **SG6** é a parede em blocos
sobre fundo preto (libra cheia, dólar em cruz), com o
HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. Cada célula de caractere do SG6 (2×3 blocos) tem
uma cor só, então células vizinhas podem herdar a cor
uma da outra nas células compartilhadas (visível nas
fileiras da parede). O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py breakout-zx81-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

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

No título: **1/2/3** escolhem 1, 3 ou 5 paredes (ou
**O/P**), **V** gira a velocidade, **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o **fogo** do
joystick começa no modo joystick. Quem abre pelo fogo
joga de joystick (não misture as direções no meio da
partida).

Na partida:

- **O/P** movem a raquete (joystick: esquerda/direita).
- **M**/espaço/ENTER (ou **fogo**) sacam a bola presa.
- **ENTER** pausa e retoma (joystick: cima pausa/retoma).
- **T** abandona a partida e volta ao título. Entre
  paredes, **M**/fogo abre a próxima; no fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/breakout-zx81.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910,
desenho incremental de bola, raquete e tijolo atingido;
física em 4 subpassos por quadro para a bola não
atravessar tijolo nem raquete). `./build.sh` recompila as
três versões nas duas fitas e confere BSS < `$4000`. Sem
soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11137 bytes / `$2C81`, CG6 BASIC
10890 / `$2E5F`; mono gaming 11174 / `$2CA6`, mono BASIC
10927 / `$2E84`; SG6 gaming 10699 / `$2ACB`, SG6 BASIC
10452 / `$2CA9`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões),
jogados de verdade na matriz por jogador automático que
prevê onde a bola cruza a raquete e varia o ponto de
rebatida: título, ajuda e volta, escolha de 1 parede e
velocidade rápida, início por teclado, saque, pausa e
retomada, **partida completa de 1 parede vencida**
limpando os 35 tijolos libra→dólar com os $1525
conferidos (35×$15 + bônus de $1000) e placar espelhado,
partida de 3 paredes limpando a primeira e abrindo a
segunda (xadrez, 21 tijolos, raquete menor), abandono
com T e, em máquina fresca, joystick (fogo começa e saca,
direções rebatem e acertam tijolos, bola perdida de
propósito desconta das dez). **25/25 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/breakout-zx81.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `breakout-zx81.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$2C81`).
- `breakout-zx81-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2E5F`).
- `breakout-zx81-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2CA6`).
- `breakout-zx81-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2E84`).
- `breakout-zx81-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2ACB`).
- `breakout-zx81-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2CA9`).
- `breakout-zx81*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.
