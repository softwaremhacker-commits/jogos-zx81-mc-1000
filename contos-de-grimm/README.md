# Contos de Grimm — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 89 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **RuneScape: Dragonwilds** (Jagex, acesso
antecipado no PC em 2025 e lançamento para PC e consoles
modernos em 2026) — não há edição ZX81 dele. O substituto é
**Contos de Grimm** (TMX Portugal, 1983), edição portuguesa de
*Grimm's Fairy Trails* (Timex, 1982), confirmado para o
**ZX81 16K** na lista de jogos do ZX81. Slug `contos-de-grimm`
ausente dos 352 títulos do repositório e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

O **Príncipe Billy** percorre o **labirinto** coletando
**cristais B-ler** (10 pontos; 250 no original — aqui uma
**cota por trilha** abre o **portão do castelo**, e entrar
nele fecha a trilha: 200 pontos mais o tempo restante, com a
trilha seguinte em outro labirinto pedindo mais cristais),
perseguido por **Murph** e **Drago**, que pegam o príncipe se
encostarem nele. Adaptações declaradas: cota de cristais,
portão, **maçãs douradas** nos cantos (50 pontos) que
assustam os perseguidores por 8 segundos — tocar neles
assustados os bane para o centro (100 pontos) —, **varinha**
que atordoa o perseguidor na direção encarada (30 pontos),
**vento encantado** a cada cerca de 20 segundos empurrando o
príncipe uma célula se o caminho estiver livre, tempo por
vida, morto o príncipe os cristais já pegos permanecem, 3
vidas por jogador, recorde, **seis níveis de habilidade**
como no original (tecla **A** no título gira 1–6) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu nível e seus
cristais.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** usa a varinha.
- **Joystick 1**: o **fogo** começa e usa a varinha;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira a habilidade e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `contos-de-grimm.wav/.cas` | `contos-de-grimm-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `contos-de-grimm-mono.wav/.cas` | `contos-de-grimm-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `contos-de-grimm-sg6.wav/.cas` | `contos-de-grimm-sg6-basic.wav/.cas` |

Na colorida, a floresta é verde, as cercas vivas azuis, os
cristais amarelos, Murph amarelo e Drago vermelho; na fiel
mono, entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 a noite é preta, as
cercas verdes e os cristais amarelos. Na SG6 o A/S é global
na porta `$80` (sem mistura de texto com blocos), o placar
vai em letras de bloco numa linha só e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, perseguidores, vento e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3D02`/`$3EE0`, RG6 `$3D37`/`$3F15`, SG6 `$3D83`/`$3F61`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões
(habilidade 1–6 e jogadores no título, ajuda, anda nas
quatro direções e usa a varinha, coleta a cota de cristais e
entra no portão guiado por BFS — evitando cercas vivas e
perseguidores — até o nível 2 pelo teclado, vento encantado,
fim das 3 vidas sem pokes, e trilha completa pelo joystick,
com Q=baixo) e gera os previews PNG: **23/23 verificações
nas três versões**. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
