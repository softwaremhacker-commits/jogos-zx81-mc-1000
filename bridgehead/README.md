# Bridgehead — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 100 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Crimson Desert** — ação/aventura
de mundo aberto da Pearl Abyss, lançada em 19 de março
de 2026 para PS5, Xbox Series X/S e PC, sem edição ZX81
nas descrições públicas. O substituto, no tema do
combate em terreno árido, é **Bridgehead** (Gavin
Barker, 1984), jogo de arcade com edição ZX81 16K
confirmada nas listas públicas de jogos do ZX81. As
regras detalhadas do original não constam das
descrições públicas, por isso o núcleo abaixo é
recriação declarada. Título e slug `bridgehead`
conferidos com `grep -i` contra as 394 pastas do
repositório e contra o catálogo: ausentes. Pasta
reservada nesta sequência, sem colisão com as demais
pastas da sequência 100. Recriação original, sem ROM,
código, arte ou texto copiados.

## O jogo

Defesa da cabeça de ponte no deserto. **Tanques**
avançam da margem do rio (direita) para a **base**
(coluna da esquerda), em cinco fileiras. Mova o
defensor e atire ao longo da fileira: o tiro destrói
o tanque mais próximo à frente, por **100 pontos**.
Destrua **8 tanques** para vencer a defesa (bônus de
300; 1.100 por defesa, com recorde acumulado). Tanque
que alcança a base custa 1 de **3 vidas**. A moldura
marca o tanque mais próximo da base. Três níveis de
habilidade (tecla **A** no título gira 1–3; nível
maior, tanques mais rápidos, e mais rápidos ainda nas
defesas seguintes) e tecla **2** no título alterna
**2 ou 3 tanques** simultâneos.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  **atira**; **A/Z** sobem/descem e **O/P** movem para
  esquerda/direita (segurar repete).
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** e **cima/baixo** movem o
  defensor (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 2/3 tanques. **T** volta ao título;
  no fim da defesa, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `bridgehead.wav/.cas` | `bridgehead-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `bridgehead-mono.wav/.cas` | `bridgehead-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `bridgehead-sg6.wav/.cas` | `bridgehead-sg6-basic.wav/.cas` |

Na colorida, areia amarela, rio azul, defensor verde e
tanques vermelhos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2F90`/`$316E`, RG6
`$2FB0`/`$318E`, SG6 `$30C0`/`$329E` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
tanques no título, ajuda, movimento pelo teclado, tiro
sem alvo, defesa completa alinhando com o tanque mais
próximo lido da memória e atirando — 8 tanques, 1.100
pontos, sem pokes —, próxima defesa completa, e o
mesmo pelo joystick, com Q=baixo descendo o defensor)
e gera os previews PNG: **22/22 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.
Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
