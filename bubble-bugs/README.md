# Bubble Bugs — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 32 era *W*H*B*, mas ele **não é ZX81**: as
descrições públicas mostram *W*H*B* (Bob Smith /
Cronosoft, 2009 — cubo 1×2 rolando pela grade até
parar em pé sobre a saída, no espírito de *Bloxorz*,
com interruptores, divisores, vidro, blocos que
quebram e teleportes) só para **ZX Spectrum 48K**, sem
edição ZX81 confirmável. O substituto é **Bubble
Bugs** (Romik Software, **ZX81 16K, 1983**), ainda não
convertido no conjunto (conferido contra as pastas do
repositório e o catálogo) e confirmado em descrições
públicas da época — a resenha da *ZX Computing*
(junho de 1984) e os catálogos ZX81 descrevem: a
**nave-mãe fixa no canto inferior esquerdo**, sob
ataque dos bubble bugs; o veículo **corre pela base
da tela atirando mísseis** para estourar as bolhas; os
bugs **soltam bombas** que danificam tanto o veículo
quanto a nave-mãe; bug atingido **se estilhaça** e os
estilhaços também ferem; veículo atingido recebe um
**veículo de resgate** enviado da nave-mãe para
reparos; cada míssil consome **1 de combustível**, o
tanque leva **10** e é preciso **voltar à nave-mãe
para reabastecer** (se secar longe dela, o resgate vem
em auxílio); e a **velocidade de ataque vai de 1
(fácil) a 10 (impossível)**. Fontes públicas
consultadas:
<https://www.zx-spectrum-archive.uk/titles/24751-bank-robber>
(resenha da época transcrita, com a descrição do
Bubble Bugs) e <https://en.wikipedia.org/wiki/List_of_ZX81_games>
(Bubble Bugs, 1983, Romik Software). Para o *W*H*B*:
<https://oldschool-gaming.com/whb/> e
<https://www.zx-spectrum-archive.uk/titles?letter=W&tag=1575>
(W*H*B, 2009, ZX-Spectrum 48K).

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 32 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick; em
seguida a tela **VELOCIDADE** deixa escolher o ataque
de **1** (fácil) a **10** (impossível) com
esquerda/direita e confirmar com M/fogo. A velocidade
muda o flutuar das bolhas e a cadência das bombas.

O veículo corre **pela base da tela** (só esquerda e
direita), com a **nave-mãe fixa no canto inferior
esquerdo**. O míssil é único por vez e **cada tiro
gasta 1 de combustível**: o tanque leva **10**.
Encostar na nave-mãe **reabastece até 10**; se o
tanque secar longe dela, o **veículo de resgate** sai
da mãe, abastece 5 e volta.

**Bombas** dos bugs e **estilhaços** das bolhas
estouradas ferem o veículo e a nave-mãe. Acerto no
veículo soma **2 de dano** e chama o resgate, que
**repara 1** ao chegar (durante o resgate o veículo
fica parado e protegido); com **6 de dano** o veículo
é destruído e a partida acaba. A nave-mãe aguenta
**6 de dano**; se cair, a partida também acaba.

Cada bolha estourada vale **50 pontos**. Limpar a
onda rende bônus de **100 × número da onda** e traz a
seguinte com uma bolha a mais (de 4 até o teto de 6),
flutuando mais rápido e bombardeando mais. O recorde
fica guardado só na sessão.

