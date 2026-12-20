# Joust — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Joust**. A edição ZX81 foi
**confirmada em descrição pública**: catálogo público lista
*Joust* (1984, Steven Reid) para **ZX81 16K**, e o próprio
autor descreve a sua versão ZX81 em BASIC, com plataformas,
alguns avestruzes inimigos e um ovo caindo ao derrotar um
deles. As regras seguem as descrições públicas do clássico:
bater asas para voar sobre plataformas, a **lança mais alta
vence o duelo**, o derrotado vira **ovo** que choca um
cavaleiro novo se não for recolhido, **lava mortal** embaixo
e o **pterodáctilo** que surge com o tempo. Nenhuma ROM foi
baixada e nenhum código, desenho, arena ou som do original
foi copiado; arena, desenhos e sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 25 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O cavaleiro monta um avestruz numa arena de **seis
plataformas sobre lava**. Bater asas ganha altura, a
gravidade puxa para baixo, esquerda/direita aceleram com
inércia no ar (e correm no chão) e as **bordas laterais dão
a volta**. No duelo, quem está **mais alto** vence; empate
de altura **rebate os dois**. Inimigo derrotado vira ovo:
recolher vale **250**, esquecer faz chocar um cavaleiro novo
mais rápido. **Bounder vale 500** e, da onda 3, o **Hunter
vale 750** e persegue mais alto e mais rápido. Ondas de
3, 4, 5... inimigos (no máximo 4 em tela, o resto entra da
fila); a onda limpa quando não restam inimigos, ovos nem
fila. Depois de um tempo surge o **pterodáctilo**: só morre
para a lança alinhada e não mais baixa (**1000**); em
qualquer outro contato ele mata. Tocar a lava ou perder um
duelo custa uma das **3 vidas** e renasce na plataforma
central com invulnerabilidade breve (piscando); vida extra
a cada **10.000 pontos**.

Acrescentados e declarados (adaptações desta conversão):
arena própria de seis plataformas, sem a mão do troll da
lava, sem segundo jogador e sem bônus de sobrevivência/onda
de ovos; regra do pterodáctilo simplificada (lança alinhada
e não mais baixa), renascimento central com
invulnerabilidade, inimigo que cai na lava virando ovo com
pontos, pausa, suporte a joystick e os valores exatos de
física, tempos e tamanho das ondas. Adaptação de cor: a
paleta CSS=0 do MC6847 não tem preto, então a versão
colorida usa **fundo azul, plataformas e texto amarelos,
jogador verde, inimigos e lava vermelhos**; na SG6 o fundo
é preto, como no clássico.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `joust.wav/.cas`, `joust-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `joust-mono.wav/.cas`, `joust-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `joust-sg6.wav/.cas`, `joust-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, plataformas amarelas, avestruz verde contra inimigos
vermelhos sobre a lava vermelha. A **monocromática RG6** é
a fiel ao ZX81, preto sobre branco. A **SG6** é a arena em
blocos sobre fundo preto (plataformas azuis, jogador verde,
inimigos vermelhos, lava xadrez vermelho/amarelo), com HUD
em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py joust-sg6`) e ainda não foi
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

Na arena:

- **O** esquerda, **P** direita (também **5**/**8**):
  correm no chão e aceleram no ar.
- **M**, **espaço** ou **Q** (também **7**) batem asas;
  segurar repete as batidas. **A** (ou **6**) acelera a
  queda.
- No joystick: esquerda/direita dirigem, **fogo** ou
  **cima** batem asas e **baixo** acelera a queda.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/joust.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do
jogador, dos inimigos, dos ovos, do pterodáctilo e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14467 bytes / `$3983`, CG6 BASIC
14220 / `$3B61`; mono gaming 14504 / `$39A8`, mono BASIC
14257 / `$3B86`; SG6 gaming 15044 / `$3BC4`, SG6 BASIC
14797 / `$3DA2`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com 3 inimigos na onda 1, correr O/P, bater asas
e subir, gravidade, pouso na plataforma central, volta
pela borda lateral, duelo vencido pela lança mais alta
por 500 virando ovo, recolher o ovo por 250, ovo
esquecido chocando Hunter, empate rebatendo sem morte,
duelo perdido pela lança mais baixa com renascimento,
lava que mata, pterodáctilo que surge com o tempo, morre
para a lança alinhada por 1000 e mata por baixo, onda
limpa avançando para a onda 2 com 4 inimigos, pausa e
retomada com ENTER, fim de jogo ao perder a última vida
com recorde, abandono com T e, em máquina fresca,
joystick (fogo começa, esquerda, direita, fogo e cima
batem asas). **35/35 verificações em cada versão** (CG6,
mono RG6 e SG6). As prévias saem do framebuffer desse
teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/joust.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `joust.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3983`).
- `joust-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3B61`).
- `joust-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$39A8`).
- `joust-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3B86`).
- `joust-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3BC4`).
- `joust-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3DA2`).
- `joust*.map` — símbolos dos builds (o smoke lê as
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
