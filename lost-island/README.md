# Lost Island — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 80 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Enshrouded**, mas não há edição
ZX81 dele: é o jogo de sobrevivência e RPG de ação da
Keen Games, lançado em acesso antecipado no PC em
janeiro de 2024, com versões para PC, PlayStation 5 e
Xbox Series X/S. O substituto é **Lost Island**, da
JRS Software (1982), confirmado para o **ZX81** e ainda
não convertido neste conjunto (slug `lost-island`
ausente dos 316 títulos do repositório e das demais
pastas da sequência 80 — Cyborg Wars, Frogs e Treasure
Island). Na descrição pública, o náufrago deve escapar
da ilha e o objetivo principal é acender uma fogueira
de sinal e esperar o navio; na sequência entram a
espada para cortar as urtigas, a cobra que só morre
com a espada, o ídolo, o telescópio para procurar o
mar, o coco e a pólvora como item útil, sem tesouro
necessário. Recriação original dessas regras públicas,
sem ROM, código ou arte copiados.

## O jogo

Vista de cima da ilha: pegue a **espada** na praia,
**corte as urtigas** que fecham a selva, **mate a
cobra**, pegue o **telescópio** junto ao ídolo, junte
**três lenhas** e a **pólvora**, **acenda o sinal** no
morro e fuja de **barco** quando o navio aparecer.
Adaptações declaradas: saúde que cai com a fome e com
mordidas da cobra e do caranguejo da praia, cocos que
restauram a saúde, ilhas seguintes mais rápidas, 3
vidas por jogador, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título
alterna 1/2 jogadores). A mensagem no rodapé diz o
próximo objetivo.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe, **Z** desce e
  **M** é a ação (cortar, golpear, acender).
- **Joystick 1**: o **fogo** começa e é a ação;
  **esquerda/direita/sobe/desce** movem o náufrago
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `lost-island.wav/.cas` | `lost-island-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `lost-island-mono.wav/.cas` | `lost-island-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `lost-island-sg6.wav/.cas` | `lost-island-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores no
título, ajuda, cadeia espada → urtigas → cobra → telescópio
→ lenha/pólvora → sinal → barco com direção fechada pelo
teclado, fim das 3 vidas sem pokes, e espada, movimento e
corte pelo joystick, com Q=baixo) e gera os previews PNG.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
