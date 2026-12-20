# Deflexx II — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 105 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Turok: Origins**, shooter da
Saber Interactive anunciado para PlayStation 5, Xbox
Series X/S, Nintendo Switch 2 e PC (Steam/Epic), com
lançamento previsto para a primavera de 2027 nas
descrições públicas (guerreiros Turok contra
dinossauros e uma ameaça alienígena, com cooperativo)
— não há edição ZX81 dele. O substituto é
**Deflexx II**, clássico com edição ZX81 confirmada
em descrições públicas: consta da lista pública de
jogos do ZX81 (DK'Tronics, 1981, 16K, na fita
*Deflexx I & II*), da linha do Deflex de Jeff Minter
(Llamasoft), também lançado para PET/VIC-20/ZX
Spectrum. Título e slug `deflexx-ii` conferidos com
`grep -i` contra as pastas do repositório (414
títulos) e contra o `CATALOGO-ZX81.md`: ausentes dos
dois (só consta o Deflexx I, já convertido). Pasta
reservada com `mkdir` nesta sequência, sem colidir
com as demais. Recriação original a partir da
descrição pública da mecânica, sem ROM, código ou
arte copiados.

Adaptação declarada do II: as descrições públicas não
detalham a diferença para o I, então esta conversão
adota as variações descritas nas edições posteriores
do Deflex — **alvos múltiplos numerados tocados em
ordem e paredes pré-colocadas** — para se distinguir
do Deflexx I já convertido (um alvo, sem paredes).

## O jogo

A **bola** anda sozinha pelo campo de 16×16, só em
direções cardinais, rebatendo a 180 graus nas bordas
e nas paredes. Apertar o botão faz surgir um
**defletor** (`/` ou barra invertida) na célula atual
da bola, desviando-a de 90 graus na hora; o defletor
**fica na tela e inverte** toda vez que a bola bate
nele, inclusive na batida da colocação (o que você vê
já é o invertido). Guie a bola até os **alvos
numerados em ordem** (o atual destacado) antes do
tempo de cada alvo acabar: 100 pontos + 2 por segundo
restante. Fechados os alvos, bônus de 200 e nível
seguinte com outro layout, bola mais rápida e menos
tempo. Tempo esgotado custa uma vida (3 no início,
extra a cada 2.000 pontos); a bola volta ao início e
os defletores ficam. São 40 defletores por nível.
Habilidade 0–6 (tecla **A** no título) acelera a bola
e a tecla **2** alterna entre 3 e 4 alvos por nível.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **O** põe `/`, **P** põe barra
  invertida (ou espaço/ENTER/**M** para começar).
- **Joystick 1**: **esquerda/cima/fogo** põem `/`;
  **direita/baixo** (o **Q** da matriz) põem barra
  invertida.
- No título, **H** mostra a ajuda, **A** gira a
  habilidade e **2** alterna os alvos. **ENTER**
  pausa durante a partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `deflexx-ii.wav/.cas` | `deflexx-ii-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `deflexx-ii-mono.wav/.cas` | `deflexx-ii-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `deflexx-ii-sg6.wav/.cas` | `deflexx-ii-sg6-basic.wav/.cas` |

Na colorida, campo azul com paredes vermelhas, bola e
`/` amarelos, barra invertida vermelha, alvos verdes
e o atual amarelo; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a cena
vai em blocos coloridos (`/` e barra se distinguem
pela cor). Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2D6C`/`$2F4A`, RG6
`$2D8E`/`$2F6C`, SG6 `$2EEE`/`$30CC` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (habilidade e
alvos no título, ajuda, bola andando sozinha, **O**
pondo `/` e **P** pondo barra invertida com desvio de
90 graus, pausa, bot sem pokes planejando os desvios
por BFS e tocando os 4 alvos em ordem até fechar o
nível 1, e o mesmo pelo joystick com esquerda/cima/
fogo, direita e Q=baixo, mais fim de jogo parado nos
dois controles) e gera os previews PNG: **28/28
verificações na CG6 e na SG6 e 29/29 na RG6** (a extra
confere o preto sobre branco). Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
