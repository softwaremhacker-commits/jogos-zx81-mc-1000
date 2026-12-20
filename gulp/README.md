# Gulp! — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 62 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **Quake**. Não se confirmou edição
ZX81: Quake (id Software, 1996) é FPS de PC e consoles,
sem ZX81 nas descrições públicas consultadas (só uma
demo homebrew posterior para ZX Spectrum). O substituto
é **Gulp!** (Campbell Systems, 1982, ZX81): a descrição
pública diz que é um labirinto visto de cima em que se
comem todos os pontos para limpar o labirinto, um ogro
persegue o jogador e o toque custa uma de cinco vidas,
com opções de labirinto (cinco), velocidade e grau
antes de jogar. Conferido sem duplicata nos 244 slugs
já convertidos e nas pastas da sequência 62 ao reservar
esta.

Implementação original em C (z88dk, `+mc1000`) a partir
dessa descrição pública: nenhuma ROM baixada, nenhum
código, desenho ou texto do original copiado — os cinco
labirintos, desenhos, textos e sons são próprios.

## O jogo

Labirinto 27×17 visto de cima. Coma todos os pontos
(10 pontos cada) para limpar o labirinto; o ogro
persegue pelo caminho mais curto e o toque custa uma
das cinco vidas. No título, **Z/X** escolhe um dos
cinco labirintos; limpar sobe o nível, avança o
labirinto e acelera o ogro (velocidade/grau).

- **Bônus nos cantos**: 100 pontos e +30 de energia
  (adaptação declarada).
- **Impulso**: fogo avança duas casas de uma vez,
  gastando 20 de energia; comer pontos recarrega
  (adaptação declarada — o original descrito não tem
  tiro).
- Limpar o labirinto soma 500 mais 50 por vida
  restante; sem vidas, tela final com nível, pontos
  comidos, placar e recorde.

## Controles

Quem começa escolhe o controle; não misture os dois no
meio.

- **M**, espaço ou ENTER no título: teclado. **O/P**
  esquerda/direita, **I** sobe, **A** desce, **M**/espaço
  impulso. O movimento é contínuo na direção escolhida,
  como nos clones de labirinto da época.
- **Fogo do joystick 1** no título: joystick — direções
  movem (Q é o baixo do joystick 1 na matriz), fogo dá
  o impulso.
- **H**: ajuda. **T** durante o jogo: volta ao título.

O HUD mostra nível, pontos, vidas, pontos restantes e
energia (na SG6, forma curta em letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS
(`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gulp.wav/.cas` | `gulp-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `gulp-mono.wav/.cas` | `gulp-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gulp-sg6.wav/.cas` | `gulp-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem
mistura texto+blocos): placar e mensagens em letras de bloco
3×3 e o labirinto em blocos 64×48. **O EMU1000 não renderiza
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
| gulp.bin | 11201 | $2CC1 |
| gulp-basic.bin | 10954 | $2E9F |
| gulp-mono.bin | 11227 | $2CDB |
| gulp-mono-basic.bin | 10980 | $2EB9 |
| gulp-sg6.bin | 12123 | $305B |
| gulp-sg6-basic.bin | 11876 | $3239 |

Modo de jogo com página reinicializada e placar espelhado,
IRQ própria sem encadear a da ROM (tick 368 Hz), desenho
incremental (só as células do jogador e do ogro, e HUD e
mensagem quando mudam), matriz de teclado direta via AY com
o registrador 7 reescrito a cada varredura. Sem soma de
comparações booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
num emulador Z80 genérico (requer `z80` e Pillow):
título, ajuda, escolha de labirinto Z/X, início pelo
teclado, andar O comendo ponto, P, subir I, descer A,
impulso com fogo gastando energia, ogro tirando uma vida,
limpar o labirinto forçando o último ponto, nível 2, fim
de jogo forçando a última vida e, em máquina fresca, início
pelo fogo do joystick com Y/1 andando, Q (baixo) descendo,
I subindo e fogo dando impulso. Resultado: **28/28 nas três
versões** (CG6, RG6 e SG6), previews `preview*.png`
conferidos visualmente. O smoke não prova carga por fita,
cores exatas nem ritmo no hardware — isso fica para o teste
no MAME4droid/hardware.
