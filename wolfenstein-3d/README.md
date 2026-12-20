# Wolfenstein 3D — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 59 do conjunto **ZX 81 - MC 1000**.

## Edição ZX81 confirmada

Há edição ZX81 confirmada em descrição pública recente: uma
demo/missão de **Wolfenstein 3D** para Sinclair ZX81 com 16 KiB
de RAM compatível com WRX e chip de som AY externo (vídeo
"Wolfenstein 3D on a Sinclair ZX81? We Made It Fit in 16K"; a
descrição diz ser uma nova missão ZX81 inspirada no jogo da id
Software, que a máquina de 1 KiB não a roda e cita ZOMBOT como
shooter ZX81 anterior de nove níveis). As regras são as do tiro
em primeira pessoa conforme descrições públicas (manual e
catálogos): fugir do castelo andar a andar até o elevador,
guardas, SS, oficiais e cães, portas e chaves, paredes
secretas empurráveis, tesouros, comida e kits de saúde,
munição comum (teto 99) e quatro armas (faca, pistola,
metralhadora e chaingun), com bônus de mortes, segredos e
tesouro no fim do andar e vida extra por pontos. Conferido sem
duplicata nos 232 slugs já convertidos e nas pastas da
sequência 59 ao reservar esta.

Implementação original em C (z88dk, `+mc1000`) a partir dessas
descrições públicas: nenhuma ROM baixada, nenhum código, mapa,
desenho ou texto do original copiado — mapas, desenhos, textos
e sons são próprios.

## O jogo

Vista em primeira pessoa por lançamento de raios (16 colunas,
distância perpendicular) em labirintos de grade 16×12, **3
andares**, o último com chefe. Começa com saúde 100, 8 balas,
pistola e faca e 3 vidas.

- **Guardas** (100 pts), **SS** (500, solta a metralhadora),
  **oficiais** (400), **cães** (200, avançam rápido e mordem) e
  o **chefe** do 3º andar (1000). Quem vê você ou ouve tiro
  perto fica alerta: atira com chance de acerto por tipo ou
  avança pelo labirinto.
- **Portas** abrem andando contra elas; a **porta trancada**
  pede a **chave de ouro** do andar; atrás dela fica o
  **elevador**, que encerra o andar com tela de mortes,
  tesouro e segredos e bônus de 500 por categoria completa.
- **Parede secreta**: andar contra ela desliza e abre um nicho
  com tesouro (100/500 pts).
- **Itens**: munição +8 (guardas e oficiais soltam), kit +25,
  comida +10, chave, metralhadora no 1º andar, chaingun no 2º
  e vida extra no 3º. Munição comum às três armas de fogo,
  teto 99; vida extra também a cada 5000 pontos.
- Faca e pistola são semiautomáticas; metralhadora e chaingun
  disparam segurando o fogo. Morrer recomeça o andar com
  pistola e 8 balas, perdendo as armas pesadas.

Adaptações: 3 andares próprios de grade com giro de 90° e passo
por toque (ritmo de grade: a vista é redesenhada a cada passo,
giro ou tiro), mira assistida lateral, só chave de ouro, parede
secreta que desliza e abre nicho em vez de empurrar dois blocos
e vida extra a cada 5000 pontos.

## Controles

Quem começa escolhe o controle; não misture os dois no meio.

- **M**, espaço ou ENTER no título: teclado. **I/A** anda para
  frente/trás, **O/P** vira à esquerda/direita, **M**/espaço
  atira.
- **Fogo do joystick 1** no título: joystick — cima/baixo (Q é
  o baixo do joystick 1 na matriz) anda, esquerda/direita vira,
  fogo atira.
- **Z/X**: troca de arma (nos dois modos). **H**: ajuda.
  **T** durante o jogo: volta ao título.

O HUD mostra andar, pontos, vidas e rumo (N/L/S/O), saúde,
munição, arma e `*` quando está com a chave.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`)
e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `wolfenstein-3d.wav/.cas` | `wolfenstein-3d-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `wolfenstein-3d-mono.wav/.cas` | `wolfenstein-3d-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `wolfenstein-3d-sg6.wav/.cas` | `wolfenstein-3d-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem mistura
texto+blocos): placar e mensagens em letras de bloco 3×3 e a vista
em blocos 64×48. **O EMU1000 não renderiza SG6** — essa versão é
para hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê Play;
na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores com o
z88dk local e confere o limite duro de 16 KB (BSS abaixo de
`$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| wolfenstein-3d.bin | 15517 | $3D9D |
| wolfenstein-3d-basic.bin | 15270 | $3F7B |
| wolfenstein-3d-mono.bin | 15643 | $3E1B |
| wolfenstein-3d-mono-basic.bin | 15396 | $3FF9 |
| wolfenstein-3d-sg6.bin | 15636 | $3E14 |
| wolfenstein-3d-sg6-basic.bin | 15389 | $3FF2 |

Modo de jogo com página reinicializada e placar espelhado, IRQ
própria sem encadear a da ROM (tick 368 Hz), desenho incremental
(vista só quando posição, direção, inimigo à vista ou tiro mudam;
HUD e mensagem só quando mudam), matriz de teclado direta via AY
com o registrador 7 reescrito a cada varredura.
Sem soma de comparações booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer `z80` e Pillow): título, ajuda,
início pelo teclado, tiro no guarda à frente, andar/virar/voltar,
troca de arma com Z/X, munição do guarda, parede secreta e
tesouro do nicho, chave e elevador (posição e chave forçadas por
poke), andar 2, vitória forçando o 3º andar e, em máquina fresca,
início pelo fogo do joystick com I/Q (baixo), Y/1 virando e fogo
atirando.
Resultado: **32/32 nas três versões** (CG6, RG6 e SG6), previews
`preview*.png` conferidos visualmente. O smoke não prova carga por
fita, cores exatas nem ritmo no hardware — isso fica para o teste
no MAME4droid/hardware.
