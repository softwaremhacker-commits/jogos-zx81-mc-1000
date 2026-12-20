# Privateer — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 68 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Elden Ring**, mas não se confirmou edição ZX81
dele nas descrições públicas: é da FromSoftware, lançado em 2022 para
PC e consoles modernos, sem nenhuma edição Sinclair (só demakes de
fãs para outras máquinas). No lugar entrou **Privateer** (MC
Lothlorien, ZX81, 1983), clássico confirmado do ZX81 e ainda não
convertido no conjunto (conferido nas pastas já convertidas e nas
outras pastas da sequência 68 antes de codar).

## O jogo

Você comanda uma canhoneira britânica caçando corsários franceses, em
três fases. No título, **D** escolhe o nível (1 a 3: casco mais fino,
bateria e corsário final mais resistentes) e **H** mostra a ajuda.

1. **A bateria costeira.** Um penhasco com canhão guarda a entrada.
   Ajuste a **elevação** do tiro (cima/baixo) e o **atraso da
   espoleta** (esquerda/direita, 1 a 9; 5 é neutro, cada ponto a mais
   alonga o alcance em 3 jardas) e atire com fogo: a trajetória é
   desenhada e o resultado diz se foi curto, longo ou acerto. Tiro
   errado custa casco — a bateria responde. Acerte até calá-la.
2. **A caça.** Cinco corsários, um de cada vez, navegando de um lado
   a outro, com **vento** variando a cada encontro e empurrando sua
   canhoneira. Manobre até ficar **no alcance** e segure a posição
   até a barra encher — sem colidir, que colisão custa casco.
3. **O duelo final.** O último corsário no horizonte atira sem parar.
   Você só responde quando o imediato avisa que os **canhões estão
   prontos**; mire na posição dele (teclas **1 a 9** no teclado, ou
   esquerda/direita) e atire. Afunde-o antes que ele afunde você.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto ou desenho original
foi copiado. Adaptações declaradas: a distância da bateria é mostrada
em jardas para a elevação ser ajustável sem chute cego; segurar o
alcance na fase 2 é uma barra que enche; a mira 1–9 também anda com
esquerda/direita.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** cima/baixo,
  **5/8** esquerda/direita, **M**/espaço (fogo) atira, **1–9** mira
  direto no duelo, **P** pausa, **X** volta ao título.
- **Joystick 1** (comece com o fogo): direções movem/ajustam (o baixo
  é a linha do **Q** na matriz), fogo atira, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `privateer.wav/.cas` | `privateer-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `privateer-mono.wav/.cas` | `privateer-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `privateer-sg6.wav/.cas` | `privateer-sg6-basic.wav/.cas` |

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
`build.sh`. Smoke test em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões, teclado e
joystick, sem pokes): título, ajuda, nível, elevação/atraso e tiros
até calar a bateria, perseguição e alcance dos cinco corsários,
duelo vencido mirando 1–9 com os canhões prontos, pausa e joystick
completo.
