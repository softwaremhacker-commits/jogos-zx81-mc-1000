# Racer 2 - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: The Wheels on the Bus -> Racer 2

O titulo cogitado, The Wheels on the Bus, nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): e cantiga
infantil, com jogos apenas em outras maquinas (apps e
coletaneas modernas). Tambem nao consta do catalogo do
conjunto nem do repo.

Substituto: **Racer 2**, programa ZX81/TS1000 (198x)
descrito no Timex/Sinclair Computers: corrida com
rolagem em que o jogador guia o carro para esquerda e
direita numa estrada que serpenteia tela acima; a
estrada e desenhada em blocos graficos e o carro e um H
invertido; bater na borda encerra o jogo. O slug
`racer-2` estava livre no catalogo, no repo e nas pastas
da sequencia 141 (conferido antes de fixar o substituto
e de novo antes de escrever); a pasta reservada
`wheels-on-the-bus` foi renomeada para `racer-2`.

Mecanica recriada da descricao publica, sem ROM, codigo,
arte ou textos copiados. Adaptacoes declaradas: estrada
de 8 casas que deriva para os lados; distancia e pontos
por trecho rolado; meta de distancia por nivel (vence ao
completar o nivel 5); cones na pista a partir do nivel
2; bater na borda ou num cone tira uma vida (no original
a batida encerrava), com 3 ou 5 vidas; turbo curto com
M/fogo quando a carga enche, valendo pontos em dobro;
A acelera um pouco e Z freia. Opcoes no titulo: A
velocidade (lenta, normal, rapida) e B vidas (3 ou 5).
Textos em pt-BR sem acentos.

## Controles

- Teclado: O/P guia o carro, A acelera, Z freia, M turbo.
  Q e inerte no teclado (e o baixo do joystick 1).
- Joystick 1: esquerda/direita guia, cima acelera, baixo
  freia, fogo turbo.
- Quem comeca escolhe o controle: ENTER/M comeca no
  teclado, fogo comeca no joystick. Nao misture os dois
  no meio do jogo.
- H ajuda no titulo; T pausa, ENTER volta; R recomeca
  (so no teclado).

## Versoes e fitas

Tres versoes, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`), em WAV e CAS
(12 fitas, com `.bin`/`.map` de cada build):

| Versao | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `racer-2` | `racer-2-basic` |
| RG6 fiel monocromatica (preto sobre branco) | `racer-2-mono` | `racer-2-mono-basic` |
| SG6 em blocos (tela toda em blocos) | `racer-2-sg6` | `racer-2-sg6-basic` |

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a maquina ate o prompt do BASIC, monte
e rebobine a fita (Gerenciador de Arquivos > Cassette),
digite `TLOAD`, depois Play no Controle da Fita e espere;
a tela parada depois do `TLOAD` e normal enquanto a
maquina escuta. Reserva: monte o WAV `-basic`, `LOAD`,
Play, depois `RUN`; rebobine antes de tentar de novo.

Notas de video: CG6 porta $98; RG6 `-DMONO` porta $9E,
preto sobre branco (conferido visualmente no preview);
SG6 `-DSG6` porta $60 - no MC-1000 o semigrafico e
global via porta $80 (pino A/S), sem mistura
texto+blocos celula a celula, por isso placar e
mensagens da SG6 tambem sao desenhados em blocos. A SG6
nao foi testada em hardware real e o EMU1000 nao
renderiza SG6.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de titulo `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

## Build

`./build.sh` compila os seis builds com z88dk `+mc1000`
(toolchain local do Freeway, se existir) e confere
BSS_END < $4000 (16 KB) em todos:

- `racer-2.bin` BSS_END=$2364
- `racer-2-basic.bin` BSS_END=$2542
- `racer-2-mono.bin` BSS_END=$2392
- `racer-2-mono-basic.bin` BSS_END=$2570
- `racer-2-sg6.bin` BSS_END=$2502
- `racer-2-sg6-basic.bin` BSS_END=$26E0

Modo de jogo com IRQ propria, teclado lido direto da
matriz pelo AY-3-8910 (reg7 reescrito a cada varredura),
desenho incremental sem apagar a cena inteira. Fonte
original em C em `src/racer-2.c`, sem os padroes que o
sccz80 miscompila (ex.: soma de comparacoes booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas tres
versoes, sem pokes (so leitura de variaveis): titulo,
opcoes A/B, ajuda, inicio por teclado, estrada rolando,
Q inerte, guia O/P, batida ao sair da pista, pontos,
relogio, pausa, recomecar, inicio por joystick com
guia, acelerador e freio, e AY reg7 sem violacao.
Resultado: **30/30 verificacoes em cada versao**
(CG6, RG6 e SG6), com os previews gerados pelo proprio
smoke.

O smoke nao prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso e
teste de Marcelo no aparelho. A versao SG6 tambem nao
tem teste em hardware e o EMU1000 nao a renderiza. Se
algo parecer errado, uma foto da tela ajuda a
diagnosticar.
