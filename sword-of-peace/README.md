# Sword of Peace — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 97 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Grand Theft Auto VI** (PlayStation 5
e Xbox Series X|S) — não há edição ZX81 dele. O substituto
é **Sword of Peace**, clássico com edição ZX81 da Artic
Computing (vendido na mesma fita do ZX-Galaxians; origem
em listagem publicada em 1979). Slug `sword-of-peace`
ausente dos 384 títulos do repositório e reservado nesta
sequência, sem colisão com os demais títulos dela.
Recriação original a partir de descrições públicas, sem
ROM, código ou arte copiados.

## O jogo

Você é o **príncipe de Oz** e precisa provar que merece o
trono achando os **4 objetos de estado** — **Anel**,
**Orbe**, **Vestes** e **Espada da Paz** —, um em cada andar de uma masmorra de **5 andares**,
cada um com **100×100** lajes. O objeto fica num **ponto
mágico** escondido; achá-lo transporta você ao andar
seguinte, e achar o ponto mágico do 5º andar vence o jogo.
Você começa com **500 de força**; se ela zerar, morre.
Bater na **parede** do andar custa **10% da força**.

No caminho aparecem **monstros bons, neutros e maus**
(dragão, bruxa, mago, vampiro, rocha, múmia, cavalo,
areia, gigante e verme). O **primeiro bom** dá o
**medidor de distância** até o ponto mágico, o **segundo
bom** dá a **bússola** (direção X/Y: -1, 0 ou 1), e os
seguintes **ensinam magias** novas ou **curam**. Contra
os maus (e neutros hostis) você luta com **magias**:
começa conhecendo as de número **1, 2 e 3** (deslizamento,
vento e bola de fogo) e pode aprender até a **10**
(trovão); cada espécie é **fraca contra uma magia** —
descubra qual por tentativa. A magia **0 foge** do
combate. Os objetos achados viram magias **11–14** de
**uso único**, mortais contra a espécie certa. Enquanto
você escolhe, o monstro **ataca e drena sua força**.

Adaptações declaradas: em vez de digitar coordenadas de
salto (até 20 lajes), você **anda segurando a direção**
numa janela do andar com o príncipe no centro, e os
encontros são periódicos; recorde, três níveis de
habilidade (tecla **A** no título; muda dano e ritmo dos
encontros) e **dois jogadores** alternando a partida
inteira (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  andam para os lados, **A/Z** sobem/descem; no combate,
  **O/P** escolhem a magia e **M** lança. Fora de combate,
  **M** mostra distância/bússola.
- **Joystick 1**: o **fogo** começa e lança magia;
  **esquerda/direita/cima/baixo** andam (baixo é o **Q**
  da matriz) e esquerda/direita escolhem a magia.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `sword-of-peace.wav/.cas` | `sword-of-peace-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `sword-of-peace-mono.wav/.cas` | `sword-of-peace-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `sword-of-peace-sg6.wav/.cas` | `sword-of-peace-sg6-basic.wav/.cas` |

Na colorida, chão xadrez verde/azul, príncipe e ponto
mágico amarelos, monstro mau vermelho e bom verde; na
fiel mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo
é preto com a cena em blocos coloridos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$32A0`/`$347E`, RG6 `$32ED`/`$34CB`, SG6
`$33CD`/`$35AB` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, príncipe pelo teclado, dragão morto com
a magia da fraqueza, medidor e bússola dos monstros bons,
bot andando até o ponto mágico e subindo ao andar 2 com o
Anel, fim de jogo parado, e o mesmo pelo joystick, com
Q=baixo descendo o príncipe) e gera os previews PNG:
**24/24 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
