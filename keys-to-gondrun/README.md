# Keys to Gondrun — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 77 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Baldur's Gate 3**, mas as descrições
públicas **não confirmam edição ZX81**: é um RPG de 2023 da
Larian Studios para Windows, PlayStation 5, macOS, Xbox
Series X/S e Linux. O substituto é **Keys to Gondrun**
(1982, International Publishing & Software), confirmado
para o **ZX81 16K** e ainda não convertido neste conjunto:
aventura em túneis e cavernas para recuperar as chaves de
Gondrun, com inventário de até 6 itens, força sorteada com
3 dados de 6, nível de habilidade 1–6 e combate
cronometrado em duas fases (ataque **H/S/K/B**, defesa
**D/P/C/B**). Recriação original a partir dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Explore as cavernas em grade, pegue as **4 chaves** e saia
pela porta (trancada até ter todas). Itens ocupam o
inventário (máximo **6**): espada (dano +2), escudo (dano
recebido −1), lanterna e gema (+50 cada); a poção cura
+6 ao pegar e não ocupa inventário. A **força** é sorteada
com 3 dados de 6 no início e é a sua vida. Esbarrar num
monstro abre o **combate cronometrado**: primeiro ataque
(**H** golpe, **S** estocada, **K** chute, **B** pancada;
acerto em 3–6 no dado), depois defenda do golpe anunciado
(**D** contra golpe, **P** contra estocada, **C** contra
chute, **B** contra pancada) antes de a barra acabar. A
**habilidade** (tecla **A** no título, 1–6) encurta a
janela de reação. Chave vale 100, monstro 150, item 50 e
escapar rende bônus de vida × 10.

Adaptações declaradas: o original é aventura de texto; aqui
a exploração é gráfica em grade, com mapa, 4 chaves, itens,
valores de dano/vida e monstros guardiões próprios desta
recriação. As regras mantidas são as públicas: recuperar
as chaves nas cavernas, inventário de 6, força 3d6,
habilidade 1–6 e o combate ataque/defesa cronometrado com
as teclas originais.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **WASD** ou
  **O/P** movem; no combate, **H/S/K/B** atacam e
  **D/P/C/B** defendem.
- **Joystick 1**: o **fogo** começa; as **direções** movem
  e, no combate, escolhem ataque/defesa (cima, direita,
  baixo, esquerda, na ordem das teclas). Baixo é o **Q**
  da matriz.
- No título, **A** gira a habilidade (1–6) e **H** mostra
  a ajuda. **T** volta ao título durante a exploração.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `keys-to-gondrun.wav/.cas` | `keys-to-gondrun-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `keys-to-gondrun-mono.wav/.cas` | `keys-to-gondrun-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `keys-to-gondrun-sg6.wav/.cas` | `keys-to-gondrun-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (teclado explora,
luta, pega as 4 chaves e sai pela porta; joystick luta e
pega uma chave, sem pokes) e gera os previews PNG. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
