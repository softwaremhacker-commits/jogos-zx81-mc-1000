# Ghost Trekker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Young Crab
and His Mother"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Ghost Trekker** (grafado **GHOSTTREKKER** no índice da
  revista), de **Alistair Crowe**;
- type-in para **ZX81 expandido** em *Sinclair Programs*,
  **novembro/dezembro de 1982**, **p. 26**.

O slug `ghost-trekker` (e a variante `ghosttrekker`) estava
livre no catálogo, no `repo/` e em todas as pastas
`sequencia-*/` (conferido antes de fixar, com e sem hífen e
a fonte revista + edição + página). A pasta reservada
`the-young-crab-and-his-mother/` foi renomeada para
`ghost-trekker/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Cace o **fantasma** pela **casa mal-assombrada**: você e ele
deixam **rastro**, e cruzar um rastro — o seu ou o dele —
mata. Encurralar o fantasma, sem saída para ele, também o
captura, e o tempo da caçada corre no placar.

- O caçador **anda sozinho**; você só **vira** (sem
  meia-volta). Começa na porta, à esquerda da casa.
- Captura vale **100 pontos** e repõe **3 de tempo**; cada
  **terceiro fantasma é dourado** e vale **+50** extras.
  Chegar colado no fantasma também captura.
- A **lanterna** congela o fantasma por alguns segundos e
  apaga o seu rastro, mas são só **3 por casa**.
- Bater na parede, num móvel, num rastro ou zerar o tempo
  custa uma das 3 vidas.
- **Cota: 4 ou 6 fantasmas** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** o fantasma acelera e surgem mais
  móveis na casa.
- **A** no título muda o nível (fácil / normal / difícil —
  fantasma mais lento ou rápido e tempo menor); **H** mostra
  a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: casa 16x9 com móveis, caçador
começando na porta à esquerda e andando sozinho com viradas
sem meia-volta, rastro que some após alguns passos,
lanterna que congela o fantasma e apaga o rastro do
caçador, fantasma dourado a cada três, captura ao chegar
colado, pontos, reposição de tempo, fantasma mais rápido e
mais móveis na metade da cota e cota são acréscimos do
molde sobre a descrição pública (caçar o fantasma pela casa
mal-assombrada, os dois deixando rastro que não pode ser
cruzado, encurralar captura, bater num rastro mata e o
tempo é mostrado).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A** vira para cima, **Z** para baixo,
  **O/P** vira para esquerda/direita e **M** acende a
  lanterna. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo/esquerda/direita** vira e o
  botão de fogo acende a lanterna.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/ghost-trekker.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `ghost-trekker.wav` / `ghost-trekker.cas` | `ghost-trekker-basic.wav` / `ghost-trekker-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `ghost-trekker-mono.wav` / `ghost-trekker-mono.cas` | `ghost-trekker-mono-basic.wav` / `ghost-trekker-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `ghost-trekker-sg6.wav` / `ghost-trekker-sg6.cas` | `ghost-trekker-sg6-basic.wav` / `ghost-trekker-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `ghost-trekker` (CG6 gaming) | `$3664` |
| `ghost-trekker-basic` (CG6 BASIC) | `$3842` |
| `ghost-trekker-mono` (RG6 gaming) | `$3684` |
| `ghost-trekker-mono-basic` (RG6 BASIC) | `$3862` |
| `ghost-trekker-sg6` (SG6 gaming) | `$376C` |
| `ghost-trekker-sg6-basic` (SG6 BASIC) | `$394A` |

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

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, viradas nas quatro direções, rastro do
caçador, lanterna, piloto automático seguindo o fantasma por
busca de caminho até cumprir a cota, metade da cota,
fantasma dourado, bônus, bater na parede perdendo vidas até
a derrota no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/ghost-trekker.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
