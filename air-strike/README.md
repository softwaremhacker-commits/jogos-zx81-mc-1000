# Air Strike — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 100 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Ace Combat 8: Wings of Theve** —
jogo para PlayStation 5, Xbox Series X/S e Windows,
sem edição ZX81 nas descrições públicas. O substituto
é **Air Strike**, jogo ZX81 confirmado (Barry Curtis,
listagem publicada na revista ZX Computing de
abril/maio de 1984 para o ZX81). Título e slug
`air-strike` foram conferidos com `grep -i` contra
todas as pastas do repositório do conjunto (394
títulos) e contra o `CATALOGO-ZX81.md`: ausentes dos
dois. A pasta foi reservada com `mkdir` na sequência
100, sem colidir com as outras pastas da sequência.
Recriação original — cenário, desenho e código
próprios, sem ROM, código ou arte copiados; as regras
abaixo são a adaptação declarada desta conversão.

## O jogo

Caça em **vista lateral**: voe pelo céu, derrube
**8 caças inimigos** por fase com o canhão (100
pontos cada) e bombardeie os **tanques** que rolam
pelo solo (150 pontos), desviando dos tiros inimigos
e das colisões. São **3 vidas** e um relógio por fase;
completar a fase vale 500 mais bônus de tempo, e a
fase seguinte traz inimigos mais rápidos e menos
tempo. Adaptações declaradas: recorde, três níveis de
habilidade (tecla **A** no título gira 1–3; muda a
velocidade e a cadência dos inimigos e o tempo) e
**dois jogadores** alternando a partida inteira
(tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e atira;
  **O/P** voa para esquerda/direita, **A** sobe, **Z**
  desce e **Z+M** solta a bomba.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** voam, **cima** sobe, **baixo**
  desce (baixo é o **Q** da matriz) e **baixo+fogo**
  solta a bomba.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `air-strike.wav/.cas` | `air-strike-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `air-strike-mono.wav/.cas` | `air-strike-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `air-strike-sg6.wav/.cas` | `air-strike-sg6-basic.wav/.cas` |

Na colorida, céu azul, solo verde, caça amarelo e
inimigos/tanques vermelhos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido
visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 o combate vai em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$33BA`/`$3598`, RG6
`$341A`/`$35F8`, SG6 `$34E7`/`$36C5` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro,
sem pokes, em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, voar nas quatro
direções e bombardear um tanque pelo teclado, piloto
mirando e derrubando os 8 caças até completar a fase,
fim de jogo por colisão; o mesmo pelo joystick, com
Q=desce) e gera os previews PNG: **20/20 verificações
nas três versões**. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
