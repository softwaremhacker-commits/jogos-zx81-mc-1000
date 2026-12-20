# Froggy — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 70 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dishonored**, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Arkane/Bethesda, lançado em 2012
para PC, PS3 e Xbox 360, sem nenhuma edição Sinclair. No lugar entrou
**Froggy** (DJL Software, ZX81, 1982), clássico confirmado do ZX81 e
ainda não convertido no conjunto (conferido nas pastas já convertidas
e nas outras pastas da sequência 70 antes de codar).

## O jogo

Guie o sapo pela estrada movimentada sem ser atropelado e depois pelo
rio sobre troncos e cascos de tartaruga sem cair na água, até uma das
cinco casas na margem oposta. A estrada tem 3 faixas, com caminhões e
carros rápidos; o rio tem 4 faixas alternando troncos e tartarugas —
e as tartarugas afundam de tempos em tempos. São cinco vidas, contra
o relógio (cerca de 25 segundos na primeira tela, menos nas
seguintes). De vez em quando um bebê-sapo desce o rio num tronco:
pegue-o e leve-o até uma casa para ganhar 200 pontos. Casa já cheia
não vale outra; com as cinco cheias vem a tela seguinte, mais rápida
— são quatro telas, e depois a quarta se repete. Da segunda tela em
diante um jacaré pode estar esperando numa das casas, e da terceira
uma cobra patrulha a margem do meio. No título, **D** escolhe o nível
(1 a 3: faixas mais rápidas e menos tempo) e **H** mostra a ajuda.

Pontos: 10 por fileira avançada, 100 por casa cheia mais bônus pelo
tempo restante, 200 pelo bebê-sapo resgatado.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto ou desenho original
foi copiado. Adaptações declaradas: os pontos por avanço e por casa,
o nível D e o fogo como salto para cima são desta conversão.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **5/8** esquerda/
  direita, **7/6** cima/baixo, **M**/espaço salta para cima,
  **P** pausa, **X** volta ao título.
- **Joystick 1** (comece com o fogo): direções saltam (o baixo é a
  linha do **Q** na matriz), fogo salta para cima, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `froggy.wav/.cas` | `froggy-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `froggy-mono.wav/.cas` | `froggy-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `froggy-sg6.wav/.cas` | `froggy-sg6-basic.wav/.cas` |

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
`build.sh` (CG6 $30E2/$32C0, mono $3108/$32E6, SG6 $30AD/$328B).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, nível, pausa, saltos nas quatro direções, travessia completa
da estrada e do rio enchendo as cinco casas até a tela 2, volta ao
título e joystick completo.
