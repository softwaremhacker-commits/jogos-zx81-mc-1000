# Avalanche — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 97 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Witcher 4**, RPG futuro da
CD Projekt Red para PC, PlayStation 5 e Xbox Series X|S
(janela de 2028 nas descrições públicas) — não há edição
ZX81 dele. O substituto é **Avalanche**, da Revival
Studios, lançado também para o ZX81 (versões VIC-20, PET
e ZX81; a do ZX81 com instruções na tela e suporte a
joystick): cinco gemas com símbolos descem em colunas
rumo ao campo de energia, e só atirar com o símbolo igual
joga a gema de volta ao topo. Slug `avalanche-zx81`
ausente dos 384 títulos do repositório e reservado nesta
sequência, sem colisão com as pastas já presentes.
Recriação original a partir de descrições públicas, sem
ROM, código ou arte copiados.

## O jogo

Cinco **gemas** com símbolos diferentes descem em
colunas, em tempo real, rumo ao **campo de energia** no
rodapé. Sua nave fica sob uma coluna e o **canhão**
mostra um símbolo: atire com o símbolo **igual** ao da
gema da coluna para jogá-la de volta ao topo; símbolo
**errado** faz a gema descer uma linha a mais. A
velocidade da queda **sobe sem parar** com o tempo, e a
única forma de frear é o **combo**: quatro acertos do
mesmo símbolo em seguida dão bônus e reduzem o ritmo.
Se qualquer gema tocar o campo de energia, acaba a
partida. Pontos maiores para gemas mais profundas (mais
perto do campo). Adaptações declaradas: cada coluna
mantém seu símbolo durante a partida (a sequência para
memorizar, embaralhada a cada partida), pontos pela
profundidade, três níveis de habilidade (tecla **A** no
título; mudam o ritmo inicial e a altura de partida das
gemas) e **dois jogadores** alternando a partida inteira
(tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  movem a nave entre as colunas, **A/Z** trocam o símbolo
  do canhão e **M** atira.
- **Joystick 1**: o **fogo** começa e atira; esquerda/
  direita movem a nave, cima/baixo trocam o símbolo
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `avalanche.wav/.cas` | `avalanche-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `avalanche-mono.wav/.cas` | `avalanche-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `avalanche-sg6.wav/.cas` | `avalanche-sg6-basic.wav/.cas` |

Na colorida, pistas verdes e gemas coloridas sobre azul,
nave amarela e campo vermelho; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com pistas
azuis e a cena em blocos coloridos. Na SG6 o A/S é global
na porta `$80` (sem mistura de texto com blocos), o
painel vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$29B1`/`$2B8F`, RG6 `$29D6`/`$2BB4`, SG6
`$2ADC`/`$2CBA` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, movimento e troca de símbolo, tiro
errado descendo a gema, combo de 4 iguais freando a
queda, bot sem pokes acertando as gemas mais baixas e
fim de jogo no campo de energia — pelo teclado e pelo
joystick, com Q=baixo) e gera os previews PNG:
**23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
