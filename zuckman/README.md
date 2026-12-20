# Zuckman — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 56 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

A sequência pedia **Chase H.Q.**, mas nenhuma edição ZX81 dele se
confirmou em descrições públicas: Chase H.Q. (Taito, 1988; conversão
Ocean, 1989) saiu para arcade, ZX Spectrum, Commodore 64, Amiga,
Atari ST, Amstrad CPC, MSX e consoles — sem ZX81 (listas de
plataformas e resenhas da época). Entra **Zuckman** (DJL Software,
1982, ZX81 16K), dito a primeira versão do come-pontos de labirinto
para o ZX81, em código de máquina, com labirinto 29×21, quatro
fantasmas independentes e recorde (Sinclair User, jul./set. 1982 e
abr. 1983). Conferido sem duplicata nos 220 slugs já convertidos e
nas pastas já criadas da sequência 56 (brick-stop, dragon-maze,
the-gauntlet).

Implementação original em C (z88dk, `+mc1000`) a partir dessas
descrições públicas: nenhuma ROM baixada, nenhum código, desenho,
texto ou labirinto do original copiado — labirinto, desenhos,
textos e sons são próprios.

## O jogo

Coma todos os 201 pontos do labirinto fugindo de 4 fantasmas, cada
um com um alvo próprio (você, à sua frente, espelhado, e um que
recua para o canto quando chega perto). Os fantasmas saem da casa
central um a um; há um túnel lateral que liga as duas bordas.

- Ponto: 10. Pastilha de poder (cantos): 50 e inverte a caça por
  cerca de 7 segundos — fantasma comido vale 200/400/800/1600 em
  sequência e volta para a casa.
- Fruta bônus aparece sob a casa após 70 pontos: vale 100 × fase.
- Limpar o labirinto: +500 e fase nova, fantasmas mais rápidos.
- 3 vidas; ser pego custa uma. Recorde da sessão no cabeçalho.

Adaptações: labirinto próprio 21×21 (o original era 29×21),
movimento por célula, fantasmas comidos retornam à casa em vez de
olhos viajantes, sem telas de interlúdio nem recorde persistente.

## Controles

Quem começa escolhe o controle; não misture os dois no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P** esquerda/
  direita, **A** baixo, **I** cima (também 5/8/7/6).
- **Fogo do joystick 1** no título: joystick (Q é o baixo do
  joystick 1 na matriz).
- **H**: ajuda. **T** durante o jogo: volta ao título.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`)
e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `zuckman.wav/.cas` | `zuckman-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `zuckman-mono.wav/.cas` | `zuckman-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `zuckman-sg6.wav/.cas` | `zuckman-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem mistura
texto+blocos): placar em letras de bloco, paredes e pontos azuis
(a cor do SG6 é por byte 2×3). **O EMU1000 não renderiza SG6** —
essa versão é para hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê Play;
na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores com o
z88dk local e confere o limite duro de 16 KB (BSS abaixo de
`$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---|
| zuckman.bin | 10827 | $2B4B |
| zuckman-basic.bin | 10580 | $2D29 |
| zuckman-mono.bin | 10858 | $2B6A |
| zuckman-mono-basic.bin | 10611 | $2D48 |
| zuckman-sg6.bin | 10545 | $2A31 |
| zuckman-sg6-basic.bin | 10298 | $2C0F |

Modo de jogo com página reinicializada e placar espelhado, IRQ
própria sem encadear a da ROM (tick 368 Hz), desenho incremental
(só as células dos atores e o cabeçalho quando muda), matriz de
teclado direta via AY com o registrador 7 reescrito a cada
varredura. Sem soma de comparações booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer `z80` e Pillow): título, ajuda,
início pelo teclado, quatro direções, comer pontos, pastilha de
poder, comer fantasma, morte, fase nova, fim de jogo e, em máquina
fresca, início pelo fogo do joystick com as quatro direções.
Resultado: **27/27 nas três versões** (CG6, RG6 e SG6), previews
`preview*.png` conferidos visualmente. O smoke não prova carga por
fita, cores exatas nem ritmo no hardware — isso fica para o teste
no MAME4droid/hardware.
