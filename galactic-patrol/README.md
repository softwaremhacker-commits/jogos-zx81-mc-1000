# GALACTIC PATROL — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 36 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Star Trek da Romik não se confirmou no ZX81

O título pedido para esta vaga, *Star Trek* da **Romik**, **não
teve edição ZX81 distinta confirmada** nas descrições públicas:
os quatro títulos ZX81 da Romik que aparecem nas resenhas e
catálogos da época são *Galaxy Jailbreak*, *Galactic Trooper*,
*Bubble Bugs* e *Bank Robber* — todos já convertidos neste
conjunto. *Star Trek* no ZX81 é de outras editoras (Bug-Byte e
Silversoft já em dezembro de 1981, além de Artic, PSS e
Macronics), e uma edição já foi convertida na sequência 10.
Por isso foi substituído, conforme a regra do conjunto, por
outro clássico ZX81 confirmado e ainda não convertido, do
mesmo tema: **Galactic Patrol**.

## Edição ZX81 confirmada

*Galactic Patrol* teve edição ZX81 confirmada em descrições
públicas: **CRL Group PLC, 1983, ZX81 16K** (lista de jogos
ZX81 e catálogo Sinclair Library; a publicidade da época
anuncia a fita com as versões para Spectrum e ZX81 16K).
Regras das descrições públicas: programa em código de máquina
**estilo Star Trek**, com **phasers e torpedos limitados**,
**bases estelares**, **escudos**, **4 tipos de alienígenas**,
**meteoros**, **controle de danos e reparo** e **voo
vetorial**; os alienígenas avançam pelas bases e é preciso
destruí-los com o armamento limitado.

## O jogo

Você patrulha um setor de 16×12 células com a **base estelar**
no canto inferior esquerdo e **meteoros** bloqueando o voo.
Os alienígenas dos **4 tipos** (batedor, cruzador, destruidor
e nave-mãe, de 1 a 5 pontos de casco) avançam sobre você;
destruidores e a nave-mãe atiram de longe. O **phaser** atinge
o alienígena mais próximo ao alcance e gasta energia; o
**torpedo** voa reto no rumo do voo (a última direção),
destrói até meteoro, mas o estoque é limitado. O **escudo**,
ligável, absorve tiros consumindo a própria carga, que
recarrega desligado. Sem escudo, o tiro fere o **casco** e
danifica um dos **4 sistemas** (phaser, torpedo, motor e
escudo — dano máximo tira o sistema de uso); o **controle de
danos** repara um ponto de cada vez, devagar. **Encostar na
base atraca**: energia cheia, torpedos repostos, escudo
recarregado, casco remendado e sistemas reparados. Limpar o
setor sobe o **nível** (bônus de 200 e onda maior, até 8
alienígenas). Nível de dificuldade **1 a 3** no título. Casco
zerado é fim de jogo, com patente de **CADETE** a
**ALMIRANTE** conforme os abates. O recorde guarda a melhor
pontuação da sessão.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`/`2`/`3` escolhem o **nível**; `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick; `H` ajuda.
- **Teclado:** `O`/`P` voa para esquerda/direita, `I`/`A` para
  cima/baixo (também `5`/`8`/`7`/`6`); `M` **phaser**,
  **espaço** torpedo, `B` liga/desliga o **escudo**.
- **Joystick 1:** direções voam do mesmo jeito; **fogo** é
  phaser, **baixo+fogo** é torpedo, **cima+fogo** alterna o
  escudo.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `galactic-patrol.wav/.cas`, `galactic-patrol-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `galactic-patrol-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `galactic-patrol-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o placar é desenhado
em letras de bloco. **O EMU1000 não renderiza SG6**; essa
versão foi conferida no harness próprio do smoke test, pelo
datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `galactic-patrol.bin` | 13083 | $341B |
| `galactic-patrol-basic.bin` | 12836 | $35F9 |
| `galactic-patrol-mono.bin` | 13118 | $343E |
| `galactic-patrol-mono-basic.bin` | 12871 | $361C |
| `galactic-patrol-sg6.bin` | 12971 | $33AB |
| `galactic-patrol-sg6-basic.bin` | 12724 | $3589 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas são curtas (anúncio e resenhas), então
  os valores e ritmos são a interpretação desta conversão:
  setor de 16×12, phaser no mais próximo ao alcance de 5
  células custando 5 de energia, torpedo reto no rumo, escudo
  de 50 pontos, casco de 100, 4 sistemas com 3 pontos de dano
  e reparo automático lento, atracagem por encostar na base,
  pontos por tipo (50/100/150/250), bônus de setor e nomes das
  patentes. O que as descrições afirmam — phasers e torpedos
  limitados, bases estelares, escudos, 4 tipos de alienígenas,
  meteoros, controle de danos e reparo e voo vetorial — foi
  seguido.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só células que mudam são redesenhadas).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
voando e atirando de verdade: título, nível 1–3, ajuda, início
pelo teclado, voo nos quatro sentidos, pausa, phaser abatendo
e gastando energia, torpedo abatendo e consumindo o estoque,
escudo ligando e absorvendo tiro sem dano ao casco, tiro sem
escudo ferindo casco e sistema, reparo automático, atracagem
na base reparando/recarregando/rearmando, limpeza do setor
com subida de nível, fim de jogo, nova partida e, em máquina
fresca, início, direções, phaser e torpedo pelo joystick —
**34/34 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Alienígenas são forçados por poke
apenas para encurtar a aproximação; o combate é jogado na
matriz simulada.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
