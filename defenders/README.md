# Defenders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Heifer and
the Ox"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Defenders**, de **Simon Cox** (Dunstable, Bedfordshire);
- type-in para **ZX81 1K** em *Sinclair Programs*,
  **janeiro/fevereiro de 1983**, **p. 14** (texto da edição
  conferido; a descrição pública diz, em substância, que os
  aliens surgem à esquerda e deslizam sobre a superfície do
  planeta rumo à nave do jogador, à direita, e que no
  original a tecla 7 sobe, a 6 desce e a 0 dispara o raio
  blaster).

O slug `defenders` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página;
`3d-defender`, `planet-defender` e `qs-defenda` são outros
jogos). A pasta reservada `the-heifer-and-the-ox/` foi
renomeada para `defenders/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Os **aliens** surgem à esquerda e deslizam sobre a
**superfície do planeta** rumo à sua **nave**, à direita,
em uma de **8 faixas**. Suba e desça com a nave, alinhe-se
com a faixa do alien e dispare o **raio blaster** antes que
ele alcance a nave.

- Abate vale **50 pontos**, ou **100** se o alien já estiver
  perto da nave.
- Alien que alcança a nave custa uma das **3 vidas**.
- **Cota: 15 ou 25 abates** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante.
- Na **metade da cota** os aliens deslizam mais rápido e
  passam a vir até **3 de vez** (antes, até 2).
- Velocidade conforme o nível (fácil / normal / difícil).
  **A** no título muda o nível; **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: as 8 faixas sobre a superfície, o
limite de aliens simultâneos, os pontos por abate (com
prêmio por proximidade), as 3 vidas, a metade da cota mais
rápida e a cota são acréscimos do molde sobre a descrição
pública (aliens deslizando da esquerda rumo à nave, que
sobe/desce e dispara o raio). Os controles originais 7/6/0
viram A/Z ou O/P e M no teclado do MC-1000.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** ou **O/P** sobe e desce a nave e **M**
  dispara o raio. A tecla **Q** é inerte no teclado, porque é
  o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** (e esquerda/direita) move a
  nave e o botão de fogo dispara o raio.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/defenders.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `defenders.wav` / `defenders.cas` | `defenders-basic.wav` / `defenders-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `defenders-mono.wav` / `defenders-mono.cas` | `defenders-mono-basic.wav` / `defenders-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `defenders-sg6.wav` / `defenders-sg6.cas` | `defenders-sg6-basic.wav` / `defenders-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `defenders` (CG6 gaming) | `$2B8B` |
| `defenders-basic` (CG6 BASIC) | `$2D69` |
| `defenders-mono` (RG6 gaming) | `$2BAB` |
| `defenders-mono-basic` (RG6 BASIC) | `$2D89` |
| `defenders-sg6` (SG6 gaming) | `$2BAB` |
| `defenders-sg6-basic` (SG6 BASIC) | `$2D89` |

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

- CG6: **83/83**
- RG6: **84/84** (checagem extra de preto sobre branco)
- SG6: **83/83**

O smoke cobre título, A nível, B cota (15 e 25), H ajuda, Q
inerte no teclado, subir/descer a nave com A/Z e O/P, alien
surgindo e deslizando, piloto automático alinhando a nave e
disparando até cumprir a cota, metade da cota, bônus, deixar
os aliens passarem até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/defenders.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
