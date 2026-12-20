# Mouse Trap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 127 do conjunto **ZX 81 - MC 1000**.

## Confirmação (com distinção declarada)

O cogitado era **Mouse Trap**, o jogo de tabuleiro da
armadilha. Esse — o tabuleiro da Ideal (1963) e o
arcade da Exidy (1981) — **não tem edição ZX81/TS 1000
confirmada**: nas buscas públicas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff), Mouse
Trap/Mousetrap só consta no ZX Spectrum e em outras
plataformas.

O título ZX81/TS 1000 confirmado com esse nome é
**Mousetrap**, de **M. Hampson**, programa type-in
publicado na revista SYNC v2 n6 (nov/dez 1982),
registrado no Timex/Sinclair Computers: você é o `$`,
o rato é o `O`, e o objetivo é cercar o rato
construindo paredes com as teclas de seta, diminuindo
o espaço dele até prendê-lo numa área pequena o
bastante; dá para sair pelas laterais, mas não por
cima nem por baixo; a pontuação fica no canto da tela
e vence a menor. É essa mecânica que esta conversão
recria, mantendo a pasta/slug reservados
(`mouse-trap`, livre no catálogo, no repo e nas pastas
da sequência 127). Código e arte novos, nada copiado
da listagem original.

## Como jogar

- No título: **A** velocidade do rato
  (lento/normal/rápido/veloz), **Z** área meta para
  vencer (36/24/14/8 casas), **2** limite de paredes
  (420/340/260/200), **H** ajuda.
- Comece com **M** (teclado) ou fogo do joystick —
  quem começa escolhe o controle; não misture teclado
  e joystick na mesma partida.
- Mova-se pela arena de 30×18: cada casa nova vira
  parede. O rato foge de você e não atravessa parede.
- Saia pelas laterais (volta pelo outro lado); por
  cima e por baixo não sai, como no original.
- Quando a área livre do rato cai até a meta, você
  pegou o rato. Se as paredes acabarem antes, ele
  escapou.
- Pontos = paredes + 1 a cada 4 passos do rato;
  **menor é melhor**, e o recorde da sessão fica na
  tela.
- **T** pausa (teclado), ENTER volta, **T** de novo
  volta ao título.

Controles: teclado **O/P/A/Z** move, **M** começa,
**T** pausa. Joystick 1: **Y/1/I/Q** move e fogo
começa (**Q** é só o baixo do joystick; no teclado o
Q é inerte).

## Adaptações declaradas

- Arena fixa de 30×18 com volta lateral; o rato tem
  fuga simples (prefere se afastar de você, com um
  pouco de acaso) e velocidade por opção.
- A área livre do rato é calculada por inundação a
  cada duas paredes novas e mostrada no placar com a
  meta; vencer é área até a meta (opção no título).
- Limite de paredes por opção fecha a partida com
  derrota; o original não declarava limite.
- Pontuação inclui o tempo do rato (1 a cada 4
  passos dele) além das paredes.
- Textos em pt-BR sem acentos (charset da máquina).

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(BSS_END conferido no `build.sh`):

| Versão | TLOAD | BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida | `mouse-trap.wav` | `mouse-trap-basic.wav` | $3144 / $3322 |
| RG6 monocromática fiel (preto sobre branco) | `mouse-trap-mono.wav` | `mouse-trap-mono-basic.wav` | $3164 / $3342 |
| SG6 em blocos | `mouse-trap-sg6.wav` | `mouse-trap-sg6-basic.wav` | $31D5 / $33B3 |

Carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt BASIC, monte e rebobine a fita no
gerenciador de arquivos, digite `TLOAD` e dê Play no
controle da fita. Reserva: monte o `-basic.wav`, digite
`LOAD`, Play, depois `RUN` (rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula a
célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis e do
mapa de paredes), mesmo roteiro nas 3 versões, com o
venv `~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **33/33 na CG6,
33/33 na RG6 e 33/33 na SG6**. O roteiro confere
título/opções/ajuda, início por teclado e joystick,
Q inerte no teclado e O inerte no joystick, parede ao
mover, rato se movendo, cerco dirigido só por teclas
até vencer (área final até a meta, recorde = pontos),
nova partida, pausa, Q descendo e Y à esquerda no
joystick e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco; SG6
sem rastro do rato).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid/hardware
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/mouse-trap.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `mouse-trap*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
