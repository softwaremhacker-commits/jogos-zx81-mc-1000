# Noughts and Crosses — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 96 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Unbeatable** — não há edição ZX81
confirmada dele: o registro no arquivo Sinclair
(zx-spectrum-archive.uk) o liga ao CSSCGC 2011 (concurso
de jogos do Spectrum), creditado a Laszlo Simon, sem
máquina ZX81 registrada. O substituto, no tema do
adversário invencível, é **Noughts and Crosses** (jogo da
velha), clássico com edição ZX81 confirmada na
**Cassette 50** (Cascade, 1983, edição ZX81) e em versões
de revista da era — a Sinclair User de maio de 1982
descrevia justamente o ZX81 que aprende noughts and
crosses até ficar invencível. Slug `noughts-and-crosses`
ausente dos 380 títulos do repositório e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Tabuleiro **3×3** com cursor: você é o **X**, o
computador é o **O**, e três em linha vence. O placar de
**vitórias do X, vitórias do O e empates** acumula entre
rodadas, com recorde, e **quem começa alterna** a cada
rodada. Três níveis de habilidade (tecla **A** no título
gira 1–3): **1 fácil** (joga ao acaso), **2 médio**
(vence quando pode e bloqueia a sua ameaça) e **3
invencível** — estratégia perfeita por regras (vencer,
bloquear, criar garfo, bloquear garfo, centro, canto
oposto, canto, lado), verificada exaustivamente contra
todas as linhas possíveis do X, começando o X ou o O:
**nunca perde**, no espírito do título pedido. Tecla
**2** no título alterna **dois jogadores** no mesmo
teclado/joystick.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e marca a
  casa; **A/Z** sobem/descem o cursor e **O/P** movem
  para esquerda/direita.
- **Joystick 1**: o **fogo** começa e marca;
  **esquerda/direita** e **cima/baixo** movem o cursor
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título;
  no fim da rodada, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `noughts-and-crosses.wav/.cas` | `noughts-and-crosses-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `noughts-and-crosses-mono.wav/.cas` | `noughts-and-crosses-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `noughts-and-crosses-sg6.wav/.cas` | `noughts-and-crosses-sg6-basic.wav/.cas` |

Na colorida, fundo azul, grade e texto amarelos, X
vermelho e O verde; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2DA2`/`$2F80`, RG6 `$2DC2`/`$2FA0`, SG6
`$2ECD`/`$30AB` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, cursor pelo teclado, rodada completa no
nível 3 invencível sem pokes — o computador não perde —,
próxima rodada com o computador começando, e o mesmo pelo
joystick, com Q=baixo descendo o cursor) e gera os
previews PNG: **22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
