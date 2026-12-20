# Ant Attack — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 32 era *Antiquity Jones*, mas as descrições
públicas mostram esse jogo (Paul Jenkinson, 2012, o
plataforma feito com AGD em busca do cálice perdido de
Koo-Ram Kar) como edição só para **ZX Spectrum
48K/128K**, sem edição ZX81 confirmável. O substituto é
**Ant Attack** (Bob's Stuff, **ZX81 16K, 2013**, feito
com a bênção e ajuda de Sandy White, autor do original
de 1983), ainda não convertido no conjunto e confirmado
em descrições públicas: escolher ser o menino ou a
menina, entrar na cidade murada de Antescher, achar o
parceiro imobilizado e sair com ele pelo portão antes
que o relógio zere, fugindo das formigas gigantes e
usando granadas que também ferem humanos; dez resgates
dão a medalha de ouro.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 32 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **B** escolhe o menino e **G** a menina (o
parceiro a resgatar é sempre o outro), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Você
entra pelo portão no canto sudoeste de Antescher —
grade de 28×17 células com blocos de prédios gerados a
cada resgate — e a bússola do placar (**BUSQUE N/S/L/O**)
aponta para o parceiro. Chegar a até 3 células dele faz
ele seguir você célula a célula (**SAIA** aponta de
volta ao portão); sair com ele pelo portão vale o
**tempo restante do relógio multiplicado pelo número do
resgate** e abre o resgate seguinte, com o parceiro
cada vez mais longe do portão.

O relógio de cada resgate começa em **1001** e não
para: morrer não encerra o jogo — você volta ao portão
com saúde e granadas cheias, mas o relógio continua de
onde estava, e o jogo só acaba quando ele zera ou
quando os **dez resgates** rendem a **medalha de ouro**.
As formigas gigantes (2 no primeiro resgate, até 5)
caçam os dois humanos; mordida tira **25** dos **100**
de saúde (compartilhada pelo casal nesta leitura) e a
formiga recua atordoada. Para se defender, **M**/fogo
joga uma das **20 granadas** na direção encarada: ela
voa 3 células (para no bloco) e explode em 3×3, matando
formigas (**+50** cada) e ferindo humanos na área
(**−50** de saúde) — inclusive você. Recorde guardado
só na sessão.

Adaptações declaradas desta conversão: as descrições
públicas confirmam o tema e as regras acima (escolha
menino/menina, Antescher, parceiro que segue ao chegar
perto, relógio em 1001, pontos = tempo × resgates, 20
granadas que ferem humanos, morte sem fim de jogo com
relógio correndo, dez resgates e medalha), mas a vista
isométrica com altura, pulo/escalada nos blocos, as
quatro vistas e os arremessos de granada em quatro
distâncias do original viraram aqui vista de cima em
grade 28×17, blocos que só bloqueiam, bússola no lugar
do scanner e granada única de 3 células na direção
encarada; saúde 100 compartilhada, mordida −25,
explosão −50, formiga +50 e 2 a 5 formigas são leitura
jogável do tema descrito. Pausa e suporte a joystick
são do padrão do conjunto (o original não tinha
joystick).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `ant-attack.wav/.cas`, `ant-attack-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `ant-attack-mono.wav/.cas`, `ant-attack-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `ant-attack-sg6.wav/.cas`, `ant-attack-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, blocos verdes com janela, casal amarelo
(menino de pernas, menina de cabelo e saia), formigas
e portão vermelhos. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco, com todos distinguidos pela
silhueta (antenas e patas na formiga). A **SG6** é a
cidade em blocos sobre fundo preto, cada célula com 2×2
blocos e HUD em fonte mini 3×3: blocos azuis, jogador
amarelo, parceiro verde, formigas e portão vermelhos;
como a cor do SG6 é por byte de 2×3 blocos, células
vizinhas dividem a cor do byte — o portão é desenhado
por último para ficar vermelho, ao custo de tingir
parte da célula vizinha; é o limite do modo, declarado
aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py ant-attack-sg6`) e ainda não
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

No título: **B** menino, **G** menina, **H** ajuda,
**M**/espaço/ENTER começam pelo teclado e o **fogo** do
joystick começa no modo joystick. Quem abre pelo fogo
dirige de joystick (não misture os dispositivos no meio
da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita); no joystick,
  as quatro direções. O passo é célula a célula e bloco
  bloqueia; a última direção é a que a granada voa.
- **M**/espaço (teclado) ou **fogo** (joystick): joga
  granada na direção encarada.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/ant-attack.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o reg7 reescrito a cada varredura, desenho incremental:
só as células que mudam são redesenhadas). `./build.sh`
recompila as três versões nas duas fitas e confere BSS <
`$4000`. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14105 bytes / `$3819`, CG6 BASIC
13858 / `$39F7`; mono gaming 14138 / `$383A`, mono BASIC
13891 / `$3A18`; SG6 gaming 12900 / `$3364`, SG6 BASIC
12653 / `$3542`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, escolha menina/menino,
ajuda e volta, início pelo teclado no portão com relógio
1001/saúde 100/20 granadas/2 formigas, movimentos
5/8/7/6, bloco bloqueando, parceiro seguindo ao chegar
perto e célula a célula, fuga pelo portão pontuando
tempo × resgate e avançando com relógio novo, granada
matando formiga +50 gastando uma, granada ferindo
humano perto −50, sem granadas não joga, mordida −25,
morte voltando ao portão com saúde/granadas cheias e
relógio continuando, relógio zerado encerrando, pausa e
retomada com ENTER, abandono com T e, em máquina
fresca, joystick (fogo começa, quatro direções com Q
descendo, fogo joga granada e mata, ENTER
pausa/retoma). **36/36 verificações em cada versão**
(CG6, mono RG6 e SG6). As prévias saem do framebuffer
desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/ant-attack.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `ant-attack.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3819`).
- `ant-attack-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$39F7`).
- `ant-attack-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$383A`).
- `ant-attack-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3A18`).
- `ant-attack-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3364`).
- `ant-attack-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3542`).
- `ant-attack*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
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
