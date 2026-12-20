# Namtir Raiders — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 31 era *Super Spy*, mas ele **não é ZX81**: as
descrições públicas mostram *Super Spy* (Richard
Shepherd Software, 1982, também lançado como *Shaken
but Not Stirred*) só para **ZX Spectrum 48K** (e
Commodore 64), sem edição ZX81 confirmável. O primeiro
substituto cogitado, *Meteor Storm*, já tinha sido
convertido na sequência 29 deste conjunto, então a
pasta duplicada dele nesta sequência foi apagada. O
substituto é **Namtir Raiders** (Artic Computing,
**ZX81, 1982**, de J. Ritman), ainda não convertido no
conjunto (conferido contra as pastas do repositório e
o catálogo) e confirmado em descrições públicas da
época — resenhas de software ZX81 da *Sinclair User*
(fevereiro de 1983) e congêneres descrevem: invasores
descendo **sem escudos no chão**, com a base podendo
**subir e se mover entre eles** para atirar; **quatro
frotas**, navios cada vez maiores até a nave-mãe
gigante; navios da primeira frota valendo **100
pontos** e os da quarta **1000**; **cinco bases**;
**três velocidades** a escolher; chuva de bombas; se
navios de uma frota **escaparem**, a mesma frota se
**regenera**; e, conforme a frota cai, os restantes
ficam **mais rápidos**. Fontes públicas consultadas:
<https://sinclairuser.com/011/arcade.htm> e
<https://spectrumcomputing.co.uk/zxsr.php?id=29152>.

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; os
desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 31 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick; em
seguida a tela **RITMO** deixa escolher a velocidade
**1 LENTO**, **2 MEDIO** ou **3 RAPIDO** com
esquerda/direita e confirmar com M/fogo. O ritmo muda
a marcha da frota, a cadência e a velocidade das
bombas.

A base se move **livremente nas quatro direções** —
inclusive subindo para o meio dos invasores, que é a
graça do original — e na **diagonal** com duas teclas
juntas. Não há escudos: o que protege é reflexo. O
tiro é único por vez; segurar o fogo atira de novo
assim que o anterior sai. Bomba que acerta, ou encostar
num invasor, custa uma das **5 bases**; a base nova
nasce embaixo, invulnerável por cerca de 3 segundos.

As **quatro frotas** marcham de lado a lado descendo
a cada borda, e aceleram conforme perdem navios:

| Frota | Navios | Tamanho | Pontos por navio |
|---|---|---|---|
| 1 | 18 (6×3) | pequeno | **100** |
| 2 | 15 (5×3) | médio | 300 |
| 3 | 10 (5×2) | grande | 600 |
| 4 | 4 (2×2) | nave-mãe gigante | **1000** |

Limpar uma frota avança para a seguinte; **chegar à
frota 4 rende uma base extra** (uma vez por ciclo).
Limpar a frota 4 fecha o ciclo e volta à frota 1 um
nível mais rápida. Se a frota **descer até o fundo e
escapar**, ela **se regenera inteira igual** — a mesma
frota de novo, sem perder base, mas sem avançar. O
recorde fica guardado só na sessão.

Adaptações declaradas desta conversão: as descrições
públicas não detalham contagem nem tamanho dos navios
de cada frota, então 18/15/10/4 navios em formações
6×3, 5×3, 5×2 e 2×2, com tamanhos crescentes, são
leitura jogável de "navios maiores até a nave-mãe"; os
valores intermediários **300** e **600** interpolam os
100 e 1000 confirmados nas pontas. As fontes divergem
no detalhe das bases (cinco bases; uma resenha fala em
quatro mais uma extra ao chegar à quarta frota, outra
em cinco que aguentam cinco acertos) — aqui são **5
bases desde o início, com base extra ao chegar à
frota 4**, reconciliando as duas. Contato com invasor
custando base, invulnerabilidade breve da base nova,
tiro único, teto de 6 bombas simultâneas, fuga
definida pela frota atingindo o fundo da tela e
ciclos seguintes mais rápidos são leitura jogável das
regras descritas. O placar satura em 32000 (inteiro de
16 bits). Pausa e suporte a joystick são do padrão do
conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `namtir-raiders.wav/.cas`, `namtir-raiders-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `namtir-raiders-mono.wav/.cas`, `namtir-raiders-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `namtir-raiders-sg6.wav/.cas`, `namtir-raiders-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, fileiras de invasores verdes e vermelhas,
base e tiro amarelos, bombas vermelhas. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é a frota em blocos sobre fundo
preto, com HUD em fonte mini 3×3; como a cor do SG6 é
por byte de 2×3 blocos, elementos vizinhos dividem a
cor do byte — é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py namtir-raiders-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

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
modo joystick. Na escolha do ritmo, esquerda/direita
mudam entre 1, 2 e 3 e M/fogo confirma. Quem abre pelo
fogo dirige de joystick (não misture os dispositivos no
meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8**
  direita (também **O** esquerda e **P** direita); no
  joystick, as quatro direções. Duas direções juntas
  movem na **diagonal**. A base sobe até entre os
  invasores — encostar neles custa uma base.
- **M**/espaço (teclado) ou **fogo** (joystick):
  **atira** para cima, um tiro por vez.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/namtir-raiders.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental: só base, tiro, bombas e a frota
em marcha são redesenhados). `./build.sh` recompila as
três versões nas duas fitas e confere BSS < `$4000`.
Sem soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 11831 bytes / `$2F37`, CG6 BASIC
11584 / `$3115`; mono gaming 11854 / `$2F4E`, mono
BASIC 11607 / `$312C`; SG6 gaming 11473 / `$2DD1`, SG6
BASIC 11226 / `$2FAF`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com escolha do ritmo (8 sobe até travar no 3,
5 volta ao 1), partida na frota 1 com 18 invasores, 5
bases e placar 0, movimentos livres 8/5/7/6, diagonal
8+7, borda segurando a base, tiro derrubando invasor
por 100 pontos, bomba custando uma base, base nova
invulnerável ignorando bomba, contato com invasor
custando base, ritmo 3 marchando mais rápido que o 1,
frota limpa avançando para a frota 2 de navios
maiores, chegada à frota 4 com base extra e 4
naves-mãe (navio da frota 3 valendo 600), ciclo
completo voltando à frota 1 no nível seguinte (navio
da frota 4 valendo 1000), frota escapada regenerando
igual, pausa e retomada com ENTER, abandono com T, fim
de jogo ao perder a última base e volta ao título e,
em máquina fresca, joystick (fogo começa, direita sobe
o ritmo para 2, quatro direções com Q descendo, fogo
atira e derruba invasor, ENTER pausa/retoma). **43/43
verificações em cada versão** (CG6, mono RG6 e SG6). As
prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/namtir-raiders.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `namtir-raiders.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$2F37`).
- `namtir-raiders-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3115`).
- `namtir-raiders-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2F4E`).
- `namtir-raiders-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$312C`).
- `namtir-raiders-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$2DD1`).
- `namtir-raiders-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$2FAF`).
- `namtir-raiders*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo
  e do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem,
  da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem,
  da versão em blocos SG6.

Preparado por Marcelo Coelho Silva.
