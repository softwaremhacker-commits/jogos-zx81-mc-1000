# Crazy Balloon — CCE MC-1000

Conversão homebrew em implementação original a partir da
descrição pública do **Crazy Balloon** para Sinclair ZX81
16K publicado na *Sinclair Programs* de dezembro de 1983
(p. 28), de Glyn Emmett: manobrar o balão pelo campo
minado com as teclas 5 a 8, evitando as minas mortais e a
cerca elétrica que cerca o campo; contato com mina custa
uma das 3 vidas; ao chegar ao nível 10 ganha-se uma vida
extra; resgatar os feridos rende pontos extras e
completar o nível rende o bônus regressivo. Nenhuma ROM
foi baixada e nenhum código, desenho, labirinto ou som do
original foi copiado (a listagem da revista não foi usada
como fonte de código nem de mapa); labirintos, desenhos e
sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 17 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O balão parte de um canto do campo minado (16×15 células)
e precisa pousar na zona **G** do canto oposto. Como no
original, ele **não para**: a tecla escolhida fixa o rumo
e ele segue até outra tecla mudar a direção. Minas e a
cerca da borda matam (3 vidas; ao morrer, relança da
largada, parado). Cada ferido resgatado vale **50
pontos** (dois por nível). O **bônus começa em 1000** e
cai com o tempo; pousar soma o bônus restante e avança
de nível. Ao **chegar ao nível 10, vida extra** (uma
vez). Quatro labirintos originais se alternam (espelhados
nos níveis pares), com largada e pouso trocando de canto.

Acrescentados e declarados (não constam da descrição do
original): balanço lateral do balão (±1 px perpendicular
ao rumo, que entra na colisão), uma **mina patrulha** que
cruza uma fileira livre, uma **mina intermitente** que
alterna acesa (mortal) e apagada (passável) a cada ~1,5 s
— sempre em atalho opcional, nunca na única passagem —,
escolha de velocidade 1–3 no título, pausa e suporte a
joystick. A partir do nível 6 a patrulha acelera e do
nível 8 o balão anda um passo mais rápido.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `crazy-balloon.wav/.cas`, `crazy-balloon-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `crazy-balloon-mono.wav/.cas`, `crazy-balloon-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `crazy-balloon-sg6.wav/.cas`, `crazy-balloon-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
campo azul, minas/cerca verdes com pontos vermelhos,
balão e feridos amarelos, pouso verde com G amarelo,
patrulha e mina intermitente vermelhas. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o campo em blocos sobre fundo preto
(paredes azuis sem pontos — no SG6 cada célula de
caractere tem uma cor só, e o ponto recolore a célula
inteira), com HUD em fonte mini 3×3; cada célula do
labirinto é 4×3 elementos, alinhada à célula de
caractere, sem herança de cor entre fileiras.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py crazy-balloon-sg6`) e ainda não foi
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

No título: **1/2/3** escolhem a velocidade, **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture as direções no
meio da partida).

No campo (o rumo persiste até outra tecla):

- **5** esquerda, **8** direita, **6** baixo, **7** cima
  (as teclas do original; também **O/P/A/Q**).
- Joystick: direções fixam o rumo do mesmo jeito.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/crazy-balloon.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910, desenho incremental do balão, da
patrulha e do HUD). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10853 bytes / `$2B65`, CG6 BASIC
10606 / `$2D43`; mono gaming 10890 / `$2B8A`, mono BASIC
10643 / `$2D68`; SG6 gaming 10530 / `$2A22`, SG6 BASIC
10283 / `$2C00`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz: título, ajuda e volta, velocidade 1, início
pelo teclado parado na largada, rumos 5/8/7/6
persistentes, pausa e retomada com ENTER, resgate de 50
pontos, morte na mina com relançamento, mina
intermitente acesa matando e apagada deixando passar,
pouso no nível 9 somando o bônus de 500 e a vida extra
no nível 10, nível 10 começando após a mensagem, fim de
jogo ao perder a última vida com recorde, abandono com T
e, em máquina fresca, joystick (fogo começa e as quatro
direções fixam o rumo). **29/29 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste. Os quatro labirintos foram
conferidos por busca em largura: pouso e feridos
alcançáveis da largada mesmo com a mina intermitente
acesa.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/crazy-balloon.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `crazy-balloon.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$2B65`).
- `crazy-balloon-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2D43`).
- `crazy-balloon-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2B8A`).
- `crazy-balloon-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2D68`).
- `crazy-balloon-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2A22`).
- `crazy-balloon-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2C00`).
- `crazy-balloon*.map` — símbolos dos builds (o smoke lê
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
