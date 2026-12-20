# Escape From Manhattan — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 31 era *Escape*, mas as descrições públicas
mostram esse jogo (New Generation Software, 1982, o
labirinto com dinossauros em que se procura o machado
para arrombar a porta) como edição só para **ZX
Spectrum**, sem edição ZX81 confirmável. O substituto é
**Escape From Manhattan** (CRL, **ZX81, 1983**), ainda
não convertido no conjunto e confirmado em descrições
públicas: Manhattan virou uma ilha-prisão em 1999, e o
agente entra de planador para resgatar o presidente e
sair com ele.

Conversão homebrew em implementação original a partir
dessa descrição pública. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 31 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa no
modo joystick. Você pousa de planador no canto sudoeste
da ilha (marca vermelha) e atravessa a cidade — grade
de 28×17 células com quarteirões de prédios gerados a
cada rodada — até o presidente (de cartola), escondido
no nordeste. Encostar nele vale **+500** e ele passa a
seguir você célula a célula; voltar com ele ao planador
vale **+1000 mais 5 por segundo restante** e abre o
nível seguinte. Documentos espalhados pelas ruas valem
**+100** cada.

Os guardas (vermelhos, de quepe) patrulham rumo ao
presidente e perseguem você quando chegam perto — com o
presidente a tiracolo, todos caçam você e andam mais
rápido. Encostar num guarda custa uma das **3 vidas** e
recomeça a tentativa no planador, sem o presidente. O
relógio também não espera: são **120 segundos** no nível
1, cinco a menos por nível (mínimo 60), e o tempo
esgotado custa uma vida. Para se defender, **M**/fogo
atira: guarda alinhado com você em linha ou coluna
aberta, a até 10 células, fica atordoado por alguns
segundos (pisca) e vale **+200**; são **6 munições** por
tentativa. A cada nível entra um guarda a mais (de 2 a
5) e eles andam mais rápido; escapar devolve uma vida
(máximo 3). Recorde guardado só na sessão.

Adaptações declaradas desta conversão: as descrições
públicas confirmam o tema (ilha-prisão em 1999, entrada
de planador, resgate do presidente) mas não detalham
grade, ritmo nem pontuação, então a cidade 28×17 com
quarteirões gerados, presidente seguindo o agente,
documentos +100, resgate +500, fuga +1000 com bônus de
tempo, guarda atordoado +200, 6 munições, 3 vidas,
relógio de 120 s caindo por nível e guardas de 2 a 5
são leitura jogável do tema descrito. Pausa e suporte a
joystick são do padrão do conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `escape-from-manhattan.wav/.cas`, `escape-from-manhattan-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `escape-from-manhattan-mono.wav/.cas`, `escape-from-manhattan-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `escape-from-manhattan-sg6.wav/.cas`, `escape-from-manhattan-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, prédios verdes com janela, agente e
presidente amarelos (distinguem-se pela silhueta:
cartola e corpo largo no presidente), guardas e
planador vermelhos, documentos amarelos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com os personagens distinguidos pela silhueta
(quepe no guarda, cartola no presidente). A **SG6** é a
cidade em blocos sobre fundo preto, cada célula com 2×2
blocos e HUD em fonte mini 3×3: prédios azuis, agente e
documentos amarelos, guardas e planador vermelhos e o
presidente verde; como a cor do SG6 é por byte de 2×3
blocos, células vizinhas dividem a cor do byte — o
planador é desenhado por último para ficar vermelho, ao
custo de tingir parte da célula vizinha; é o limite do
modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py escape-from-manhattan-sg6`) e
ainda não foi conferida no MAME4droid nem em hardware
real.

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

No título: **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa no
modo joystick. Quem abre pelo fogo dirige de joystick
(não misture os dispositivos no meio da partida: o **Q**
do teclado é a mesma linha do "baixo" do joystick 1, e
quem começa escolhe o dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita); no joystick,
  as quatro direções. O passo é célula a célula e prédio
  bloqueia.
- **M**/espaço (teclado) ou **fogo** (joystick): atira —
  só acerta guarda alinhado em linha/coluna aberta.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/escape-from-manhattan.c` (as três
versões saem de `-DMONO` e `-DSG6`), compilado com
z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ da ROM
não encadeada, tick próprio de 368 Hz, matriz lida
direto pelo AY-3-8910 com o reg7 reescrito a cada
varredura, desenho incremental: só as células que mudam
são redesenhadas). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13628 bytes / `$363C`, CG6 BASIC
13381 / `$381A`; mono gaming 13658 / `$365A`, mono BASIC
13411 / `$3838`; SG6 gaming 12835 / `$3323`, SG6 BASIC
12588 / `$3501`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no planador com 3 vidas/6 munições/2 guardas,
movimentos 5/8/7/6, prédio bloqueando, documento +100,
resgate do presidente +500 seguindo o agente, fuga pelo
planador com bônus de tempo e nível seguinte, tiro
atordoando guarda alinhado +200 gastando munição, sem
munição o tiro não sai, guarda encostando custando vida
e recomeçando no planador, tempo esgotado custando
vida, pausa e retomada com ENTER, abandono com T e, em
máquina fresca, joystick (fogo começa, quatro direções
com Q descendo, fogo atira e atordoa, ENTER
pausa/retoma). **32/32 verificações em cada versão**
(CG6, mono RG6 e SG6). As prévias saem do framebuffer
desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/escape-from-manhattan.c` — código-fonte completo
  e original (as três versões por `-DMONO`/`-DSG6`).
- `escape-from-manhattan.bin` / `.cas` / `.wav` —
  colorida principal (modo de jogo/TLOAD; BSS até
  `$363C`).
- `escape-from-manhattan-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$381A`).
- `escape-from-manhattan-mono.bin` / `.cas` / `.wav` —
  fiel monocromática principal (TLOAD; BSS até `$365A`).
- `escape-from-manhattan-mono-basic.bin` / `.cas` /
  `.wav` — fiel reserva (BSS até `$3838`).
- `escape-from-manhattan-sg6.bin` / `.cas` / `.wav` —
  blocos SG6 principal (TLOAD; BSS até `$3323`).
- `escape-from-manhattan-sg6-basic.bin` / `.cas` /
  `.wav` — SG6 reserva (BSS até `$3501`).
- `escape-from-manhattan*.map` — símbolos dos builds (o
  smoke lê as variáveis por eles).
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

Preparado por Marcelo Coelho Silva.
