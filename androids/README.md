# Androids — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Androids** para Sinclair ZX81 16K
(Computer Rentals Ltd, 1982; a edição Timex, modelo
06-4001, é descrita publicamente com as regras): labirinto
/ shoot'em up para um jogador — atravessar o labirinto até
achar a saída, evitando os androides que tentam matar o
jogador; o **laser guarda sete tiros** e o **escudo
aguenta cinco impactos**; ambos recarregam ao passar sobre
quadrados especiais (**azuis recarregam o laser, vermelhos
o escudo**); há **portas** (quadrados ciano) pelas quais o
jogador passa, mas os androides não. Nenhuma ROM foi
baixada e nenhum código, desenho, labirinto ou som do
original foi copiado; labirintos, desenhos e sons foram
criados para o hardware do MC-1000.

**Preparado por Marcelo Coelho Silva.**

Sequência 18 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O jogador parte de um canto do labirinto (16×15 células) e
precisa achar a **saída X** piscante. Os androides
perseguem o jogador pelo labirinto e atiram quando têm
linha de tiro livre; contato ou tiro de androide tira 1 do
escudo (com breve invulnerabilidade piscante). O tiro do
jogador sai na direção para onde ele está virado e abate
um androide por **100 pontos**. Quadrado **L** (azul)
recarrega o laser até 7 e quadrado **E** (vermelho)
recarrega o escudo até 5 — só são consumidos se houver o
que recarregar, e valem 10 pontos. As **portas** deixam o
jogador (e o tiro dele) passar, mas barram os androides e
os tiros deles: são o refúgio tático do labirinto. Achar a
saída vale **250 + 50 por nível** e avança de nível, com
laser e escudo cheios. Escudo zerado custa uma das **3
vidas** e relança o nível; sem vidas, fim de jogo com
recorde da sessão.

Dois labirintos originais se alternam, espelhados nos
níveis pares. Androides ativos: 3 no nível 1, +1 por nível
até 6; do nível 3 andam mais rápido, do nível 6 mais
ainda, e atiram com intervalos menores nos níveis altos.

Acrescentados e declarados (não constam da descrição
pública do original): as 3 vidas, os valores de pontos, a
perseguição e o tiro dos androides nos moldes acima, a
invulnerabilidade breve após impacto, pausa e suporte a
joystick. Adaptação de cor: a paleta CSS=0 do MC6847 não
tem ciano, então as portas são **amarelas na CG6** e
**verdes na SG6** (na monocromática, moldura preta com
miolo branco); os quadrados de recarga mantêm azul (L) e
vermelho (E) nas versões coloridas.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `androids.wav/.cas`, `androids-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `androids-mono.wav/.cas`, `androids-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `androids-sg6.wav/.cas`, `androids-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — chão
verde, paredes azuis, jogador amarelo, androides
vermelhos, portas amarelas, saída piscante, recargas azul
(L) e vermelha (E). A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco. A **SG6** é o labirinto em
blocos sobre fundo preto (paredes azuis, portas verdes),
com HUD em fonte mini 3×3; cada célula do labirinto é 4×3
elementos, alinhada à célula de caractere, sem herança de
cor entre fileiras.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py androids-sg6`) e ainda não foi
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

No labirinto:

- **Q** cima, **A** baixo, **O** esquerda, **P** direita
  (também **5** esquerda, **6** baixo, **7** cima, **8**
  direita). A última direção vira a mira do laser.
- **M** ou **espaço** atira (teclado); **fogo** atira
  (joystick).
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/androids.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do
jogador, dos androides, dos tiros e do HUD). `./build.sh`
recompila as três versões nas duas fitas e confere BSS <
`$4000`. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15080 bytes / `$3BE8`, CG6 BASIC
14833 / `$3DC6`; mono gaming 15122 / `$3C12`, mono BASIC
14875 / `$3DF0`; SG6 gaming 14362 / `$391A`, SG6 BASIC
14115 / `$3AF8`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com laser 7 e escudo 5 e 3 androides ativos,
movimentos Q/A/O/P, tiro que abate androide e gasta
munição, porta que o jogador atravessa e o androide não,
recargas L e E, contato tirando 1 do escudo, escudo
zerado matando e relançando com laser/escudo cheios,
saída avançando para o nível 2 espelhado (4 androides),
pausa e retomada com ENTER, fim de jogo ao perder a
última vida com recorde, abandono com T e, em máquina
fresca, joystick (fogo começa, quatro direções e tiro).
**32/32 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente. Os dois labirintos (e seus
espelhos) foram conferidos por busca em largura: saída,
recargas, portas e largadas de androide alcançáveis da
largada do jogador.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/androids.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `androids.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3BE8`).
- `androids-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3DC6`).
- `androids-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3C12`).
- `androids-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3DF0`).
- `androids-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$391A`).
- `androids-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3AF8`).
- `androids*.map` — símbolos dos builds (o smoke lê as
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
