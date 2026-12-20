# Galactic Trooper — CCE MC-1000

**Troca declarada**: o título pedido para esta vaga da
sequência 30 era *Galactic Warriors*, mas as descrições
públicas mostram *Galactic Warriors* apenas no **ZX
Spectrum 16K** (Abacus, 1984, de Michael Lee; resenhas na
Crash e na Personal Computer News, "OTHER VERSIONS: None")
— **sem edição ZX81**. O substituto é **Galactic Trooper**,
clássico do ZX81 ainda não convertido neste conjunto.

**Edição ZX81 confirmada em descrições públicas**: a
Sinclair Library traz *Galactic Trooper* (1983, **Romik**,
ZX81 16K) e reproduz a descrição e uma resenha
contemporânea: as naves de desembarque da força galáctica
ficam **em formação em colunas no topo da tela** e você
move sua nave **pelo rodapé** tentando destruir o máximo
da força antes de ser obliterado; a **nave-mãe** que serve
à força **passeia acima das fileiras e vale 500 pontos**;
os **drones valem 20** se atingidos antes de descer e
**40 se apanhados no ar**; os **discos** (naves de
desembarque) têm **pontuação misteriosa**; há **nave extra
aos 10.000 pontos** e **três níveis de habilidade**, com a
dificuldade aumentando conforme se joga; **se uma nave de
desembarque tocar o solo, você perde sua base de tiro**.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
desenhos e sons foram criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 30 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A formação de **18 drones em 6 colunas × 3 fileiras** fica
no topo; de tempos em tempos um drone **desce** rumo ao
solo. A base desliza pelo rodapé e atira um míssil por
vez: drone na formação vale **20**, drone descendo vale
**40**. A **nave-mãe** atravessa acima das fileiras de
tempos em tempos e vale **500** — para acertá-la é preciso
uma coluna livre, porque o míssil acerta o primeiro alvo
no caminho. O **disco de desembarque** desce devagar com
pontuação misteriosa de **100 a 300**; se tocar o solo,
você perde uma base. Bombas dos drones em descida (e do
disco) também destroem a base. São **3 bases**, com
**nave extra aos 10.000 pontos**. Limpar a formação abre
a onda seguinte, com descidas e bombas mais frequentes;
no título, **O/P** escolhe um dos **três níveis**, que
acelera descidas e bombas desde a primeira onda.

Adaptações declaradas desta conversão: as descrições
públicas não trazem a grade nem as taxas, então são desta
versão a grade 6×3, os valores do mistério (100–300 em
passos de 50), as 3 bases, as bombas, o disco surgindo a
meia-altura, o drone que pousa sem acertar a base voltando
à formação, os intervalos de descida/bomba/nave-mãe/disco,
o teto de 30.000 pontos, a pausa e o suporte a joystick.
Adaptação de cor: a paleta CSS=0 do MC6847 não tem preto,
então a versão colorida usa **fundo azul, drones vermelhos
e amarelos, nave-mãe amarela e vermelha, disco vermelho,
base verde/amarela/vermelha sobre solo verde e míssil
amarelo**.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `galactic-trooper.wav/.cas`, `galactic-trooper-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `galactic-trooper-mono.wav/.cas`, `galactic-trooper-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `galactic-trooper-sg6.wav/.cas`, `galactic-trooper-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, formação vermelha e amarela. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o jogo em blocos sobre fundo preto,
com HUD em fonte mini 3×3; pela grade grossa, a nave-mãe
passa rente ao HUD.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py galactic-trooper-sg6`) e ainda não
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

No título: **O/P** escolhe o nível (1, 2 ou 3), **H** abre
a ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **M**/espaço (teclado) ou **fogo** (joystick): atira.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/galactic-trooper.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto pelo
AY-3-8910 com o reg7 reescrito a cada varredura, desenho
incremental da base, dos drones, da nave-mãe, do disco,
das bombas e do míssil, com apagamento só da área
exposta). `./build.sh` recompila as três versões nas duas
fitas e confere BSS < `$4000`. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11056 bytes / `$2C30`, CG6 BASIC
10809 / `$2E0E`; mono gaming 11101 / `$2C5D`, mono BASIC
10854 / `$2E3B`; SG6 gaming 11261 / `$2CFD`, SG6 BASIC
11014 / `$2EDB`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80`), jogados de verdade na matriz
simulada: título no nível 1, O/P ciclando os três níveis,
ajuda e volta, início pelo teclado na onda 1 com formação
de 18 e 3 bases, movimentos O/P, tiro destruindo drone da
formação por 20 e drone descendo por 40, nave-mãe por
500, disco pelo mistério de 250, nave extra ao cruzar
10.000, disco tocando o solo perdendo a base e retomando
na mesma onda, bomba na base perdendo outra, pausa e
retomada com ENTER, onda limpa abrindo a onda 2 com
formação nova, fim de jogo sem bases com recorde, volta
ao título, abandono com T e, em máquina fresca, joystick
(fogo começa, esquerda, direita e fogo atira matando por
20). **32/32 verificações em cada versão** (CG6, mono RG6
e SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/galactic-trooper.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `galactic-trooper.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$2C30`).
- `galactic-trooper-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$2E0E`).
- `galactic-trooper-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2C5D`).
- `galactic-trooper-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$2E3B`).
- `galactic-trooper-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$2CFD`).
- `galactic-trooper-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$2EDB`).
- `galactic-trooper*.map` — símbolos dos builds (o smoke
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
