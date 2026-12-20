# Days Of Our Lives — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 114 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrição pública:
a lista NVG/World of Spectrum (oth-zx81)
registra **"Days Of Our Lives. Calculates
how many days you have lived. ZX81"**,
arquivo `dolives.p` — calcula quantos dias
você já viveu. Editora e ano não constam
dessa descrição. Título e slug
`days-of-our-lives` conferidos com `grep -i`
contra o `CATALOGO-ZX81.md` e contra o
`repo/` (450 títulos): ausentes dos dois.
Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Adaptação declarada: o cálculo de dias
vividos vira **jogo de datas/quiz** — dadas
a data de nascimento e a data de hoje,
escolher entre 4 opções o número exato de
dias (conta com anos bissextos). Valores,
vidas, timer, níveis, opções e ritmo são
desta conversão; as datas sorteadas usam
dia de 1 a 28, para nunca cair em data
inexistente.

## O jogo

Cada pergunta mostra **NASC** e **HOJE** e
pergunta quantos dias você já viveu, com
**4 opções** em grade 2×2. Acerto vale
**100 pontos + os segundos restantes**;
erro ou fim do tempo custa uma vida e a
mensagem mostra quantos dias eram.
**3 acertos** fecham o nível com bônus de
**100 + 20 por nível**, intervalo de anos
maior e menos tempo. No título escolhem-se
as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (intervalo de
anos, distância das opções erradas — de
±365 dias no fácil a ±1/±7 no difícil — e
tempo), **Z** vidas **3/5** e **2** tempo
rápido **SIM/NAO** (metade do tempo). A
ajuda (**H**) traz o exemplo da conta:
01/01/2000 a 01/01/2026 = **9497 dias**.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** esquerda/direita,
  **A/Z** sobe/desce o cursor entre as
  opções e **M** (ou espaço) confirma.
  Começa com **M**, espaço ou ENTER;
  **ENTER** pausa durante a partida (na
  pausa, ENTER volta e **T** sai para o
  título) e **M** segue para o próximo
  nível. O **Q** não é usado no teclado: é
  o baixo do joystick 1.
- **Joystick 1**: direções movem o cursor e
  o **fogo** confirma; fogo também segue
  para o próximo nível. Começa com fogo ou
  uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `days-of-our-lives.wav/.cas` | `days-of-our-lives-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `days-of-our-lives-mono.wav/.cas` | `days-of-our-lives-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `days-of-our-lives-sg6.wav/.cas` | `days-of-our-lives-sg6-basic.wav/.cas` |

Na colorida, fundo azul, texto amarelo,
destaques vermelhos e cursor verde; na fiel
mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto
e a cena vai em blocos coloridos, com o
placar em letras de bloco (dígitos 3×3
próprios, para as datas e opções ficarem
legíveis). Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou,
nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria
sem encadear a da ROM, matriz de teclado
via AY com reg7 reescrito a cada varredura
e desenho incremental — cursor e barra de
tempo redesenham só o que muda) e confere
**BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$2E51`/`$302F`, RG6 `$2E6E`/`$304C`,
SG6 `$2E35`/`$3013` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (opções A/Z/2 valendo no
jogo, ajuda, teclado O/P/A/Z movendo o
cursor, conta de dias conferida contra o
`datetime` do Python — resposta exata,
opção correta e opções distintas —, timer
andando, pausa, 3 acertos fechando o nível
com bônus, nível 2, erros até o fim do jogo
e o mesmo pelo joystick 1, com Q=baixo e
fogo confirmando) e gera os previews PNG:
**43/43 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa
dos módulos Python `z80` e `pillow` (venv
em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware
real, e a versão SG6 não teve teste em
hardware. Também não foram conferidos os
detalhes finos do original além da descrição
pública ("calculates how many days you have
lived"); o formato quiz, valores, vidas,
timer e ritmo aqui são adaptação declarada.
Na SG6 as letras de bloco são menos
legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
