# Invasion Force — CCE MC-1000

**Substituto declarado:** *Moon Cresta* não tem edição
ZX81 confirmada nas descrições públicas — é o arcade da
Nichibutsu (1980), com conversões da Incentive Software
para ZX Spectrum, Commodore 64, BBC Micro, Amstrad CPC,
Dragon 32 e X68000. No lugar dele, nesta sequência entra
o clássico ZX81 confirmado **Invasion Force** (Artic
Computing Ltd, ZX81 16K, 1982), ainda não convertido no
conjunto. Conversão homebrew em implementação original a
partir das descrições públicas: nave-mãe alienígena
enorme no topo, esquadra de bombardeiros à frente dela
(1000 pontos cada um), parede/campo de força movendo-se
da direita para a esquerda tapando a linha de tiro —
é preciso furar buracos no campo para acertar o que está
atrás, e as áreas escuras do campo reparam a nave-mãe;
bombardeiro abatido quebra em fragmentos que valem
pontos extras; dois níveis de jogo. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; desenhos e sons foram criados para o hardware
do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 26 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A base fica embaixo e se move na horizontal, com **um
tiro por vez**. No topo cruza a **nave-mãe**, enorme,
com casco de vários tiros (barra no canto inferior);
à frente dela, **6 bombardeiros** em duas fileiras
cruzam a tela e soltam bombas. Entre a base e os
alienígenas corre o **campo de força**: faixa de 16
células que desliza da direita para a esquerda.

- Célula **sólida** (amarela) tapa o tiro: o tiro fura
  um **buraco** (10 pontos) e só pelo buraco o tiro
  alcança bombardeiros e nave-mãe.
- Célula **escura** (vermelha) atingida **repara a
  nave-mãe** (+1 de casco, até o máximo da onda) e
  volta a ser sólida — evite acertar nela.
- Bomba inimiga que bate em célula do campo também
  abre buraco e se apaga; pelo buraco, ela desce até
  a base.
- **Bombardeiro abatido vale 1000** e quebra em **2
  fragmentos** que caem em diagonal: fragmento abatido
  vale **100**, fragmento que toca a base mata (e o
  campo barra fragmento que bate em célula fechada).
- **Destruir a nave-mãe** fecha a onda e soma o
  **bônus** restante (começa em 2000 e cai com o tempo
  depois que os bombardeiros acabam). A onda seguinte
  tem casco mais duro e bombas mais frequentes.
- **Dois níveis de jogo** (tecla **D** no título):
  1 normal, 2 difícil (campo mais rápido, casco maior,
  bombas mais frequentes e rápidas).
- São **3 vidas**, com vida extra a cada 10.000
  pontos; morrer relança a mesma onda. Há uma breve
  trégua ao entrar em cada onda.

Adaptações declaradas desta conversão: o número de
bombardeiros (6), os tiros de casco da nave-mãe por
onda/nível, o bônus de 2000 e seu decaimento, os
valores do buraco (10) e do fragmento (100), a bomba
e o fragmento barrados pelo campo, pausa, suporte a
joystick e as velocidades. Adaptação de cor: a paleta
CSS=0 do MC6847 não tem preto, então a versão colorida
usa **fundo azul, nave-mãe e campo amarelos,
bombardeiros, células escuras e bombas vermelhos, base
verde**; na SG6 o fundo é preto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `invasion-force.wav/.cas`, `invasion-force-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `invasion-force-mono.wav/.cas`, `invasion-force-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `invasion-force-sg6.wav/.cas`, `invasion-force-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul estrelado, nave-mãe amarela, bombardeiros
vermelhos, campo amarelo com células escuras vermelhas,
base verde. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco. A **SG6** é o jogo em blocos sobre
fundo preto, com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py invasion-force-sg6`) e ainda não foi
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

No título: **H** abre a ajuda, **D** alterna o nível
1/2, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **M** atira (teclado); **fogo** atira (joystick). Um
  tiro por vez.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/invasion-force.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental da base, da nave-mãe, dos
bombardeiros, da faixa do campo, dos tiros, das bombas,
dos fragmentos e do HUD). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14464 bytes / `$3980`, CG6 BASIC
14217 / `$3B5E`; mono gaming 14502 / `$39A6`, mono BASIC
14255 / `$3B84`; SG6 gaming 14332 / `$38FC`, SG6 BASIC
14085 / `$3ADA`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, D alternando
o nível 1/2, início pelo teclado com 6 bombardeiros e
nave-mãe, campo deslizando, movimentos O/P, tiro que
fura célula sólida por 10, tiro em célula escura que
repara a nave-mãe, tiro pelo buraco que abate
bombardeiro por 1000 e solta fragmentos, fragmento
abatido por 100, bomba barrada pelo campo, bomba que
mata e relança a onda, fragmento que mata no contato,
tiro que fere a nave-mãe, nave-mãe destruída fechando a
onda com bônus e onda seguinte com casco maior, pausa e
retomada com ENTER, fim de jogo ao perder a última vida
com recorde, abandono com T e, em máquina fresca,
joystick (fogo começa, esquerda, direita e fogo atira).
**33/33 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/invasion-force.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `invasion-force.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3980`).
- `invasion-force-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3B5E`).
- `invasion-force-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$39A6`).
- `invasion-force-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3B84`).
- `invasion-force-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$38FC`).
- `invasion-force-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$3ADA`).
- `invasion-force*.map` — símbolos dos builds (o smoke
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

Preparado por Marcelo Coelho Silva.
