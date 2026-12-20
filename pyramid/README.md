# Pyramid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 86 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The First Berserker: Khazan**
(Nexon/Neople, 2025, PS5/Xbox Series/Windows) — não há
edição ZX81 dele. O substituto é **Pyramid** (J.K. Greye
Software, 1981), confirmado para o **ZX81 16K** no
*Gamestape 2*, junto de Starfighter e Artist, e ainda não
convertido neste conjunto (slug `pyramid` ausente dos 340
títulos do repositório e reservado nesta sequência).
Recriação original do quebra-cabeça clássico de domínio
público, sem ROM, código ou arte copiados.

## O jogo

Mova a **pirâmide** do pino **A** para o **B** usando o
**C**, uma peça por vez, nunca colocando peça maior sobre
menor. No original são **nove camadas**, com mínimo de
**511 movimentos**. Adaptações declaradas: peças de **3 a
9** (padrão 9, tecla **A** no título gira), cursor,
**desfazer** o último movimento, **reiniciar**,
cronômetro, pontos pelo mínimo e pelo tempo, recorde,
**dois jogadores** alternando a cada pirâmide concluída
(tecla **2** no título) e uma peça a mais ao continuar
(**M** na tela de vitória). Completar no pino C também
conclui a rodada.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**/**P**
  movem o cursor, **M** pega e solta a peça, **A**/**B**/**C**
  escolhem o pino direto, **U** desfaz e **R** reinicia.
- **Joystick 1**: o **fogo** começa, pega e solta;
  **esquerda/direita** movem o cursor, **sobe** desfaz e
  **desce** reinicia (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira as peças e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `pyramid.wav/.cas` | `pyramid-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `pyramid-mono.wav/.cas` | `pyramid-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `pyramid-sg6.wav/.cas` | `pyramid-sg6-basic.wav/.cas` |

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
teclado via AY com reg7 reescrito a cada varredura e
desenho incremental) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2749`/`$2927`, RG6 `$2772`/`$2950`,
SG6 `$281F`/`$29FD` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (peças e jogadores
no título, ajuda, pino vazio e maior-sobre-menor recusados,
desfazer, reiniciar, cursor, solução de 3 peças em 7
movimentos pelo teclado, continua com 4 peças e solução
pelo joystick, com Q=baixo) e gera os previews PNG:
**28/28 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
