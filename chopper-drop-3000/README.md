# Chopper Drop 3000 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 109 do conjunto **ZX 81 - MC 1000**.
Pasta reservada `chopper-squad` (ver a troca
declarada abaixo); os arquivos levam o slug
`chopper-drop-3000`.

## Troca declarada

O título pedido pelo usuário era **Tomb Raider:
Catalyst**, sem edição ZX81. O substituto
indicado para esta pasta era **Chopper Squad**
(Interface Publications, 1983), mas a conferência
em descrições públicas **não confirmou edição
ZX81 dele**: o Chopper Squad confirmado é o jogo
de resgate de soldados no deserto, de Malcolm
Young, do livro *49 Explosive Games for the ZX
Spectrum* (Interface Publications, primeira
impressão em novembro de 1983) — ou seja, ZX
Spectrum, não ZX81. Por isso o substituto final,
temático e com edição ZX81 confirmada em
descrições públicas, é **Chopper Drop 3000**:
Nama (Philip Lord), 2009, ZX81 16K, remake do
type-in *Chopper Drop* escrito em 1983 e
publicado na revista neozelandesa *Bits & Bytes*
em 1984. Título e slug `chopper-drop-3000`
conferidos com `grep -i` contra as pastas do
repositório (431 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (nenhum
`chopper*` convertido). Recriação original a
partir da descrição pública da mecânica, sem
ROM, código ou arte copiados; valores, ondas e
ritmo são adaptação declarada.

## O jogo

Tela única: você pilota o **helicóptero com
inércia** sobre o campo e **solta bombas nos
tanques** no chão, antes que eles o derrubem. A
bomba **herda a velocidade horizontal** do
helicóptero (pairar dá mira precisa; voando, ela
segue a trajetória), como no original. Os
tanques se movem pelo chão e **atiram para cima**
quando você passa por perto; de tempos em tempos
um **OVNI cruza o céu soltando bombas** na sua
cabeça. Tanque destruído vale 100 pontos;
destruir todos limpa a onda (bônus de 200 mais
50 por vida) e a seguinte traz mais tanques, mais
rápidos, tiros mais frequentes e OVNI mais
presente. Tiro, bomba do OVNI, colisão com o
OVNI, com um tanque ou com o chão custam uma das
**3 vidas**. No título escolhem-se as opções:
**A** dificuldade **FACIL/NORMAL/DIFICIL** (número
e ritmo dos tanques, tiros e OVNI), **Z** bomba
simples ou **dupla** e **2** velocidade de **1 a
4** (velocidade máxima do helicóptero).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **I/Q/O/P** voam (aceleram com
  inércia; soltar deixa o atrito frear), **M**
  solta a bomba. Começa com **M**, espaço ou
  ENTER.
- **Joystick 1**: direções voam (o **Q** da
  matriz é o baixo do joystick 1) e o **fogo**
  solta a bomba. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `chopper-drop-3000.wav/.cas` | `chopper-drop-3000-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `chopper-drop-3000-mono.wav/.cas` | `chopper-drop-3000-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `chopper-drop-3000-sg6.wav/.cas` | `chopper-drop-3000-sg6-basic.wav/.cas` |

Na colorida, céu azul, helicóptero amarelo,
tanques e OVNI vermelhos e chão verde; na fiel
mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na
SG6 o fundo é preto e a cena vai em blocos
coloridos, com o placar em letras de bloco. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos) e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$39CE`/`$3BAC`, RG6
`$39F9`/`$3BD7`, SG6 `$3B55`/`$3D33` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
I/Q/O/P voando com inércia, bot que se posiciona
sobre o tanque, freia e bombardeia, OVNI cruzando
e soltando bomba, pausa, onda limpa no fácil com
bomba dupla subindo de nível, três quedas até o
fim do jogo e o mesmo pelo joystick 1, com
Q=baixo e fogo soltando bomba) e gera os previews
PNG: **32/32 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos Python
`z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real
(a SG6, em especial, não tem teste em hardware).
Também não foram conferidos os detalhes finos do
original além da descrição pública (número de
ondas, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
