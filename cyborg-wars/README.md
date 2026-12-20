# Cyborg Wars — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 80 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Helldivers 2**, mas não há edição ZX81
dele: é um jogo de 2024 para PlayStation 5 e Windows (depois
Xbox Series X/S). O substituto é **Cyborg Wars**, estratégia
de 16K da Stratagem Cybernetics confirmada para o **ZX81**
e ainda não convertido neste conjunto (slug `cyborg-wars`
ausente dos 316 títulos do repositório e das demais pastas
da sequência 80 conferidas ao reservar — Frogs e Treasure
Island). A resenha pública da época diz: jogo de estratégia
mais complexo, para até quatro jogadores, num conflito
galáctico imaginário entre quatro nações de androides, muito
apoiado no livreto de instruções. Recriação original dessas
regras públicas, sem ROM, código ou arte copiados.

## O jogo

Você comanda o **cyborg da sua nação** e defende a base
contra as outras três nações androides, que descem das bases
delas no topo da tela. Adaptações declaradas: a guerra vira
defesa em tempo real do setor; **drone** (10 pontos),
**andador** de 2 impactos (25, atira) e **titã** de 3
impactos (50, atira); **células de energia** que reparam a
base (+25 ao recolher); cada rival que alcança a base, tiro
inimigo ou contato derruba a integridade dela, e com a base
esgotada perde-se uma vida; setores com cota de baixas,
3 vidas por jogador, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título alterna
1/2 jogadores; as demais nações são do computador).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** sobe, **Z** desce e **M** atira.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita/sobe/desce** movem o comandante (baixo é
  o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `cyborg-wars.wav/.cas` | `cyborg-wars-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `cyborg-wars-mono.wav/.cas` | `cyborg-wars-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `cyborg-wars-sg6.wav/.cas` | `cyborg-wars-sg6-basic.wav/.cas` |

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
seis: CG6 `$3779`/`$3957`, RG6 `$37A2`/`$3980`, SG6
`$37F9`/`$39D7` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico nas
três versões — **21/21 verificações em cada uma** (nível e
jogadores no título, ajuda, tiro certeiro no primeiro drone
pelo teclado, movimento nos dois eixos, fim das 3 vidas sem
pokes, e tiro e movimento pelo joystick, com Q=baixo) — e
gera os previews PNG. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
