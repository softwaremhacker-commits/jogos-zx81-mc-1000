# Alien Rain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 108 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Terminator: Survivors**:
jogo de sobrevivência da Nacon anunciado em 2022
para PC e consoles modernos, sem edição ZX81 nas
descrições públicas. O substituto é **Alien Rain**,
com edição ZX81 confirmada nas descrições públicas
(CRL, 1983, ZX81 16K, fita "Alien Rain & Outrider";
catálogo Sinclair): chuva de aliens sobre a base.
Título e slug `alien-rain` conferidos com `grep -i`
contra as pastas do repositório (426 títulos) e
contra o catálogo: ausentes. Pasta reservada nesta
sequência, sem colisão com as demais pastas da
sequência 108. Recriação original, sem ROM, código,
arte ou texto copiados; ondas de 12 aliens, bombas,
3 vidas, níveis e habilidade 1–10 são adaptações
desta versão.

## O jogo

Doze **aliens** descem balançando em chuva sobre a
base e soltam **bombas**. Abata a onda inteira para
subir de **nível** (bônus de 100 pontos; limpar o
nível 5 salva a base). Alien que **pousa**, bomba
que acerta ou colisão custa **1 vida** — são **3
vidas**. Cada abate vale **10 + 2 × habilidade**
pontos. Dez **níveis de habilidade** (tecla **A**
sobe e **2** desce no título): habilidade maior,
chuva mais rápida.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O/P** move a nave, **A/Z** sobe/desce e **M**
  atira.
- **Joystick 1**: o **fogo** começa e atira;
  esquerda/direita move, **I/Q** sobe/desce (baixo
  é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A**/**2**
  ajustam a habilidade 1–10. **T** volta ao título;
  no fim, **M**/fogo abre uma rodada nova.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `alien-rain.wav/.cas` | `alien-rain-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `alien-rain-mono.wav/.cas` | `alien-rain-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `alien-rain-sg6.wav/.cas` | `alien-rain-sg6-basic.wav/.cas` |

Na colorida, aliens verdes e nave amarela sobre
fundo azul; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto, com
aliens verdes, nave amarela e placar em letras de
bloco. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6**
— use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear
a da ROM e matriz de teclado via AY com reg7
reescrito a cada varredura) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6
`$23DD`/`$25BB`, RG6 `$23F5`/`$25D3`, SG6
`$2479`/`$2657` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões
(habilidade A/2, ajuda, início pelo teclado,
movimento O/P/A/Z, atirar e abater mirando pela
memória — sem pokes —, voltar ao título e o mesmo
pelo joystick, com Q=baixo e fogo atirando, e fim
de jogo deixando os aliens pousarem até perder as
3 vidas) e gera os previews PNG: **27/27
verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
