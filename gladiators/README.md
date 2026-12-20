# Gladiators — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 61 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **Half-Life**. Não se confirmou edição
ZX81: Half-Life (Valve, 1998) é jogo de PC, sem ZX81 nas
descrições públicas consultadas. O substituto é
**Gladiators**, listagem para ZX81 da revista *Computer &
Video Games*: a descrição pública do sumário diz que duas
figuras armadas entram na luz do sol, a multidão ruge e
começa a batalha — ação sangrenta para o ZX81. Conferido
sem duplicata nos 240 slugs já convertidos e nas pastas da
sequência 61 ao reservar esta.

Implementação original em C (z88dk, `+mc1000`) a partir
dessa descrição pública: nenhuma ROM baixada, nenhum
código, desenho ou texto do original copiado — desenhos,
textos e sons são próprios.

## O jogo

Duelo de arena contra o computador, diante da
arquibancada. No título, **Z/X** escolhe a arma: espada
(equilibrada), tridente (alcance longo) ou machado (dano
alto, gasta mais fôlego). Cada round traz um adversário
mais forte e com outra arma; vencer soma 500 mais bônus
do vigor restante.

- **Golpes**: fogo golpeia; com cima segurado, golpe
  alto; com baixo segurado, golpe baixo; neutro, golpe
  médio. Cada golpe gasta fôlego, que se recupera com o
  tempo — sem fôlego, o golpe sai vazio.
- **Defesa**: agachar evita o golpe alto, pular evita o
  baixo e recuar (segurar para longe do adversário)
  bloqueia, reduzindo o dano a 1. O adversário também
  agacha, pula, recua e bloqueia com o escudo.
- **Round**: 99 segundos; o cronômetro decide pelo vigor
  restante. Cair encerra a partida, com rounds vencidos,
  golpes e recorde na tela final.

Adaptações: duelo contra o computador com escolha de
arma, três alturas de golpe, bloqueio recuando, fôlego,
cronômetro e adversários progressivos — a descrição
pública do original só confirma o duelo armado na arena.

## Controles

Quem começa escolhe o controle; não misture os dois no
meio.

- **M**, espaço ou ENTER no título: teclado. **O/P**
  avança/recua, **I** pula, **A** agacha, **M**/espaço
  golpeia (I+M alto, A+M baixo).
- **Fogo do joystick 1** no título: joystick — direções
  movem (Q é o baixo do joystick 1 na matriz, agacha),
  cima pula, fogo golpeia.
- **H**: ajuda. **T** durante a luta: volta ao título.

O HUD mostra round, pontos, tempo, barras de vigor dos
dois lutadores e a barra de fôlego (na SG6, forma curta
em letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS
(`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gladiators.wav/.cas` | `gladiators-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `gladiators-mono.wav/.cas` | `gladiators-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gladiators-sg6.wav/.cas` | `gladiators-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem
mistura texto+blocos): placar e mensagens em letras de bloco
3×3 e a arena em blocos 64×48. **O EMU1000 não renderiza
SG6** — essa versão é para hardware/emulador com suporte ao
modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê
Play; na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores
com o z88dk local e confere o limite duro de 16 KB (BSS
abaixo de `$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| gladiators.bin | 11326 | $2D3E |
| gladiators-basic.bin | 11079 | $2F1C |
| gladiators-mono.bin | 11351 | $2D57 |
| gladiators-mono-basic.bin | 11104 | $2F35 |
| gladiators-sg6.bin | 12229 | $30C5 |
| gladiators-sg6-basic.bin | 11982 | $32A3 |

Modo de jogo com página reinicializada e placar espelhado,
IRQ própria sem encadear a da ROM (tick 368 Hz), desenho
incremental (só a faixa dos lutadores é refeita, e só
quando a pose muda; HUD e mensagem só quando mudam),
matriz de teclado direta via AY com o registrador 7
reescrito a cada varredura. Sem soma de comparações
booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
num emulador Z80 genérico (requer `z80` e Pillow):
título, ajuda, escolha de arma Z/X, início pelo teclado,
andar O/P, pular e pousar, golpe no ar sem acerto, golpe
de perto acertando e gastando fôlego, golpes baixo e
alto, vitória do round, round 2 mais forte, derrota pelo
tempo forçado e, em máquina fresca, início pelo fogo do
joystick com Y/1 andando, Q (baixo) agachando, I pulando
e fogo golpeando. Resultado: **31/31 nas três versões**
(CG6, RG6 e SG6), previews `preview*.png` conferidos
visualmente. O smoke não prova carga por fita, cores
exatas nem ritmo no hardware — isso fica para o teste no
MAME4droid/hardware.
