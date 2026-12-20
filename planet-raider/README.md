# Planet Raider — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 74 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Terraria**, mas não se confirmou edição ZX81
dele nas descrições públicas (é um jogo de 2011, sem edição
Sinclair). No lugar entrou **Planet Raider** (Novus Software,
1983), clássico confirmado do ZX81 de 16K — a resenha da época
descreve a missão de recolher combustível de quatro depósitos sob
gravidade, com impulso e rotação, fugindo dos bunkers e do OVNI
guardião — e ainda não convertido no conjunto (conferido nas
pastas já convertidas e nas outras pastas da sequência 74 antes
de codar).

## O jogo

Sua nave sai da base para roubar combustível: em cada planeta há
**4 depósitos** sobre o terreno montanhoso. Toque num depósito
para recolher (100 pontos e tanque mais cheio); recolher os 4
completa a etapa (bônus de 500) e avança para o próximo planeta,
com mais bunkers e um OVNI guardião mais rápido. Vence ao
completar a **terceira etapa** (2700 pontos no máximo).

A **gravidade** puxa a nave para baixo o tempo todo. Você gira a
nave para os lados (5 inclinações) e aplica **impulso** na direção
do nariz, gastando combustível — a barra vermelha no topo mostra
o tanque. Sem combustível, não há impulso. Os **bunkers** atiram
quando você passa alto perto deles e o **OVNI** persegue você na
horizontal lá em cima. Bater no terreno fora da base, ser atingido
por um tiro ou colidir com o OVNI custa uma das **3 vidas**;
pousar devagar na base à esquerda é seguro. Para baixo é o
**freio**, para domar a descida sobre um depósito.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, mapa ou desenho
original foi copiado — terreno, posições e desenhos são novos,
seguindo as regras públicas (quatro depósitos, gravidade,
impulso e rotação, bunkers e OVNI). Adaptações declaradas: três
etapas com bônus e vitória ao fim da terceira, freio na tecla de
baixo e recolhimento por toque no depósito.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **5/8** gira a
  nave, **7**, **M** ou espaço é o impulso, **6** é o freio,
  **P** pausa, **X** volta ao título. **H** no título mostra a ajuda.
- **Joystick 1** (comece com o fogo): esquerda/direita gira, cima
  ou fogo é o impulso, baixo é o freio (o baixo é a linha do **Q**
  na matriz), fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `planet-raider.wav/.cas` | `planet-raider-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `planet-raider-mono.wav/.cas` | `planet-raider-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `planet-raider-sg6.wav/.cas` | `planet-raider-sg6-basic.wav/.cas` |

Na SG6 o placar vai em letras de bloco (o A/S é global na porta
$80, sem mistura texto+blocos); o EMU1000 não renderiza SG6.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine
a fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte
Play no Controle da Fita. Na fita alternativa, digite `LOAD`, Play, e
depois `RUN`. As fitas foram geradas com `-Cz--fast` (carga rápida de
emulador); para hardware real, regrave sem essa opção pelo
`build.sh`.

## Técnica

z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM,
desenho incremental (só o que muda), matriz de teclado direta pelo
AY-3-8910 com o registrador 7 reescrito a cada varredura. Limite duro
de 16 KB: BSS abaixo de $4000 nos seis builds, conferido no
`build.sh` (CG6 $2EEF/$30CD, mono $2F17/$30F5, SG6 $2EAF/$308D).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, pausa, rotação, impulso contra a gravidade gastando
combustível, campanha completa das 3 etapas recolhendo os 12
depósitos com piloto automático só de teclas e vencendo com 2700
pontos, tiros de bunker e OVNI em movimento, volta ao título e
joystick (girar, impulsionar, freio no Q, pausa) — 40 checks por
versão, todos OK.
