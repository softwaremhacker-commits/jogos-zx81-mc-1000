# Dunkirk — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Mole and His
Mother"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Dunkirk**;
- type-in para **ZX81** em *Sinclair Programs*, **dezembro de
  1983**, **p. 55** (seção ZX-81 do índice da edição
  conferida; autor não identificado nas fontes consultadas).

O slug `dunkirk` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-mole-and-his-mother/` foi
renomeada para `dunkirk/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e do tema público da evacuação
de Dunquerque (barcos resgatando soldados da praia para os
navios), com as adaptações declaradas abaixo.

## Como jogar

Você comanda um **barco de resgate** em **16 colunas**, entre a
praia no topo e o navio. Alinhe o barco na **coluna do soldado**
na praia e aperte a ação para **embarcar**; depois alinhe na
**coluna do navio** e aperte a ação para **entregar**. Cada
travessia tem um **relógio**: se ele zerar, custa uma das
**3 vidas**. Apertar a ação fora do alvo desconta tempo.

- Entregar um soldado vale **+150 pontos** mais o tempo
  restante da travessia dividido por 10.
- **Cota: 8 ou 12 soldados** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o relógio aperta (três quartos do
  tempo) e o **alvo desliza uma coluna** no meio da travessia
  ("ALVO MEXEU!").
- Relógio por travessia: 30/24/18 segundos conforme o nível
  (fácil / normal / difícil). **A** no título muda o nível;
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o barco em 16 colunas, o embarque e a
entrega por alinhamento com a tecla de ação, o relógio por
travessia com desconto por erro, os pontos por entrega, as
3 vidas, o aperto do relógio e o deslize do alvo na metade da
cota e a cota são acréscimos do molde sobre o tema público do
resgate na praia.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** move o barco e **M** embarca
  ou entrega. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** (e cima/baixo, que
  também deslocam) move o barco e o botão de fogo embarca ou
  entrega.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/dunkirk.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `dunkirk.wav` / `dunkirk.cas` | `dunkirk-basic.wav` / `dunkirk-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `dunkirk-mono.wav` / `dunkirk-mono.cas` | `dunkirk-mono-basic.wav` / `dunkirk-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `dunkirk-sg6.wav` / `dunkirk-sg6.cas` | `dunkirk-sg6-basic.wav` / `dunkirk-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `dunkirk` (CG6 gaming) | `$2AF6` |
| `dunkirk-basic` (CG6 BASIC) | `$2CD4` |
| `dunkirk-mono` (RG6 gaming) | `$2B1C` |
| `dunkirk-mono-basic` (RG6 BASIC) | `$2CFA` |
| `dunkirk-sg6` (SG6 gaming) | `$2AB2` |
| `dunkirk-sg6-basic` (SG6 BASIC) | `$2C90` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, mover o barco com O/P e A/Z, erro de ação
fora do alvo, alvo válido marcado na grade, relógio por nível,
piloto automático buscando na praia e entregando no navio até
cumprir a cota, metade da cota, cena do resgate surgindo,
bônus, ficar parado até o relógio zerar e perder as vidas no
difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/dunkirk.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
