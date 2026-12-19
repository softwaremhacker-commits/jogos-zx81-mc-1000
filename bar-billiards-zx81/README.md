# Bar Billiards — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Bar Billiards** do Sinclair ZX81
(Meow Micros, 1983, 16K) e das regras públicas do jogo de
mesa inglês: mesa de uma só ponta, nove buracos na
superfície, pinos guardando os buracos do diamante e
tacadas sempre do D. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; desenhos,
física e sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 16 do conjunto ZX 81 - MC 1000. Nota de
catálogo: não se confirmou um *Pool* para ZX81 — os
*Pool* da CDS Microsystems e da Bug-Byte (1983) são do
ZX Spectrum —; este clássico ZX81 confirmado da mesma
família de mesa e taco entra no lugar dele. Não publicado
no GitHub.

## O jogo

Mesa vertical com o D embaixo. Buracos: fileira do fundo
**30-20-10-20-30**, diamante **50-100-50** e o **200**
perto do D, guardado pelo pino preto; pinos brancos ao
lado do 100. São sete bolas brancas e uma vermelha
(começa no ponto, entre o D e o pino preto); encaçapar a
**vermelha vale o dobro** do buraco. Cada tacada sai do
D com uma bola do depósito (branca, ou a vermelha se ela
estiver no depósito) e precisa tocar outra bola.

- Encaçapou: os pontos entram na **série** (break) e o
  mesmo jogador taca de novo.
- Tocou sem encaçapar: a série é guardada no total e a
  vez passa.
- Falta sem contato ou derrubando pino branco: perde a
  série e a vez passa.
- Derrubar o **pino preto zera o total** e a série.
- Bola que volta para trás da linha de baulk: perde os
  pontos da tacada (a série anterior é guardada) e a vez
  passa.

Adaptações declaradas: a partida é por **número de
tacadas por jogador** (8, 12 ou 16, escolha no título)
em vez do relógio da mesa de bar, com **1 ou 2 jogadores**
na mesma mesa; sem a bola final especial do regulamento
inglês. Se as 8 bolas estiverem na mesa, a mais perto do
baulk é recolhida para a tacada. Mira com guia pontilhado
e força de 1 a 10; física com colisões bola-bola, tabelas
e atrito do pano em 4 subpassos por quadro.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `bar-billiards-zx81.wav/.cas`, `bar-billiards-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `bar-billiards-zx81-mono.wav/.cas`, `bar-billiards-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `bar-billiards-zx81-sg6.wav/.cas`, `bar-billiards-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
pano verde, tabelas e buracos azuis, bolas brancas
amarelas, vermelha vermelha com cruz, pinos brancos
amarelos e o pino preto desenhado em vermelho para não
confundir com o buraco de 200. A **monocromática RG6**
é a fiel ao ZX81, preto sobre branco, com os valores
50/100/200 escritos ao lado dos buracos do diamante. A
**SG6** é a mesa em blocos sobre fundo preto, com HUD em
fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. Cada célula de caractere do SG6 (2×3 blocos) tem
uma cor só, então células vizinhas podem herdar a cor
uma da outra nas células compartilhadas. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
bar-billiards-zx81-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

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

No título: **1/2** escolhem o número de jogadores, **V**
gira as tacadas por jogador (8/12/16), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo mira de joystick (não misture as direções no
meio da partida).

Na mira:

- **O/P** giram a mira (joystick: esquerda/direita).
- **Z/X** movem a bola dentro do D.
- **Q/A** ajustam a força (joystick: cima/baixo).
- **R** troca a bola da tacada pela vermelha do depósito
  (e volta para a branca).
- **M**/espaço/ENTER (ou **fogo**) tacam.
- **ENTER** pausa e retoma durante a rolagem.
- **T** abandona a partida e volta ao título. No fim,
  **M**/fogo volta ao título.

## Construção e testes

Fonte único em `src/bar-billiards-zx81.c` (as três
versões saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910, desenho incremental de bolas, guia de
mira e HUD). `./build.sh` recompila as três versões nas
duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15269 bytes / `$3CA5`, CG6 BASIC
15022 / `$3E83`; mono gaming 15303 / `$3CC7`, mono BASIC
15056 / `$3EA5`; SG6 gaming 14947 / `$3B63`, SG6 BASIC
14700 / `$3D41`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões),
jogados de verdade na matriz: título, ajuda e volta,
escolha de 8 tacadas, início pelo teclado, abertura
mirada pelas teclas (bola em 67, força 6) encaçapando a
vermelha no buraco de 50 pelos 100 pontos dobrados com a
série continuando, troca para a vermelha do depósito com
R e volta, tacada de contato sem ponto guardando a série
de 100 no total, pino preto zerando o total, falta sem
contato, partida completa de 8 tacadas até o fim com
vencedor e recorde, partida de 2 jogadores com a vez
passando após tacada sem ponto, pausa e retomada com
ENTER durante a rolagem, abandono com T e, em máquina
fresca, joystick (fogo começa, esquerda/direita miram,
fogo taca e derruba o pino preto). **28/28 verificações
em cada versão** (CG6, mono RG6 e SG6). As prévias saem
do framebuffer desse teste. As faltas de pino branco e
de volta ao baulk estão implementadas, mas não foram
exercitadas pelo roteiro automático.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/bar-billiards-zx81.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `bar-billiards-zx81.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3CA5`).
- `bar-billiards-zx81-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3E83`).
- `bar-billiards-zx81-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3CC7`).
- `bar-billiards-zx81-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3EA5`).
- `bar-billiards-zx81-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$3B63`).
- `bar-billiards-zx81-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$3D41`).
- `bar-billiards-zx81*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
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
