# House of Gnomes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 81 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Final Fantasy VII Rebirth**, jogo de
2024 para PlayStation 5, PC e plataformas modernas — não há
edição ZX81 dele. O substituto é **House of Gnomes**
(Bug-Byte, 1982), anunciado na Sinclair User 1 e 2 como
"another fantastic adventure game for the 16K ZX81",
confirmado para o **ZX81 com 16K** e ainda não convertido
neste conjunto (slug `house-of-gnomes` ausente dos 320
títulos do repositório e das demais pastas da sequência 81).
Candidatos descartados na conferência: Adventure C, por ser
o mesmo Ship of Doom já convertido, e Spectral Invaders,
por ser só de ZX Spectrum. A descrição pública do original
é só aquela frase; todo o resto abaixo é adaptação
declarada. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Explore a **casa dos gnomos** em grade 16×10, recolha as
**6 gemas** (100 pontos cada) para abrir a **porta de
saída** e fuja antes que o tempo acabe — os **gnomos**
perseguem você pelos corredores e encostar num deles custa
uma vida. **Cogumelo** de bônus vale +50; a **poção**,
usada com **M**/fogo, congela todos os gnomos por alguns
segundos. São 3 vidas, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3, com mais gnomos e mais
rápidos) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título), cada um com pontos, vidas
e nível próprios. Fugir rende 200 mais o tempo restante e
sobe o nível, com mapas de paredes girando em três
desenhos e gnomos cada vez mais rápidos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e usa a
  poção; **O** esquerda, **P** direita, **A** sobe e
  **Z** desce.
- **Joystick 1**: o **fogo** começa e usa a poção;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `house-of-gnomes.wav/.cas` | `house-of-gnomes-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `house-of-gnomes-mono.wav/.cas` | `house-of-gnomes-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `house-of-gnomes-sg6.wav/.cas` | `house-of-gnomes-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental célula a célula) e confere **BSS < $4000**
(limite de 16 KB) nos seis: CG6 `$30A4`/`$3282`, RG6
`$30C7`/`$32A5`, SG6 `$3158`/`$3336` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, move nos dois eixos pelo teclado, navega
pela casa até recolher uma gema, fim das 3 vidas sem
pokes, e recolhe gema pelo joystick, com Q=baixo) —
**21/21 verificações nas três versões** — e gera os
previews PNG. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
