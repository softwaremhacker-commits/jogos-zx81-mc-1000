# BAT CAGE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 29 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Transylvanian Tower não é ZX81

O título pedido para esta vaga era *Transylvanian Tower*
(Richard Shepherd Software, 1982). A confirmação em descrições
públicas mostrou que ele **não teve edição ZX81**: o catálogo
Spectrum Computing registra o jogo para **ZX Spectrum 48K**,
com outras plataformas Commodore 64 e Dragon 32, e o anúncio
da época dizia "for the 48K Spectrum only". É o labirinto 3D
dos cinco andares do castelo do Conde Kreepie, com 500 salas,
morcegos, objetos e a pistola de 10 tiros — jogo de Spectrum,
não de ZX81.

Substituto, ainda não convertido no conjunto e com edição
ZX81 confirmada: **Bat Cage** (Timex Computer Corporation,
1982, para ZX81/TS1000). As descrições públicas registram a
gaiola embaixo, um morcego voando em cima, oito ovos de
morcego quicando, a barra de movimento livre que captura os
ovos e os leva à gaiola, o morcego que mergulha para resgatar
o ovo durante a eclosão e é rebatido pela barra como no
Breakout, pontos enquanto o ovo eclode, níveis bônus, mais
morcegos atacantes com o progresso e níveis de habilidade
1–36 que mudam a velocidade.

## O jogo

Na caverna, **oito ovos** quicam sem parar e um morcego voa
no topo. Você move a **barra livremente** pela tela, captura
um ovo encostando nela e o leva até a **gaiola** no chão.
Começada a eclosão (barra de progresso sobre a gaiola), o
morcego mergulha para resgatar o ovo: **rebata-o com a
barra** — ele volta para cima, como a bola do Breakout — e
você pontua enquanto o ovo eclode, até o atacante desistir e
recuar. Se ele alcançar a gaiola, resgata o ovo e você perde
uma das **três barras**.

Ovo eclodido vale 100 pontos e o filhote fica na gaiola;
rebatida vale 25; a eclosão pontua o tempo todo. Resolvidos
os oito ovos do nível, bônus de 250 + 50 por filhote e nível
seguinte, com **mais atacantes** (1, depois 2, depois 3). A
cada três níveis, um **nível bônus**: eclosão vale o dobro e
só um morcego ataca. A **habilidade 1–36** (título, `O`/`P`)
regula a velocidade dos ovos e do mergulho. O fogo solta o
ovo carregado, se quiser trocar de ovo.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida:

- **Teclado** (começa com `M` ou `ESPAÇO`): `O`/`P`/`I`/`Q` ou
  `5`/`8`/`7`/`6` movem a barra; `M`/`ESPAÇO` solta o ovo;
  `ENTER` pausa, `T` abandona para o título, `H` no título
  abre a ajuda, `O`/`P` no título ajustam a habilidade.
- **Joystick 1** (começa com o **fogo**; `Q` é o baixo do
  joystick 1 na matriz): direções movem a barra, fogo solta o
  ovo.

A entrada é lida direto da matriz do teclado pelo AY-3-8910,
com o registrador 7 reescrito a cada varredura. No MAME, o
joystick só entra na matriz com a opção de mapeamento
JOYSTICK A ligada nas configurações da máquina.

## Versões e fitas

Três versões do mesmo fonte (`src/bat-cage.c`), cada uma em
modo de jogo (principal, `TLOAD`) e BASIC (alternativa,
`LOAD` + `RUN`), com fitas WAV e CAS geradas com `-Cz--fast`:

| Versão | Modo de vídeo | Gaming (TLOAD) | BASIC (LOAD+RUN) |
| --- | --- | --- | --- |
| Colorida | CG6 128×192, 4 cores, porta `$80=$98` | `bat-cage.wav/.cas` | `bat-cage-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática, `$80=$9E` | `bat-cage-mono.wav/.cas` | `bat-cage-mono-basic.wav/.cas` |
| Blocos | SG6 64×48, `$80=$60` | `bat-cage-sg6.wav/.cas` | `bat-cage-sg6-basic.wav/.cas` |

Tamanhos dos binários e fim do BSS (limite duro de 16 KB,
BSS abaixo de `$4000` conferido no `build.sh`):

| Binário | Bytes | BSS_END |
| --- | ---: | --- |
| `bat-cage.bin` | 12079 | `$302F` |
| `bat-cage-basic.bin` | 11832 | `$320D` |
| `bat-cage-mono.bin` | 12112 | `$3050` |
| `bat-cage-mono-basic.bin` | 11865 | `$322E` |
| `bat-cage-sg6.bin` | 11932 | `$2F9C` |
| `bat-cage-sg6-basic.bin` | 11685 | `$317A` |

Na versão SG6 o A/S do MC6847 é global no MC-1000 de fábrica:
não há mistura de texto com blocos célula a célula, então o
placar SG6 usa letras de bloco 3×3 e as telas de texto são
condensadas em 8 linhas de bloco. O EMU1000 não renderiza
SG6; a versão de blocos foi conferida pelo datasheet do
MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassete), digite
`TLOAD`, aperte Play no Controle da Fita e espere (a tela fica
parada enquanto a máquina escuta). Alternativa BASIC: monte o
WAV `-basic`, digite `LOAD`, Play, depois `RUN`; rebobine
antes de repetir. As fitas usam `-Cz--fast`, pensado para
emulador; para hardware real, recompilar sem esse parâmetro.

## Adaptações e limites

- A descrição pública do fim de jogo original ("os morcegos
  ficam no topo e não atacam mais") não é reproduzível como
  regra clara; aqui, cada resgate custa uma barra e três
  resgates encerram a partida, e um nível sem nenhum filhote
  também encerra.
- Pontuação, tempos de eclosão, bônus de nível e a cadência
  dos atacantes são valores próprios desta conversão, a
  partir das regras descritas; o nível bônus a cada três
  níveis concretiza os "níveis bônus" das descrições.
- Soltar o ovo com o fogo é acréscimo desta conversão (a
  barra original só capturava e defendia).
- Desenhos, sons e textos são próprios; a caverna com
  estalactites é cenário desta versão.
- Modo de jogo do MC-1000: página de variáveis reinicializada,
  placar espelhado nas variáveis do modo, IRQ da ROM não
  encadeada, tick próprio de 368 Hz, desenho incremental.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico,
simulando AY-3-8910 (com a direção do registrador 7 errada de
propósito) e a porta `$80`, digitando de verdade na matriz
simulada, com o mesmo roteiro nas três versões: título,
habilidade 1–36 com giro nos dois sentidos, ajuda, início
pelo teclado, ovos quicando, barra nos quatro rumos e no
limite, captura, soltar e recapturar o ovo, entrega na
gaiola, pontos durante a eclosão, rebatida no morcego,
eclosão completa, resgate com perda de barra, nível seguinte
com dois atacantes, nível bônus, pausa, fim de jogo,
abandono e, em máquina fresca, início, movimento, captura,
soltar e defesa pelo joystick.

Resultado: **47/47 verificações nas três versões** (CG6, RG6 e
SG6). Os previews `preview.png`, `preview-title.png`,
`preview-mono.png`, `preview-title-mono.png`, `preview-sg6.png`
e `preview-title-sg6.png` foram gerados do framebuffer pelo
próprio smoke test e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a renderização
SG6 no MAME (o EMU1000 não renderiza SG6). Se algo parecer
errado na tela, uma foto ajuda a diagnosticar.
