# Galaxy Jailbreak — CCE MC-1000

**Substituto declarado do Battlezone** nesta sequência:
não houve edição ZX81 do Battlezone — as fontes públicas
listam arcade (1980), Atari 2600, Apple II, VIC-20,
Commodore 64, ZX Spectrum (Quicksilva, 1984), IBM PC,
Atari 8-bit e Atari ST, nenhum ZX81. No lugar dele entrou
o **Galaxy Jailbreak**, clássico ZX81 confirmado
(Romik Software, 1983, ZX81 16K, em catálogo público e
resenhas da época), ainda não convertido nas sequências
01–24.

Conversão homebrew em implementação original a partir das
descrições públicas do jogo: você comanda uma **base de
mísseis** embaixo da tela, que move para a esquerda e
para a direita e atira **até cinco mísseis por vez**.
No alto, os **generais alienígenas** capturados estão
presos numa área murada (a "cadeia"); **soldados**
alienígenas surgem por hiperespaco e voam até a parede,
**removendo tijolos** ao bater nela. Se um general
escapa, ele passa a voar sobre o campo **soltando bombas**
na base. **Soldado vale 20 pontos; general vale 50** e,
ao ser atingido, **vira soldados** (até cinco). Nenhuma
ROM foi baixada e nenhum código, desenho ou som do
original foi copiado; desenhos e sons foram criados para
o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 25 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A prisão é uma parede de 26 tijolos com **4 generais**
andando lá dentro. Soldados surgem nas laterais por
hiperespaco, miram um tijolo do muro e, ao alcançá-lo,
removem o tijolo e somem. Com um tijolo faltando, um
general escapa pela brecha, voa pelo campo e bombardeia
a base. Os tijolos também **bloqueiam os seus mísseis**
(sem quebrar): para acertar um general preso, é preciso
atirar por uma brecha — ou esperar ele sair. Bomba na
base custa uma das **3 vidas** (a onda continua como
está, com uma trégua breve); vida extra a cada 5.000
pontos. **Limpar a onda** — nenhum general e nenhum
soldado vivos — rende bônus de 100 × nível e reconstrói
a prisão no nível seguinte, com soldados mais frequentes,
generais mais rápidos e bombas mais seguidas.

Acrescentados e declarados (adaptações desta conversão):
o número de generais (4) e o formato da prisão, a fuga
de um general por brecha aberta, o bônus de onda, a
trégua após perder vida, pausa, suporte a joystick e os
valores exatos de velocidade e cadência por nível.
Adaptação de cor: a paleta CSS=0 do MC6847 não tem preto,
então a versão colorida usa **fundo azul, muro e soldados
amarelos, generais vermelhos e base verde**; na SG6 o
fundo é preto, como no clássico.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `galaxy-jailbreak.wav/.cas`, `galaxy-jailbreak-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `galaxy-jailbreak-mono.wav/.cas`, `galaxy-jailbreak-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `galaxy-jailbreak-sg6.wav/.cas`, `galaxy-jailbreak-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, muro amarelo, generais vermelhos de coroa,
soldados amarelos e base verde. A **monocromática RG6**
é a fiel ao ZX81, preto sobre branco. A **SG6** é a
prisão em blocos sobre fundo preto (muro azul, generais
vermelhos, soldados amarelos, base verde), com HUD em
fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py galaxy-jailbreak-sg6`) e ainda não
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

No título: **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita; no joystick, esquerda/direita).
- **M** ou **espaço** atira (teclado); **fogo** atira
  (joystick). Segurar o fogo dispara em rajada, até cinco
  mísseis voando ao mesmo tempo.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/galaxy-jailbreak.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental da base, generais, soldados, mísseis,
bombas, tijolos e HUD). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma
de comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13510 bytes / `$35C6`, CG6 BASIC
13263 / `$37A4`; mono gaming 13542 / `$35E6`, mono BASIC
13295 / `$37C4`; SG6 gaming 13858 / `$3722`, SG6 BASIC
13611 / `$3900`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com 4 generais presos e muro inteiro (26
tijolos), base com O/P/5/8, míssil que mata soldado por
20, rajada com fogo segurado, tijolo que bloqueia o
míssil sem quebrar, soldado que remove tijolo e general
que escapa pela brecha, bomba do general solto que mata
a base, general morto por 50 virando soldados, onda
limpa avançando de nível com a prisão reconstruída,
pausa e retomada com ENTER, fim de jogo ao perder a
última vida com recorde, abandono com T e, em máquina
fresca, joystick (fogo começa, esquerda, direita e
tiro). **30/30 verificações em cada versão** (CG6, mono
RG6 e SG6). As prévias saem do framebuffer desse teste e
foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/galaxy-jailbreak.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `galaxy-jailbreak.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$35C6`).
- `galaxy-jailbreak-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$37A4`).
- `galaxy-jailbreak-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$35E6`).
- `galaxy-jailbreak-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$37C4`).
- `galaxy-jailbreak-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$3722`).
- `galaxy-jailbreak-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$3900`).
- `galaxy-jailbreak*.map` — símbolos dos builds (o smoke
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
