# Panique — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 109 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `digger-dan/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `panique`.

## Troca declarada

O título pedido era **The Elder Scrolls VI**,
sem edição ZX81. O substituto sugerido,
**Digger Dan** (Ocean, 1983), também não tem
edição ZX81 confirmada nas descrições públicas:
é jogo do **ZX Spectrum 16K** (Ocean Software,
da Oxygen Software), do gênero Panic. O
substituto final é **Panique**, com edição ZX81
confirmada em descrições públicas: **ERE
Informatique, 1983, ZX81 16K** (também houve
versão ZX Spectrum, um pouco diferente da do
ZX81), do mesmo gênero Panic de plataformas,
escadas e buracos cavados com a pá. Título e
slug `panique` conferidos com `grep -i` contra
as pastas do repositório (430 títulos) e contra
o `CATALOGO-ZX81.md`: ausentes dos dois.
Recriação original a partir da descrição pública
do gênero, sem ROM, código ou arte copiados;
detalhes de fases, valores e ritmo são adaptação
declarada.

## O jogo

Cinco andares de plataformas ligados por
escadas. Você só tem uma pá: **cave buracos**
nos andares (o de baixo é firme), atraia os
monstros para caírem neles e **acerte o preso
com a pá** para derrubá-lo pelo buraco, que se
fecha na queda. Monstro mais forte precisa cair
**mais andares de uma vez** — alinhe buracos em
andares seguidos; se ele escapar do buraco ou
sobreviver à queda, fica mais forte. Você também
cai pelos próprios buracos, o que serve de fuga.
O **oxigênio cai** com o tempo; garrafas surgem
num andar e recarregam (+40). Tocar num monstro
solto ou ficar sem oxigênio custa uma das
**3 vidas**. Derrubar um monstro vale 100 vezes
a força dele; limpar a fase vale 100 mais o
oxigênio restante e abre a seguinte, com mais
monstros, alguns mais fortes e outro desenho de
escadas (4 desenhos em rodízio). No título
escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (ritmo dos monstros e
tempo preso no buraco), **Z** oxigênio normal ou
**extra** (+60) e **2** velocidade de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** andam, **I/Q** sobem e
  descem escadas, **M** cava na frente, tapa o
  buraco perto ou acerta o monstro preso perto.
  Começa com **M**, espaço ou ENTER.
- **Joystick 1**: direções andam e sobem/descem
  escadas (o **Q** da matriz é o baixo do
  joystick 1) e o **fogo** cava/tapa/acerta.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `panique.wav/.cas` | `panique-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `panique-mono.wav/.cas` | `panique-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `panique-sg6.wav/.cas` | `panique-sg6-basic.wav/.cas` |

Na colorida, fundo azul, plataformas verdes,
escadas e jogador amarelos e monstros vermelhos;
na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3C2B`/`$3E09`, RG6
`$3C4E`/`$3E2C`, SG6 `$3DA8`/`$3F86` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P andando e I/Q subindo e descendo escada, M
cavando, monstro caindo e ficando preso, pá
derrubando o preso e pontuando, garrafa de
oxigênio surgindo e sendo pegada, pausa, fase
limpa no fácil com oxigênio extra subindo de
nível, bot que encosta nos monstros e perde as
3 vidas até o fim do jogo e o mesmo pelo
joystick 1, com Q=baixo descendo escada e fogo
cavando, prendendo e derrubando) e gera os
previews PNG: **34/34 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública do gênero (número de
fases, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.
