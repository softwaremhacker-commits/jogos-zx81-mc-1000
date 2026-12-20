# Ground Attack — CCE MC-1000

**Edição ZX81 confirmada em descrição pública.** O
*Ground Attack* nasceu no ZX Spectrum 16K (Silversoft,
1982, tipo Scramble), e o anúncio da Silversoft na
*Sinclair User* de setembro de 1983 anuncia a versão
ZX81: "GROUND ATTACK (ZX) — Finally... a version of the
Spectrum best seller for ZX81 owners, true to the
original", listada a £3.95 entre os jogos ZX81 da casa.
As regras públicas (anúncio da época, do qual a edição
ZX81 se diz fiel ao original): pilotar a nave por
cavernas tortuosas destruindo os lançadores de mísseis
e os depósitos de combustível inimigos, com lasers,
bombas, explosões, pontuação contínua, foguetes,
depósitos de combustível e alienígenas aéreos.

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; os
desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 29 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A nave voa **sem parar** da esquerda para a direita:
primeiro sobre a superfície aberta, depois a caverna
fecha por cima e o corredor vai estreitando até o fim
do setor. No solo, **lançadores de mísseis** (vermelhos)
disparam **foguetes** para cima e **depósitos de
combustível** (amarelos) reabastecem quando destruídos —
o **combustível cai sem parar** (barra COMB no HUD) e
ficar sem ele custa uma vida. **Alienígenas aéreos** vêm
de frente balançando. Duas armas: **laser** para a frente
e **bomba** em arco para os alvos do solo (o depósito
também pode ser destruído a laser). Pontos: lançador
**100**, depósito **80** (e +300 de combustível),
alienígena **50**, foguete **30**, setor vencido **500**.
Bater no terreno, num alienígena, num foguete, num alvo
do solo ou ficar sem combustível perde uma das **3
vidas** e relança o setor do começo (pontos ficam).
Vencer o setor leva ao seguinte, com corredor mais
estreito, alienígenas e foguetes mais frequentes. A
**velocidade (1–3)** é escolhida no título.

Adaptações declaradas desta conversão: o anúncio da
época não detalha valores, duração nem fases, então
pontos, comprimento do setor (220 colunas de rolagem),
três trechos de caverna cada vez mais estreitos, ritmo
do combustível e velocidade 1–3 no título são leitura
jogável das regras descritas; o terreno é gerado por
passeio aleatório suave (cada partida desenha uma
caverna nova dentro dos mesmos limites); controles no
padrão do conjunto, com bomba em tecla própria no
teclado e baixo+fogo no joystick; pausa e suporte a
joystick. Adaptação de cor: a paleta CSS=0 do MC6847
não tem preto, então a versão colorida usa **céu azul,
terreno verde, nave e depósitos amarelos, lançadores e
alienígenas vermelhos**; na SG6 o fundo é preto e o
terreno é azul.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `ground-attack.wav/.cas`, `ground-attack-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `ground-attack-mono.wav/.cas`, `ground-attack-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `ground-attack-sg6.wav/.cas`, `ground-attack-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
azul, terreno verde, alvos pela cor. A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco. A **SG6** é
a cena em blocos sobre fundo preto, com HUD em fonte
mini 3×3 e sem barra de combustível (só pontos, setor e
vidas); como a cor do SG6 é por byte de 2×3 blocos,
alvos e terreno vizinhos dividem a cor do byte e o
desenho fica mais áspero que nas outras duas — é o
limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py ground-attack-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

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

No título: **1/2/3** escolhem a velocidade, **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita); no joystick,
  as quatro direções.
- **M**/espaço (teclado) ou **fogo** (joystick) dispara
  o laser — segurar refira.
- **B** (teclado) ou **baixo+fogo** (joystick) solta a
  bomba.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/ground-attack.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental: terreno por faixas de diferença
entre colunas a cada rolagem, entidades apagadas e
redesenhadas por caixa). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15303 bytes / `$3CC7`, CG6 BASIC
15056 / `$3EA5`; mono gaming 15344 / `$3CF0`, mono BASIC
15097 / `$3ECE`; SG6 gaming 15227 / `$3C7B`, SG6 BASIC
14980 / `$3E59`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, escolha de velocidade 3 e
volta a 2, ajuda e volta, início pelo teclado no setor 1
com alvos à vista e tanque cheio, movimentos 5/8/7/6,
laser derrubando lançador (+100), bomba em depósito de
combustível (+80 e reabastece), laser em alienígena
(+50), lançador disparando foguete e laser abatendo
foguete (+30), morte sem combustível relançando o setor,
morte batendo no terreno, morte por alienígena, setor
limpo avançando para o setor 2, pausa e retomada com
ENTER, fim de jogo ao perder a última vida com recorde,
abandono com T e, em máquina fresca, joystick (fogo
começa, esquerda, direita, sobe, desce com Q, fogo
laser, baixo+fogo bomba, ENTER pausa/retoma).
**38/38 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/ground-attack.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `ground-attack.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3CC7`).
- `ground-attack-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3EA5`).
- `ground-attack-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3CF0`).
- `ground-attack-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3ECE`).
- `ground-attack-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3C7B`).
- `ground-attack-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3E59`).
- `ground-attack*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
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
