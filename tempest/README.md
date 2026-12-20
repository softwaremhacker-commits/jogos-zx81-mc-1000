# Tempest — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Tempest**. A edição ZX81 foi
**confirmada em descrição pública**: o *Sinclair User*
nº 16 resenhou o Tempest da **Mikro-Gen para o ZX81 16K**
(£3,95) — a nave fica na borda da tela, uma horda de
invasores atravessa vindo da **direita**, é preciso
destruí-los sem ser atingido pelos **mísseis** lançados
contra a nave nem pelos **espinhos que ficam atrás dos
spinners**; o jogo é por **setores** e, destruídos todos
os alienígenas de um setor, a nave se move para a direita
e entra no setor seguinte; os níveis de jogo vão de
**1 (o mais difícil) a 5 (o mais fácil)**
(https://sinclairuser.com/016/softwre.htm). A coleção
pública de fitas ZX81 também registra a fita Tempest
(https://www.zx81stuff.org.uk/updates.html). Nenhuma ROM
foi baixada e nenhum código, desenho ou som do original
foi copiado; faixas, desenhos e sons foram criados para
o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 25 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Oito **faixas horizontais**. A nave guarda a borda
esquerda — sobe e desce entre as faixas, avança e recua
um pouco — e **atira para a direita**. Os invasores
atravessam vindos da direita:

- o **invasor comum** muda de faixa em direção à nave
  (a partir do setor 2, ou já no nível difícil) e, ao
  alcançar a borda, **persegue a nave ao longo dela**;
- o **spinner** avança deixando **espinhos** atrás de si
  na faixa, recua e volta;
- o **tanque** (do setor 3) **se divide em dois
  invasores** ao ser atingido;
- os invasores lançam **mísseis** para a esquerda; o
  tiro da nave pode **interceptar** o míssil.

Destruídos todos os alienígenas do setor, abre a janela
de **warp**: por alguns segundos ainda dá para mudar de
faixa e atirar nos espinhos; depois a nave **atravessa
para a direita** e espinho na faixa mata — o warp se
repete até atravessar. Do setor 2 em diante, algumas
faixas já começam com espinhos no fundo. **Superzapper
(Z)** uma vez por setor limpa os invasores ativos sem
pontos. No título, **1 a 5** escolhem o nível (1 difícil,
5 fácil, como no ZX81): mudam velocidade, ritmo de
entrada e frequência dos mísseis. **3 vidas**, vida extra
a cada 10.000 pontos. Pontos: invasor 100, spinner 150,
tanque 100, míssil interceptado 10, espinho 5, setor
limpo 250 + 50 por setor.

Acrescentados e declarados (adaptações desta conversão,
pois a descrição pública do ZX81 não detalha valores):
o desenho em faixas horizontais com a nave na borda
esquerda, os pontos, o tanque que se divide, o
superzapper de um uso por setor, a janela de warp com
tempo para atirar nos espinhos, a perseguição ao longo
da borda, a interceptação de mísseis, os espinhos
pré-colocados, os tempos e velocidades exatos, pausa e
suporte a joystick. Adaptação de cor: a paleta CSS=0 do
MC6847 não tem preto, então a versão colorida usa
**fundo azul, nave verde, invasores vermelhos, spinner
e espinhos amarelos**; na SG6 o fundo é preto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `tempest.wav/.cas`, `tempest-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `tempest-mono.wav/.cas`, `tempest-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `tempest-sg6.wav/.cas`, `tempest-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, guias de faixa amarelas, nave verde,
invasores vermelhos, spinner e espinhos amarelos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o campo em blocos sobre fundo preto
(guias azuis, nave verde, invasores vermelhos, spinner
e espinhos amarelos), com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py tempest-sg6`) e ainda não foi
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

No título: **1–5** escolhem o nível (1 difícil, 5 fácil),
**H** abre a ajuda, **M**/espaço/ENTER começam pelo
teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Nas faixas:

- **Q** sobe, **A** desce, **O** recua, **P** avança
  (também **7** sobe, **6** desce, **5** recua, **8**
  avança). Combinações valem (diagonais).
- **M** ou **espaço** atira (teclado, segurar repete);
  **fogo** atira (joystick).
- **Z** superzapper, uma vez por setor (só teclado).
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/tempest.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental da nave,
dos invasores, dos espinhos, dos tiros, dos mísseis e do
HUD). `./build.sh` recompila as três versões nas duas
fitas e confere BSS < `$4000`. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15029 bytes / `$3BB5`, CG6 BASIC
14782 / `$3D93`; mono gaming 15066 / `$3BDA`, mono BASIC
14819 / `$3DB8`; SG6 gaming 14911 / `$3B3F`, SG6 BASIC
14664 / `$3D1D`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, escolha de nível 1 e 5,
ajuda e volta, início pelo teclado no setor 1,
movimentos Q/A/O/P e diagonal, tiro que abate invasor
por 100, spinner que deixa espinho, tiro que remove
espinho por 5, interceptação de míssil por 10, tanque
que se divide em dois, superzapper sem pontos, invasor
que alcança a borda e persegue, míssil que mata a nave
e relança o setor, warp ao limpar o setor (atirar no
espinho antes, morrer no espinho e repetir a janela,
atravessar e avançar de setor), pausa e retomada com
ENTER, fim de jogo ao perder a última vida com recorde,
abandono com T e, em máquina fresca, joystick (fogo
começa, quatro direções, diagonal e tiro).
**39/39 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste (a de
jogo com cena montada pelo smoke para mostrar nave,
invasor, spinner, tanque, espinhos e míssil) e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/tempest.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `tempest.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3BB5`).
- `tempest-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3D93`).
- `tempest-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3BDA`).
- `tempest-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3DB8`).
- `tempest-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3B3F`).
- `tempest-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3D1D`).
- `tempest*.map` — símbolos dos builds (o smoke lê as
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
