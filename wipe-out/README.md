# Wipe Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Man and the
Wood"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Wipe Out**, de **Keith Paterson** (Newmarket, Suffolk);
- type-in para **ZX81 1K** em *Sinclair Programs*,
  **julho/agosto de 1982**, **p. 23** (índice da edição e texto
  conferidos; a descrição pública diz, em substância, que dois
  muros são exibidos com um O entre eles, que o O pode eliminar
  os muros mas deixa um rastro de Os atrás de si ao mover na
  vertical, sem rastro ao mover na horizontal, que o objetivo
  é terminar com um único O na tela e que o O se move pelas
  teclas de cursor).

O slug `wipe-out` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-man-and-the-wood/` foi renomeada para
`wipe-out/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você é o **O** entre **dois muros** numa grade de **16×9**,
com os muros nas colunas 3 e 12 (**18 tijolos** por par).
Entre num tijolo para apagá-lo. Mover na **vertical deixa um
rastro de O** na casa que fica para trás; passar na
**horizontal sobre o rastro** apaga o rastro. Termine o par
com **um único O** na tela para levar o bônus cheio.

- Tijolo apagado vale **+50 pontos**; rastro limpo na
  horizontal vale **+10**.
- Fim do par: bônus de **300 menos 20 por rastro** restante
  (só um O na tela vale os 300 cheios).
- **Cota: 18 ou 36 tijolos** (tecla **B** no título), ou seja,
  um ou dois pares de muros. Cumprir a cota dá bônus de 100
  pontos por vida restante e 2 por segundo restante.
- Relógio por par conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma das **3 vidas** e os tijolos do par
  voltam. Na **metade da cota** o relógio drena o dobro
  ("METADE TEMPO X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a grade 16×9 com muros nas colunas 3 e
12, os pontos por tijolo e por rastro, o bônus de fim de par
descontado por rastro, o relógio por par com 3 vidas, o pulo
horizontal de 2 casas, a aceleração do relógio na metade da
cota e a cota são acréscimos do molde sobre a descrição
pública (dois muros, um O que os elimina deixando rastro só
na vertical, terminar com um único O).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move na horizontal, **A/Z** move na
  vertical e **M** pula 2 casas na horizontal, sem deixar
  rastro. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **direções** movem o O e o botão de fogo
  pula 2 casas na horizontal.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/wipe-out.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `wipe-out.wav` / `wipe-out.cas` | `wipe-out-basic.wav` / `wipe-out-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `wipe-out-mono.wav` / `wipe-out-mono.cas` | `wipe-out-mono-basic.wav` / `wipe-out-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `wipe-out-sg6.wav` / `wipe-out-sg6.cas` | `wipe-out-sg6-basic.wav` / `wipe-out-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `wipe-out` (CG6 gaming) | `$28D3` |
| `wipe-out-basic` (CG6 BASIC) | `$2AB1` |
| `wipe-out-mono` (RG6 gaming) | `$28EF` |
| `wipe-out-mono-basic` (RG6 BASIC) | `$2ACD` |
| `wipe-out-sg6` (SG6 gaming) | `$2973` |
| `wipe-out-sg6-basic` (SG6 BASIC) | `$2B51` |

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

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (18 e 36), H ajuda, Q
inerte no teclado, mover o O com O/P e A/Z, rastro deixado na
vertical e limpo na horizontal com os pontos, pulo de 2 casas
com M, muros e tijolos marcados na grade, tempo por nível,
piloto automático apagando tijolos pelo caminho mais curto até
cumprir a cota, metade da cota, cena dos muros surgindo,
bônus, relógio esgotando até perder as vidas no difícil, pausa
com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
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
`src/wipe-out.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
