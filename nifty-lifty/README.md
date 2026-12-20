# Nifty Lifty — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 57 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

A sequência pedia **Wonder Boy**, mas nenhuma edição ZX81 dele se
confirmou em descrições públicas: Wonder Boy (Sega/Escape, 1986;
conversão Activision, 1987) saiu para arcade, SG-1000, Master
System, Game Gear, Commodore 64, Amstrad CPC e ZX Spectrum
48K/128K — sem ZX81 (listas de plataformas e catálogo Spectrum).
Entra **Nifty Lifty** (Currys, 1983, ZX81, de K. J. Bezant):
correr de uma borda da tela à outra subindo de andar, evitando um
número crescente de elevadores que sobem e descem no meio,
coletando itens; contato com elevador tira vida e terminar
depressa rende bônus de tempo (descrição de catálogo do Centre
for Computing History e de remake). Conferido sem duplicata nos
224 slugs já convertidos e nas pastas da sequência 57 (ainda
vazia ao reservar esta).

Implementação original em C (z88dk, `+mc1000`) a partir dessas
descrições públicas: nenhuma ROM baixada, nenhum código, desenho
ou texto do original copiado — desenhos, textos e sons são
próprios.

## O jogo

Corra até a seta piscante da borda para subir de andar: são 8
andares por nível, alternando a borda-alvo. No meio do prédio os
elevadores sobem e descem sem parar — atravesse a coluna deles
quando a cabine estiver longe do seu andar.

- Subir de andar: 100. Item de cada andar: 50.
- Chegar ao topo: 500 + 5 por segundo restante, e nível novo com
  um elevador a mais (de 2 até 5) e cabines mais rápidas; o
  tempo inicial cai 5 por nível (mínimo 40).
- Encostar num elevador ou deixar o tempo acabar custa uma vida
  (3 no total) e você renasce na borda de partida do andar.
- Recorde da sessão no cabeçalho.

Adaptações: 8 andares por nível com um item por andar, tempo e
pontuações próprios, cabines em colunas fixas do meio; só
esquerda/direita, como no original.

## Controles

Quem começa escolhe o controle; não misture os dois no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P** esquerda/
  direita (também 5/8).
- **Fogo do joystick 1** no título: joystick esquerda/direita
  (Q é o baixo do joystick 1 na matriz e não move — o jogo só
  usa esquerda/direita).
- **H**: ajuda. **T** durante o jogo: volta ao título.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`)
e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `nifty-lifty.wav/.cas` | `nifty-lifty-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `nifty-lifty-mono.wav/.cas` | `nifty-lifty-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `nifty-lifty-sg6.wav/.cas` | `nifty-lifty-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem mistura
texto+blocos): placar em letras de bloco, andares azuis,
elevadores vermelhos, itens verdes (a cor do SG6 é por byte 2×3).
**O EMU1000 não renderiza SG6** — essa versão é para
hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê Play;
na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores com o
z88dk local e confere o limite duro de 16 KB (BSS abaixo de
`$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---|
| nifty-lifty.bin | 8595 | $2293 |
| nifty-lifty-basic.bin | 8348 | $2471 |
| nifty-lifty-mono.bin | 8634 | $22BA |
| nifty-lifty-mono-basic.bin | 8387 | $2498 |
| nifty-lifty-sg6.bin | 8483 | $2223 |
| nifty-lifty-sg6-basic.bin | 8236 | $2401 |

Modo de jogo com página reinicializada e placar espelhado, IRQ
própria sem encadear a da ROM (tick 368 Hz), desenho incremental
(só atores e os trechos de andar/item que eles apagam, cabeçalho
quando muda), matriz de teclado direta via AY com o registrador 7
reescrito a cada varredura. Sem soma de comparações booleanas em
C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer `z80` e Pillow): título, ajuda,
início pelo teclado, correr para os dois lados, pegar item,
subir de andar pela seta, elevador tirar vida, topo subir de
nível com bônus e mais um elevador, tempo esgotado, fim de jogo
e, em máquina fresca, início pelo fogo do joystick com
esquerda/direita (Q/cima não mudam de andar).
Resultado: **24/24 nas três versões** (CG6, RG6 e SG6), previews
`preview*.png` conferidos visualmente. O smoke não prova carga por
fita, cores exatas nem ritmo no hardware — isso fica para o teste
no MAME4droid/hardware.
