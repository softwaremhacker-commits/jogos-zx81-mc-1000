# Martian Dome — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Man and the
Serpent"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado ainda não
convertido. (Candidato descartado da mesma edição: *Ten Pin
Bowling*, por já existir *Tenpin Bowling* convertido; *Martian
Knock Out* e *Martian Cricket* são outros jogos já convertidos.)

- **Martian Dome**, de **Colin Walsham**, de Leigh on Sea, Essex;
- type-in **ZX81 16K** da seção ZX-81 de *Sinclair Programs*,
  **novembro de 1984, p. 48** (descrição pública da revista:
  você é o primeiro-ministro da independente Cúpula Nove em
  Marte; o tesouro precisa pagar comida e oxigênio de toda a
  população e os reparos dos danos causados à cúpula pelas
  tempestades de meteoros, e a única maneira de ganhar dinheiro
  é vender as esculturas da cúpula às outras cúpulas — mas fazer
  esculturas gasta oxigênio).

O slug `martian-dome` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-man-and-the-serpent/` foi
renomeada para `martian-dome/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você governa a **Cúpula Nove** ano a ano. O placar mostra os
pontos, os anos cumpridos e quantos faltam para a cota; a
segunda linha mostra o **caixa (D)**, a **comida (C)** e o
**oxigênio (O)**, e as barras sob a cúpula mostram os estoques.
Mova o cursor entre as cinco **estações** e acione a escolhida:

1. **Comprar comida** — lote de 25 pelo preço do ano;
2. **Comprar oxigênio** — lote de 25 pelo preço do ano;
3. **Escultura** — vende uma escultura (no máximo 3 por ano),
   mas cada uma gasta **8 de oxigênio** para ser feita;
4. **Reparar a cúpula** — +25 de integridade pelo preço do ano;
5. **Fechar o ano** — a população consome comida e oxigênio
   iguais ao seu tamanho, um **meteoro** danifica a cúpula, a
   população cresce e os preços sobem.

- Fechar o ano com **comida ou oxigênio negativos, ou a cúpula
  quebrada**, custa uma das **3 vidas** e traz ajuda de
  emergência (estoques e caixa reforçados), mas o ano não conta.
- **Cota: 8 ou 12 anos** (tecla **B** no título). Cumprir a cota
  dá bônus de 100 pontos por vida restante, um quinto do caixa
  e a soma dos estoques e da cúpula. Ano fechado vale 100
  pontos e escultura vendida, 25.
- Na **metade da cota** os meteoros ficam mais fortes e a
  população cresce mais rápido.
- **A** no título muda o nível (fácil / normal / difícil —
  caixa inicial de 900 / 750 / 600, população e preços maiores
  e meteoros mais fortes); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: as decisões anuais do original viram as
cinco estações acionadas com o botão; lotes de 25, limite de 3
esculturas por ano gastando 8 de oxigênio cada, preços e
população subindo a cada ano, dano de meteoro no fechamento,
vidas com ajuda de emergência e cota são o molde da frente
aplicado à descrição pública.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** estação anterior/seguinte, **A/Z** também
  trocam de estação, **M** usa a estação. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções trocam de estação e o botão de fogo
  usa a estação.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/martian-dome.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `martian-dome.wav` / `martian-dome.cas` | `martian-dome-basic.wav` / `martian-dome-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `martian-dome-mono.wav` / `martian-dome-mono.cas` | `martian-dome-mono-basic.wav` / `martian-dome-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `martian-dome-sg6.wav` / `martian-dome-sg6.cas` | `martian-dome-sg6-basic.wav` / `martian-dome-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `martian-dome` (CG6 gaming) | `$328A` |
| `martian-dome-basic` (CG6 BASIC) | `$3468` |
| `martian-dome-mono` (RG6 gaming) | `$32AE` |
| `martian-dome-mono-basic` (RG6 BASIC) | `$348C` |
| `martian-dome-sg6` (SG6 gaming) | `$3390` |
| `martian-dome-sg6-basic` (SG6 BASIC) | `$356E` |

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

- CG6: **90/90**
- RG6: **91/91** (checagem extra de preto sobre branco)
- SG6: **90/90**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, troca de estação por O/P/A/Z, compra de
comida contada, piloto automático fazendo esculturas, comprando
comida e oxigênio, reparando e fechando anos até cumprir a
cota, metade da cota, bônus, derrota fechando anos sem comprar
no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/martian-dome.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
