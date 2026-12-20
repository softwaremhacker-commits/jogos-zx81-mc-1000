# Bug Splat — ZX 81 no MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 130 do conjunto ZX 81 - MC 1000. Conversão local, ainda não publicada.

## Troca declarada

O cogitado era **Don't Break the Ice** (jogo de festa). Não se confirmou edição ZX81/TS1000 dele nas listas consultadas (NVG/WOS, INDEX TSLIB/NVG, Sinclair Library, Timex/Sinclair Computers, zx81stuff): é o jogo de mesa da Schaper (1968), depois Hasbro/Milton Bradley, de derrubar blocos de gelo sem deixar a figura cair. Sem edição ZX81 confirmada, foi substituído por um clássico ZX81 confirmado ainda não convertido, com o slug conferido livre no catálogo, no `repo/` e nas pastas da sequência 130 antes de fixar e de novo antes de escrever (a pasta reservada foi renomeada para `bug-splat/`).

Substituto: **Bug Splat**, programa em código de máquina para ZX81 de 1K, da Cassette One de Michael Orwin (onze programas de 1K), anunciada na Sinclair User e na Sinclair Programs de setembro a novembro de 1982. Das fontes públicas só constam o título e o suporte; as regras abaixo foram recriadas a partir do gênero que o título indica (esmagar insetos), sem ROM, código, arte ou textos copiados.

## Como se joga

Insetos nascem nas bordas da arena e andam rumo ao bolo no centro. Você move o mata-moscas e esmaga os insetos antes que cheguem: cada esmagado vale 50, 75 ou 100 pontos conforme o tipo. Inseto que alcança o bolo come uma fatia; o bolo tem 5 fatias e, se acabarem, a partida termina. A partida também termina quando o tempo acaba. Esmagar a cota da fase (10, depois +10 a cada fase) sobe a fase, dá bônus de 200 pontos e acelera nascimentos e insetos. Meta de referência: 1000 pontos.

- Título: **A** nível (1 a 3), **Z** tempo (30/60/90 s), **2** som ligado/mudo, **H** ajuda, **M** ou ENTER joga no teclado, fogo do joystick 1 joga no joystick.
- Jogo (teclado): **A** sobe, **Z** desce, **O/P** lados, **M** esmaga, **D** desiste, **:** pausa.
- Jogo (joystick 1): direções movem (baixo é a linha do Q na matriz), fogo esmaga, esquerda+direita pausa. Não misture teclado e joystick na mesma partida: quem começa decide o modo.

## Adaptações declaradas

- Mecânica recriada (bolo de 5 fatias, cota por fase, meta de 1000) por só o título do original ser conhecido; não é transcrição do programa de 1K.
- Textos em pt-BR sem acentos, fonte 3x5 e desenhos próprios do conjunto.
- Três versões do mesmo jogo: **CG6 colorida** (margem verde, bolo azul, insetos vermelhos, mata-moscas amarelo), **RG6 fiel monocromática** (preto sobre branco, no espírito do ZX81) e **SG6 em blocos** (tela toda em blocos semigráficos; no MC-1000 o SG4/SG6 é global pela porta $80, sem mistura de texto e blocos célula a célula, então placar e mensagens também são desenhados em blocos).
- Modo de jogo do MC-1000, IRQ própria de tique, desenho incremental sem apagar a cena, teclado lido direto da matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura, som pelo AY.

## Builds e fitas

Cada versão tem a fita principal de modo de jogo (`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` ao lado.

| Build | Fitas | BSS_END |
|---|---|---|
| CG6 gaming | `bug-splat.wav/.cas` | $2463 |
| CG6 BASIC | `bug-splat-basic.wav/.cas` | $2641 |
| RG6 gaming | `bug-splat-mono.wav/.cas` | $24B2 |
| RG6 BASIC | `bug-splat-mono-basic.wav/.cas` | $2690 |
| SG6 gaming | `bug-splat-sg6.wav/.cas` | $26F7 |
| SG6 BASIC | `bug-splat-sg6-basic.wav/.cas` | $28D5 |

Todos com BSS_END abaixo de $4000: cabem nos 16 KB. `./build.sh` recompila os seis com o z88dk `+mc1000` local do projeto do Freeway (ou o do PATH) e confere o limite.

Para carregar: copie o WAV para a pasta das ROMs, inicie a máquina até o prompt do BASIC, monte e rebobine a fita, digite `TLOAD` e dê Play; na reserva, `LOAD`, Play e depois `RUN`.

## Previews e smoke

Seis previews conferidos visualmente: `preview.png`, `preview-mono.png` e `preview-sg6.png` (jogo) e `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png` (título). Na RG6 o desenho é preto sobre branco; na SG6 tudo é bloco, inclusive o placar.

Smoke Z80 sem pokes (`tests/smoke_z80.py`, mesmo roteiro nas três versões: opções, ajuda, movimento nos quatro sentidos, esmagar inseto e pontuar, pausa, fatia comida, desistência, fim por bolo/tempo e joystick com fogo e pausa): **37/37 na CG6, 37/37 na RG6 e 37/37 na SG6**.

O que o smoke não prova: carga de fita, cores exatas, ritmo e leitura de teclado/joystick no MAME4droid real são teste de Marcelo; a SG6 não tem hardware de referência aqui e o EMU1000 não renderiza SG6, então a versão em blocos só foi conferida no emulador Z80 do smoke e nos previews gerados dele.
