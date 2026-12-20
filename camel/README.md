# Camel — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: What's the Time, Mr Wolf? → Camel

O cogitado era **What's the Time, Mr Wolf?**, mas não há
edição ZX81/TS1000 confirmada desse jogo: nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff) só aparece a brincadeira de pátio (o lobo diz
as horas e as crianças avançam; no "hora do jantar" ele
persegue o grupo) e um jogo de tabuleiro moderno. Sea
Wolf, Wolfpack e Wolfenstein 3D, já convertidos, são
outros jogos. Por isso houve troca, com a pasta renomeada
de `whats-the-time-mr-wolf/` para `camel/` dentro da
sequência 139.

Substituto: **Camel**, ZX81 16K registrado na Sinclair
Library (editora não registrada). O tema é o clássico de
fuga pelo deserto descrito em publicações da época (como
*More BASIC Computer Games*, 1979): fugir de camelo com os
perseguidores atrás, administrando sede, cansaço do camelo
e o cantil. O slug `camel` estava livre no catálogo, no
`repo/` e na sequência 139 (conferido antes de fixar o
substituto e de novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada a partir do tema e das descrições
públicas, com adaptações declaradas:

- Fugir pelo deserto até a meta em km (150/200/250, opção
  **A** no título), com os perseguidores 30 km atrás no
  início e avançando a cada turno (velocidade conforme o
  nível da opção **B**: fácil/normal/difícil). Se o vão
  (AT no placar) zerar, pegaram você.
- A cada turno, escolher uma ação: **BEBER** (zera a sede
  SE, gasta um gole do cantil AG, que começa com 3),
  **ANDAR** (5–12 km), **CORRER** (10–20 km, cansa mais),
  **DORMIR** (zera o cansaço CA) ou **VEJA** (mostra o
  estado sem gastar turno). Andar e correr sobem sede e
  cansaço; sede 7 mata de sede e cansaço 8 derruba o
  camelo, com avisos antes.
- Eventos raros ao andar/correr: oásis (restaura sede,
  cansaço e cantil) e tempestade de areia (sede +1).
- Pontos: km percorridos; vencendo, bônus de 50 por gole
  restante e 5 por km de vão.
- No placar: KM e quanto FALTA no topo; embaixo AG (água),
  SE (sede), CA (cansaço) e AT (vão dos perseguidores).
  Os perseguidores desenhados se aproximam conforme o vão
  diminui, e as pernas do camelo alternam.

## Controles

- Título: **A** meta, **B** nível, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** escolhe a ação, **M** faz a ação;
  **A**–**E** faz direto (beber/andar/correr/dormir/veja).
  **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita escolhe a ação, fogo faz a
  ação (sem pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `camel` | `camel-basic` |
| RG6 fiel monocromática (preto sobre branco) | `camel-mono` | `camel-mono-basic` |
| SG6 em blocos (placar em blocos) | `camel-sg6` | `camel-sg6-basic` |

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

- `camel.bin` — BSS_END `$2625`
- `camel-basic.bin` — BSS_END `$2803`
- `camel-mono.bin` — BSS_END `$264B`
- `camel-mono-basic.bin` — BSS_END `$2829`
- `camel-sg6.bin` — BSS_END `$27D3`
- `camel-sg6-basic.bin` — BSS_END `$29B1`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
escolher ação com O/P, fazer ANDAR com M (avanço de
5–12 km, perseguidores avançam, pontos = km), ações
diretas B/A/D/E/C (andar, beber zera a sede e gasta o
cantil, dormir zera o cansaço, veja sem gastar turno,
correr avança 10–20 km), relógio, pausa e recomeço e
joystick (escolhe com esquerda/direita e faz com o fogo),
com conferência do modo de vídeo, do BSS e do registrador
7 do AY. Resultado: **35/35 verificações em cada versão**
(CG6, RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6
é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
