# Kamikaze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 101 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Marathon (2026)**, o shooter de
extração PvPvE da Bungie lançado em 2026 para PC,
PlayStation 5 e Xbox Series X/S — não há edição ZX81
dele. O substituto é **Kamikaze**, clássico com edição
ZX81: a listagem publicada na *Computer & Video Games*
de outubro de 1982, descrita na revista como aliens
kamikaze caindo do céu "como granizo", com um único
objetivo, a destruição. Slug `kamikaze` e título
"Kamikaze" ausentes dos 398 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug)
e reservado nesta sequência, sem colisão com os demais
títulos dela. Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.

## O jogo

A **nave-mãe** cruza o topo soltando a **cota da onda**
de aliens que **caem em 7 colunas** (alguns com deriva
lateral). Você comanda o **canhão** no chão: atirar no
alien em queda vale **20 pontos**, no topo de uma pilha
vale **10**. Quem pousa **empilha no chão** (até 4 por
coluna) e a **explosão do pouso** perto do canhão custa
uma das **3 vidas** (vida extra aos 1500 pontos);
**pilha cheia explode** e custa uma vida. De vez em
quando um **disco** desce devagar valendo de 100 a 250
— se ele pousar, perde uma vida. Esgotar a cota com o
céu vazio limpa a onda com bônus de 100 mais 10 por
alien empilhado; as ondas seguintes têm cota maior,
quedas mais rápidas e soltas mais seguidas. No título,
**A** gira a **habilidade de 0 a 6** e **2** alterna o
tiro **simples** (um tiro por vez, um toque por tiro) e
o **rápido** (segurar e varrer).

Adaptações declaradas: as 7 colunas, as pilhas no chão,
o disco, **abaixar o canhão** com **Z** no teclado ou
**baixo** no joystick (carga limitada que recarrega
devagar; abaixado ele não anda nem atira, mas a
explosão do pouso passa), bônus de onda, recorde e
valores do disco.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  movem o canhão, **M** atira e **Z** abaixa.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem o canhão e **baixo** (o **Q**
  da matriz) abaixa.
- No título, **H** mostra a ajuda, **A** gira a habilidade
  0–6 e **2** alterna tiro simples/rápido. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `kamikaze.wav/.cas` | `kamikaze-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `kamikaze-mono.wav/.cas` | `kamikaze-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `kamikaze-sg6.wav/.cas` | `kamikaze-sg6-basic.wav/.cas` |

Na colorida, céu azul, nave-mãe e disco vermelhos,
aliens vermelhos e amarelos, pilhas e canhão verdes e
tiros amarelos; na fiel mono, entidades pretas sobre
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
`$3AB9`/`$3C97`, RG6 `$3AEA`/`$3CC8`, SG6
`$3BE6`/`$3DC4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(habilidade 0–6 e tiro simples/rápido no título, ajuda,
canhão O/P pelo teclado, abaixar com Z drenando a carga,
primeiro pouso abaixado exercitando pilha e explosão
protegida, bot abatendo aliens em queda, pilhas e disco
até limpar a onda 1, fim de jogo parado, e o mesmo pelo
joystick, com Q=baixo abaixando) e gera os previews PNG:
**22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
