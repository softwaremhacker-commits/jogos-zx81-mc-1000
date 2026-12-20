# Monkey Kong — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 103 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Threads of Time** — JRPG moderno
da Riyo Games anunciado para PC, Xbox Series X/S e
Nintendo Switch, sem edição ZX81 nas descrições
públicas. O substituto é **Monkey Kong**, com edição
confirmada nas descrições públicas (listagem de jogos
ZX81, Scan Bit Software, Dinamarca; também catalogado
para Lambda 8300, clone do ZX81): plataforma de vigas
e escadas com barris rolando e resgate no topo.
Título e slug `monkey-kong` conferidos com `grep -i`
contra as 406 pastas do repositório e contra o
catálogo: ausentes. Pasta reservada nesta sequência,
sem colisão com as demais pastas da sequência 103.
Recriação original, sem ROM, código, arte ou texto
copiados.

## O jogo

O macaco guarda o topo da obra e solta **barris** que
rolam pelas vigas, caem no fim de cada andar e
invertem o sentido. Suba os cinco andares pelas
**escadas das pontas**, **pule os barris** (100
pontos), pegue os três **rebites** (100 cada) e faça
o **resgate** no topo (500). Barril que acerta custa
1 de **3 vidas** e o herói recomeça no térreo, com os
barris limpos. Três níveis de habilidade (tecla **A**
no título gira 1–3; nível maior, barris mais rápidos
e frequentes, e mais rápidos ainda nas vigas
seguintes) e tecla **2** no título alterna **2 ou 3
barris** simultâneos.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  **pula**; **O/P** andam na viga e **A/Z** sobem e
  descem nas escadas (segurar repete).
- **Joystick 1**: o **fogo** começa e pula;
  **esquerda/direita** andam e **cima/baixo** sobem e
  descem nas escadas (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 2/3 barris. **T** volta ao título;
  no fim da viga, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `monkey-kong.wav/.cas` | `monkey-kong-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `monkey-kong-mono.wav/.cas` | `monkey-kong-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `monkey-kong-sg6.wav/.cas` | `monkey-kong-sg6-basic.wav/.cas` |

Na colorida, obra azul, vigas vermelhas e escadas
amarelas; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto com a cena em blocos coloridos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$3500`/`$36DE`, RG6
`$3522`/`$3700`, SG6 `$362B`/`$3809` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (nível e
barris no título, ajuda, movimento e escada pelo
teclado subindo e descendo, pulo sem barril, subida
completa pelas vigas pulando barris lidos da memória
até o resgate — sem pokes —, próxima viga completa,
e o mesmo pelo joystick, com Q=baixo descendo a
escada) e gera os previews PNG: **24/24 verificações
nas três versões**. Precisa dos módulos Python `z80`
e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