Adaptações declaradas desta conversão: as descrições
públicas não detalham pontuação, contagem de bolhas
por onda nem quantos acertos cada nave tolera, então
50 pontos por bolha, ondas de 4 a 6 bolhas, dano 2
com reparo de 1 pelo resgate, teto de 6 de dano no
veículo e na mãe, resgate abastecendo 5 quando o
tanque seca, míssil único, teto de 5 bombas e 4
estilhaços simultâneos e ondas seguintes mais rápidas
são leitura jogável das regras descritas. O placar
satura em 32000 (inteiro de 16 bits). Pausa e suporte
a joystick são do padrão do conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `bubble-bugs.wav/.cas`, `bubble-bugs-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `bubble-bugs-mono.wav/.cas`, `bubble-bugs-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `bubble-bugs-sg6.wav/.cas`, `bubble-bugs-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, bolhas verdes e vermelhas, veículo e
míssil amarelos, bombas e estilhaços vermelhos, nave-
mãe verde. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco. A **SG6** é o jogo em blocos sobre
fundo preto, com HUD em fonte mini 3×3; como a cor do
SG6 é por byte de 2×3 blocos, elementos vizinhos
dividem a cor do byte — é o limite do modo, declarado
aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S
é **global** na porta `$80` — a tela inteira é texto,
SG4 ou SG6, **sem misturar texto com blocos**. Por
isso título, ajuda, placar e mensagens da versão SG6
vão em letras de bloco. O **EMU1000 não renderiza
SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py bubble-bugs-sg6`)
e ainda não foi conferida no MAME4droid nem em
hardware real.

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

As fitas foram geradas com `--fast` (para emulador);
em hardware real pode ser preciso regenerar sem essa
opção pelo `build.sh`.

## Controles

No título: **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa
no modo joystick. Na escolha da velocidade,
esquerda/direita mudam entre 1 e 10 e M/fogo confirma.
Quem abre pelo fogo dirige de joystick (não misture os
dispositivos no meio da partida: o **Q** do teclado é
a mesma linha do "baixo" do joystick 1, e quem começa
escolhe o dispositivo).

Na partida:

- **5** esquerda, **8** direita (também **O** esquerda
  e **P** direita); no joystick, esquerda e direita. O
  veículo corre pela base; encostar na nave-mãe, à
  esquerda, reabastece.
- **M**/espaço (teclado) ou **fogo** (joystick):
  **atira** o míssil para cima, um por vez, gastando 1
  de combustível.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/bubble-bugs.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental: só veículo, míssil, bombas,
estilhaços, resgate e as bolhas em movimento são
redesenhados). `./build.sh` recompila as três versões
nas duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com
BSS < `$4000`): CG6 gaming 13408 bytes / `$3560`, CG6
BASIC 13161 / `$373E`; mono gaming 13448 / `$3588`,
mono BASIC 13201 / `$3766`; SG6 gaming 12601 /
`$3239`, SG6 BASIC 12354 / `$3417`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de
verdade na matriz simulada: título, ajuda e volta,
início pelo teclado com escolha da velocidade (trava
no 1, 8 sobe até 10 e trava, 5 volta ao 1), partida
na onda 1 com 4 bolhas, tanque 10 e sem dano, correr
8/5 pela base e borda direita segurando, míssil
estourando bolha por 50 pontos gastando 1 de
combustível e soltando estilhaços, bomba ferindo o
veículo (dano 2) com resgate reparando 1 e voltando à
mãe, bomba ferindo a nave-mãe, tanque seco chamando
resgate que abastece 5, encostar na mãe reabastecendo
até 10, velocidade 10 movendo as bolhas mais rápido
que a 1, onda limpa avançando para a onda 2 com 5
bolhas e bônus, pausa e retomada com ENTER, abandono
com T, fim de jogo por dano total no veículo e volta
ao título e, em máquina fresca, joystick (fogo começa,
direita sobe a velocidade para 2, esquerda/direita
correm, fogo atira e estoura bolha gastando
combustível, ENTER pausa/retoma). **38/38 verificações
em cada versão** (CG6, mono RG6 e SG6). As prévias
saem do framebuffer desse teste e foram conferidas
visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso só o teste no MAME4droid do Marcelo
confirma (e, para o SG6, se o driver do MAME renderiza
o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

## Arquivos

- `src/bubble-bugs.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `bubble-bugs.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3560`).
- `bubble-bugs-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$373E`).
- `bubble-bugs-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3588`).
- `bubble-bugs-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3766`).
- `bubble-bugs-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3239`).
- `bubble-bugs-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3417`).
- `bubble-bugs*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as seis variantes com o
  z88dk local do projeto do Freeway e confere BSS <
  `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo
  e do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` —
  idem, da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem,
  da versão em blocos SG6.

Preparado por Marcelo Coelho Silva.
