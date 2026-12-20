# Impact! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 108 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Resonance: A Plague Tale Legacy** —
jogo moderno da Asobo Studio/Focus Entertainment para
PlayStation 5, Xbox Series X/S e PC (2026), sem edição
ZX81 nas descrições públicas. O substituto é **Impact!**,
edição ZX81 16K da Bob's Stuff (2012) confirmada em
descrição pública: interpretação de Asteroids com
movimento suave, inércia do jogador, girar/propelir/atirar
ao mesmo tempo e sem os discos voadores do arcade.
Título e slug `impact` foram conferidos com `grep -i`
contra todas as pastas do repositório do conjunto
(426 títulos) e contra o `CATALOGO-ZX81.md`: ausentes
dos dois. A pasta foi reservada com `mkdir` na sequência
108, sem colidir com as outras pastas da sequência
(`virus`, de agente paralelo). Recriação original —
desenho e código próprios, sem ROM, código ou arte
copiados.

## O jogo

Nave com **inércia** num campo de asteroides que deriva e
dá a volta nas bordas da tela. Asteroide **grande parte
em 2 médios** e médio em **2 pequenos** (20/50/100
pontos); limpar a onda chama a próxima, com mais
asteroides e bônus de onda limpa. Bater custa uma vida e
a nave renasce no centro, invulnerável por um tempo.
Vida extra a cada 2500 pontos e recorde guardado na
sessão. Sem discos voadores, como na edição ZX81.
No título, **A** gira a dificuldade (1–3, com 2/3/4
asteroides grandes na onda 1 e deriva mais rápida) e
**2** gira as vidas (3 ou 5). Adaptações declaradas:
contagem de asteroides por dificuldade, hiperespaço
seguro com invulnerabilidade breve e recarga, bônus de
onda limpa e vida extra a cada 2500.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **O/P** giram a nave; **A** propele;
  **M** (ou espaço/ENTER) começa e atira; **Z** é o
  hiperespaço; **0** volta ao título.
- **Joystick 1**: **esquerda/direita** giram, **cima**
  propele e **baixo** é o hiperespaço (baixo é o **Q**
  da matriz); o **fogo** começa e atira.
- No título, **H** mostra a ajuda, **A** gira a
  dificuldade e **2** gira as vidas.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `impact.wav/.cas` | `impact-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `impact-mono.wav/.cas` | `impact-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `impact-sg6.wav/.cas` | `impact-sg6-basic.wav/.cas` |

Na colorida, espaço azul, nave e tiros vermelhos,
asteroides e estrelas amarelos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido
visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 o fundo é preto e tudo
vai em blocos. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras de
bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3A4D`/`$3C2B`, RG6 `$3A7C`/`$3C5A`, SG6 `$3BA6`/`$3D84`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o
mesmo roteiro, sem pokes, em emulador Z80 genérico nas
três versões (dificuldade e vidas no título, ajuda,
teclado O/P gira, A propele, Z hiperespaço, M atira com
mira guiada só por entradas até limpar a onda 1 com os
14 acertos das partições, onda 2, 0 de volta, bater até
o fim do jogo e M ao título; o mesmo pelo joystick, com
Y/1 girando, I propelindo, Q=baixo no hiperespaço e fogo
atirando e acertando) e gera os previews PNG:
**30/30 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
