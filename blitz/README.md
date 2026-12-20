# Blitz — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 69 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Portal 2**, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Valve, lançado em 2011 para PC e
consoles modernos, sem nenhuma edição Sinclair. No lugar entrou
**Blitz**, da coletânea Cassette Five (ZX81, 1983), clássico
confirmado do ZX81 e ainda não convertido no conjunto (conferido nas
pastas já convertidas e nas outras pastas da sequência 69 antes de
codar).

## O jogo

Você sobrevoa uma cidade e tem de bombardear os prédios para abrir
caminho para o pouso. Pode subir e descer e soltar bombas; os prédios
são reconstruídos e ficam mais altos com o tempo — não bata num deles.

O avião cruza a tela sem parar, descendo um pouco a cada passagem e
acelerando aos poucos. Cada bomba derruba até dois andares (10 pontos
por andar); de tempos em tempos um prédio cresce um andar. Com a
cidade limpa, o avião pousa (bônus de 100 + 20 por vida) e vem outra
cidade, mais alta e mais rápida. Bater num prédio custa uma das três
vidas. No título, **D** escolhe o nível (1 a 3: prédios mais altos,
avião mais rápido, reconstrução mais ágil) e **H** mostra a ajuda.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto ou desenho original
foi copiado. Adaptações declaradas: esquerda/direita ajustam a
velocidade do avião; o nível D e os pontos por andar são desta
conversão.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** sobe/desce,
  **5/8** velocidade lenta/rápida, **M**/espaço solta a bomba,
  **P** pausa, **X** volta ao título.
- **Joystick 1** (comece com o fogo): cima/baixo ajustam a altitude
  (o baixo é a linha do **Q** na matriz), esquerda/direita a
  velocidade, fogo solta a bomba, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `blitz.wav/.cas` | `blitz-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `blitz-mono.wav/.cas` | `blitz-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `blitz-sg6.wav/.cas` | `blitz-sg6-basic.wav/.cas` |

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
`build.sh` (CG6 $2457/$2635, mono $247F/$265D, SG6 $25F3/$27D1).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, nível, pausa, altitude e velocidade, bombardeio mirando a
coluna sob o avião até limpar a cidade, pousar e entrar na cidade 2,
volta ao título e joystick completo.
