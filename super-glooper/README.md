# Super Glooper — CCE MC-1000

**Substituto declarado do 3D Tunnel** na sequência 28: o
*3D Tunnel* (New Generation Software, 1983, de Malcolm
Evans) **não teve edição ZX81** — as descrições públicas o
listam só para o ZX Spectrum 16K/48K (a Wikipedia traz
plataforma ZX Spectrum e a Spectrum Computing, ZX-Spectrum
16K/48K). No lugar dele entra o **Super Glooper**, clássico
com **edição ZX81 confirmada em catálogo público**: a
Sinclair Library lista *Super Glooper* para **ZX81 16K,
1982**, e a resenha da *Computer & Video Games* o descreve
como jogo da Psion para o ZX81 16K em que o Glooper pinta
os corredores de um de cinco labirintos fugindo de quatro
guardas, com quatro escudos nos cantos que invertem a caça
e permitem matar os guardas.

Fontes públicas consultadas:
<https://en.wikipedia.org/wiki/3D_Tunnel>,
<https://spectrumcomputing.co.uk/alt/5453/ZX-Spectrum/3D_Tunnel>
e <https://www.zx-spectrum-archive.uk/titles/27664-super-glooper>.

Conversão homebrew em implementação original a partir
dessas descrições públicas das regras. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; labirintos, desenhos e sons foram criados para o
hardware do MC-1000. O jogo bônus do lado B da fita
original (*Frogs*) não faz parte desta conversão.

Preparado por Marcelo Coelho Silva.

Sequência 28 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você é o **Glooper** e sua tarefa não é comer pontos: é
**pintar todos os corredores do labirinto**. São **cinco
labirintos** de **16×20 casas** (172, 172, 172, 172 e 166
corredores), em volta: fechar o quinto reabre o primeiro,
com guardas mais rápidos a cada volta. Casa nova pintada
vale **10 pontos**; o placar de baixo mostra o percentual
pintado e uma barra de progresso. Pintar tudo fecha o
labirinto com **bônus de 500** e abre o seguinte. O
movimento é contínuo: a direção pedida entra na próxima
esquina livre, e encostar na parede para. Não há túnel
lateral: o labirinto é fechado.

Quatro **guardas** perseguem o Glooper com personalidades:
um persegue, um embosca quatro casas à frente, um
flanqueia por trás e um é tímido (persegue de longe, foge
de perto). Nos **quatro cantos** há **escudos** piscando:
pintar um escudo vale **50 pontos** e, por cerca de 7
segundos (menos nos níveis altos, piscando no fim), os
guardas fogem e podem ser caçados em cadeia — **200, 400,
800 e 1600** no mesmo escudo — e o guarda caçado renasce
no centro depois de alguns segundos. Encostar num guarda
normal custa uma das **3 vidas** e relança os atores
**mantendo a pintura já feita**. Vida extra a cada 5.000
pontos e trégua breve ao entrar em cada labirinto.

Adaptações declaradas desta conversão: os cinco
labirintos são desenhos próprios de 16×20 (os do original
não foram copiados); as descrições públicas não trazem a
pontuação exata, então valores de casa/escudo/guarda,
bônus de fechamento, duração do escudo, personalidades
dos guardas, percentual pintado, pausa e suporte a
joystick são desta conversão. Adaptação de cor: a paleta
CSS=0 do MC6847 não tem preto, então a versão colorida usa
**fundo azul, paredes e guardas vermelhos, pintura verde,
Glooper e escudos amarelos** (guardas fugindo ficam azuis,
piscando em amarelo no fim do escudo); na monocromática a
pintura é preta sobre o fundo branco, e na SG6 o fundo é
preto e as paredes são azuis.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `super-glooper.wav/.cas`, `super-glooper-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `super-glooper-mono.wav/.cas`, `super-glooper-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `super-glooper-sg6.wav/.cas`, `super-glooper-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, pintura verde, guardas vermelhos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com a pintura em preto. A **SG6** é o labirinto
em blocos sobre fundo preto, com HUD em fonte mini 3×3;
como a cor do SG6 é por byte de 2×3 blocos, paredes e
corredores vizinhos dividem a cor do byte e o desenho
fica mais áspero que nas outras duas — é o limite do
modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco, e o placar SG6 usa fonte mini de blocos. O
**EMU1000 não renderiza SG6**: a versão foi testada em
harness próprio que decodifica o SG6
(`tests/smoke_z80.py super-glooper-sg6`) e ainda não foi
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

As fitas foram geradas com `-Cz--fast` (para emulador); em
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

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **I** sobe e **Q** desce (também **7**/**6**); no
  joystick, cima/baixo. A direção pedida entra na
  próxima esquina livre.
- **ENTER**, **M**/espaço (teclado) ou **fogo**
  (joystick) pausam e retomam.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/super-glooper.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o reg7 reescrito a cada varredura, desenho incremental do
Glooper, dos guardas, das casas pintadas e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14297 bytes / `$38D9`, CG6 BASIC
14050 / `$3AB7`; mono gaming 13846 / `$3716`, mono BASIC
13599 / `$38F4`; SG6 gaming 14613 / `$3A15`, SG6 BASIC
14366 / `$3BF3`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no labirinto 1 com 172 corredores, movimentos
O/P/I/Q e cursores 5/8, parede que bloqueia, casa pintada
de 10, escudo de 50 que põe os guardas a fugir, guarda
caçado por 200 e cadeia de 400, escudo que acaba,
contato que mata mantendo a pintura, labirinto pintado
com bônus avançando para o labirinto 2, pausa e retomada
com ENTER, fim de jogo ao perder a última vida com
recorde, abandono com T e, em máquina fresca, joystick
(fogo começa, esquerda, direita, sobe, desce e fogo
pausa/retoma). **35/35 verificações em cada versão**
(CG6, mono RG6 e SG6). As prévias saem do framebuffer
desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/super-glooper.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `super-glooper.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$38D9`).
- `super-glooper-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3AB7`).
- `super-glooper-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3716`).
- `super-glooper-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$38F4`).
- `super-glooper-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3A15`).
- `super-glooper-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3BF3`).
- `super-glooper*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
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
