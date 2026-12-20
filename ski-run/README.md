# Ski Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Blind Man's Buff → Ski Run

O cogitado era **Blind Man's Buff** (cabra-cega), mas não
há edição ZX81/TS1000 confirmada desse jogo: nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff) só apareceram a brincadeira tradicional e jogos
modernos homônimos de outras plataformas, nenhum título de
ZX81. Por isso houve troca, com a pasta renomeada de
`blind-mans-buff/` para `ski-run/` dentro da sequência 136.

Substituto: **Ski Run**, de *The ZX81 Pocket Book* (Trevor
Toms, Phipps Associates, 1981, p. 14, para 16K; o livro
consta na Sinclair Library e foi resenhado no
Timex/Sinclair Computers). Pela descrição pública do livro:
slalom de inverno — guiar o esquiador morro abaixo
desviando dos postes, com duas pistas escolhidas ao acaso,
batidas contadas e linha de chegada. O slug `ski-run`
estava livre no catálogo, no `repo/` e na sequência 136
(conferido antes de fixar o substituto e de novo antes de
escrever).

Recriação original em C a partir da descrição pública, com
textos em pt-BR sem acentos e desenho próprio: sem ROM,
código ou arte copiados do original.

## O jogo e as adaptações

- A pista desce sem parar e as portas (pares de postes)
  vêm ao encontro do esquiador. Passar entre os dois
  postes é porta limpa e vale 10 pontos; bater num poste
  (ou passar por fora) conta queda, derruba o esquiador
  por um instante e atrasa a descida.
- No fim das portas vem a linha de chegada xadrez, com
  bônus de tempo e tela de resultado (portas limpas,
  quedas, tempo, bônus, pontos e recorde).
- Opções no título: **A** pista (sorteio entre as duas,
  como no original, ou pista 1 larga / pista 2 estreita),
  **B** portas (30/50/80), **C** velocidade
  (lenta/normal/rápida).
- Adaptações declaradas: pista escolhível no título além
  do sorteio original, comprimento e velocidade opcionais,
  acelerar/freiar durante a descida, queda que derruba e
  atrasa, pontos por porta limpa e bônus de tempo. O
  núcleo — descer desviando dos postes das portas, duas
  pistas, batidas contadas até a chegada — é o do
  original.

## Controles

- Título: **A** pista, **B** portas, **C** velocidade,
  **H** ajuda, **M**/ENTER/espaço joga no teclado; fogo ou
  direção do joystick 1 joga no joystick. Quem começa
  escolhe o controle; não misture teclado e joystick na
  mesma descida.
- Teclado: **O**/**P** desvia, **A** acelera (posição de
  ovo), **Z** freia. **T** pausa (ENTER volta, **T** de
  novo sai para o título), **R** recomeça a descida. **Q**
  é o baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita desvia, cima acelera,
  baixo freia (sem pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ski-run` | `ski-run-basic` |
| RG6 fiel monocromática (preto sobre branco) | `ski-run-mono` | `ski-run-mono-basic` |
| SG6 em blocos (placar em blocos) | `ski-run-sg6` | `ski-run-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado
em blocos. O EMU1000 não renderiza SG6 e não há teste em
hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte
e rebobine a fita, digite `TLOAD` e aperte Play. Se não
carregar, use a fita `-basic` correspondente: monte,
`LOAD`, Play, e depois `RUN` (rebobine antes de tentar de
novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `ski-run.bin` — BSS_END `$24A7`
- `ski-run-basic.bin` — BSS_END `$2685`
- `ski-run-mono.bin` — BSS_END `$24D1`
- `ski-run-mono-basic.bin` — BSS_END `$26AF`
- `ski-run-sg6.bin` — BSS_END `$2646`
- `ski-run-sg6-basic.bin` — BSS_END `$2824`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker (só as linhas
de porta, as bordas e o esquiador são redesenhados a cada
passo da rolagem) e sem padrões que o sccz80 miscompila
(ex.: soma de comparações booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B/C, ajuda, Q inerte no teclado,
desviar com O/P, acelerar com A e frear com Z (intervalo
de rolagem lido da variável), pausa e recomeço, descida
acelerando com portas julgadas (limpas + quedas = portas,
pontos = 10 por porta limpa), chegada na pista curta de
30 portas com recorde, volta ao título e joystick
(desvia, cima acelera, baixo freia), com conferência do
modo de vídeo, do BSS e do registrador 7 do AY. Resultado:
**37/37 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
