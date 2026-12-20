# Black Star — CCE MC-1000

**Substituto declarado do Gorf** nesta sequência: não se
confirmou edição ZX81 do Gorf nas descrições públicas —
o clássico de 1981 consta para o arcade e para conversões
domésticas posteriores (Atari, ColecoVision, VIC-20, C64,
BBC/Electron), sem ZX81; no Sinclair, só há versões de
ZX Spectrum, muito posteriores. O substituto é um clássico
ZX81 **confirmado em descrição pública**: *Black Star*, da
Quicksilva (1983), escrito por M. Sudworth, voo em primeira
pessoa pelo vale da base dos Guerrilheiros Cósmicos para
bombardear os dutos de energia.

Conversão homebrew em implementação original a partir das
descrições públicas do **Black Star**: a nave desce pelo
vale/trincheira da base, a **mira se move para os lados**,
as **bombas são limitadas** e caem sobre os **dutos de
energia** que passam, dá para **acelerar ou frear** (mais
rápido alcança mais dutos antes do limite de tempo, mas
gasta mais combustível), há um **radar com as naves que vêm
atrás** e mostradores de **tempo, bombas, combustível,
potência, velocidade e pontos**; ao fim de uma passagem,
prepara-se a próxima descida pelo vale. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; desenhos e sons foram criados para o MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 26 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Cada **passagem** é uma descida pelo vale: os dutos surgem
longe, no centro, e passam cada vez maiores. A bomba que
cair sobre um duto o destrói e vale **100 + 25 por ponto
de velocidade** — correr pontua mais. Duto que passa
alinhado com a mira **bate na nave** e tira potência: mire,
solte a bomba e saia da frente. São **20 bombas** por
passagem, uma por vez.

A distância da passagem avança com a velocidade (1 a 5);
o **tempo (45 s)** e o **combustível** correm sempre, e o
combustível gasta mais depressa quanto maior a velocidade.
Fechar a distância a tempo rende **500 + 10 por segundo
restante** e abre a próxima passagem, mais longa. Tempo ou
combustível zerados custam **potência** e relançam a
passagem. O **radar** no canto superior mostra o
perseguidor que vem atrás: devagar ele alcança e tira
potência, rápido ele fica para trás. São **3 de potência**,
com potência extra a cada 5.000 pontos. Há uma breve trégua
ao entrar em cada passagem.

Adaptações declaradas desta conversão: os valores exatos de
pontos, bombas, tempo e combustível por passagem, a escala
de velocidade 1–5, o duto alinhado que bate na nave, o
perseguidor único do radar e seu ritmo, a trégua inicial,
pausa e suporte a joystick. Adaptação de cor: a paleta
CSS=0 do MC6847 não tem preto, então a versão colorida usa
**céu azul, piso verde, paredes vermelhas, dutos e faixas
amarelos e mira vermelha**; na SG6 o céu é preto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `black-star.wav/.cas`, `black-star-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `black-star-mono.wav/.cas`, `black-star-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `black-star-sg6.wav/.cas`, `black-star-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
azul estrelado, vale verde de paredes vermelhas, dutos
amarelos. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco. A **SG6** é o vale em blocos sobre céu preto,
com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py black-star-sg6`) e ainda não foi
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

No título: **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na partida:

- **O** mira à esquerda, **P** à direita (também **5**
  esquerda e **8** direita); no joystick, esquerda/direita.
- **7** acelera, **6** freia (teclado); no joystick,
  **cima** acelera e **baixo** freia.
- **M** solta a bomba (teclado); **fogo** solta (joystick).
  Uma bomba por vez, 20 por passagem.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/black-star.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental da mira,
dos dutos, da bomba, das faixas do piso e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12269 bytes / `$30ED`, CG6 BASIC
12022 / `$32CB`; mono gaming 12312 / `$3118`, mono BASIC
12065 / `$32F6`; SG6 gaming 12345 / `$3139`, SG6 BASIC
12098 / `$3317`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado na passagem 1, mira O/P, acelerar com 7 e frear
com 6, bomba que destrói duto por 175 na velocidade 3,
sem bombas não atira, duto alinhado que bate e tira
potência, perseguidor do radar que alcança quem vai
devagar e fica para trás de quem corre, combustível que
gasta em velocidade alta, combustível zerado e tempo
zerado custando potência e relançando a passagem,
distância completa fechando a passagem com bônus e
abrindo a próxima, pausa e retomada com ENTER, fim de
jogo ao perder a última potência com recorde, abandono
com T e, em máquina fresca, joystick (fogo começa, mira
esquerda/direita, cima acelera, baixo freia e fogo solta
a bomba). **33/33 verificações em cada versão** (CG6,
mono RG6 e SG6). As prévias saem do framebuffer desse
teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/black-star.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `black-star.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$30ED`).
- `black-star-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$32CB`).
- `black-star-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3118`).
- `black-star-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$32F6`).
- `black-star-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3139`).
- `black-star-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3317`).
- `black-star*.map` — símbolos dos builds (o smoke lê as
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

Preparado por Marcelo Coelho Silva.
