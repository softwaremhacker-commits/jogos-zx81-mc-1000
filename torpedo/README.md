# Torpedo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 101 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Subnautica 2** — aventura
submarina de sobrevivência da Unknown Worlds
Entertainment, em acesso antecipado desde 14 de maio
de 2026 para PC e Xbox Series X/S, sem edição ZX81
nas descrições públicas. O substituto, no tema
submarino, é **Torpedo**, jogo de tiro de torpedos
com edição ZX81 confirmada nas descrições públicas
(listagem de abril de 1983): um submarino cruza a
tela e o jogador dispara torpedos em ângulos pelas
teclas 1–5, com 20 eventos por rodada e placar em
porcentagem. Título e slug `torpedo` conferidos com
`grep -i` contra as 398 pastas do repositório e
contra o catálogo: ausentes. Pasta reservada nesta
sequência, sem colisão com as demais pastas da
sequência 101. Recriação original, sem ROM, código,
arte ou texto copiados.

## O jogo

Caça aos submarinos. Eles avançam da direita (algas)
para o **porto** (linha da esquerda), em cinco
fileiras. Mova o barco torpedeiro e ajuste o
**ângulo 1–5** (equivalente às teclas 1–5 do
original): os pontos vermelhos mostram a fileira do
torpedo e o disparo afunda o submarino mais próximo
nela, por **100 pontos**. Afunde **8 submarinos**
com no máximo **20 torpedos** para vencer a caça
(bônus de 300; 1.100 por caça perfeita de 9 tiros ou
menos, com recorde acumulado). Submarino que alcança
o porto custa 1 de **3 vidas**; acabar os torpedos
sem os 8 afundamentos perde a caça. A moldura marca
o submarino mais próximo do porto. Três níveis de
habilidade (tecla **A** no título gira 1–3; nível
maior, submarinos mais rápidos, e mais rápidos ainda
nas caças seguintes) e tecla **2** no título alterna
**2 ou 3 submarinos** simultâneos.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  **dispara**; **A/Z** sobem/descem o barco e **O/P**
  diminuem/aumentam o ângulo 1–5 (segurar repete).
- **Joystick 1**: o **fogo** começa e dispara;
  **esquerda/direita** ajustam o ângulo e
  **cima/baixo** movem o barco (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 2/3 submarinos. **T** volta ao
  título; no fim da caça, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `torpedo.wav/.cas` | `torpedo-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `torpedo-mono.wav/.cas` | `torpedo-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `torpedo-sg6.wav/.cas` | `torpedo-sg6-basic.wav/.cas` |

Na colorida, mar azul, areia amarela, barco vermelho
e submarinos amarelos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$323E`/`$341C`, RG6
`$325E`/`$343C`, SG6 `$336E`/`$354C` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (nível e
submarinos no título, ajuda, ângulo e movimento pelo
teclado, torpedo sem alvo, caça completa alinhando
ângulo e fileira com o submarino mais próximo lido da
memória e disparando — 8 submarinos, 1.100 pontos,
sem pokes —, próxima caça completa, e o mesmo pelo
joystick, com Q=baixo descendo o barco) e gera os
previews PNG: **22/22 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
