# Decision Maker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Ass and His
Purchaser"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Decision Maker**, de **P Bayliss**, de Willerby, Hull;
- type-in **ZX81 16K**, *Sinclair Programs*, **fevereiro de
  1984, p. 19** (no sumário da edição, a seção ZX-81 lista
  *Decision Maker* na p. 19; a descrição pública diz que, diante
  da compra de um computador novo, o programa analisa os prós e
  contras de várias máquinas de forma objetiva: opções, fatores,
  importância de cada fator e nota de cada opção, com resultado
  ponderado).

O slug `decision-maker` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-ass-and-his-purchaser/` foi
renomeada para `decision-maker/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte, listagem ou mapa foi copiado: a
mecânica foi recriada a partir do título e da descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

O utilitário vira jogo de decidir bem. Cada rodada mostra uma
compra (**computador** ou **carro**), **3 fatores com pesos** e
**4 opções** em cartões (dois em cima, dois embaixo), cada cartão
com a **nota da opção em cada fator** (por exemplo `3-5-5`).
Escolha a opção de **maior soma ponderada** (nota × peso de cada
fator, somados) antes de o tempo da rodada acabar. Nota maior é
sempre melhor — inclusive em preço, onde a nota alta significa
mais economia. Os fatores são abreviados no painel: computador =
PRE (preço/economia), VEL (velocidade) e MEM (memória); carro =
PRE (preço/economia), CNF (conforto) e CNS (consumo/economia).
Acerto vale 50 pontos + 1 por segundo restante.

- Confirmar a opção errada **tira 5 segundos**.
- O **tempo esgotado custa uma das 3 vidas**.
- **Cota: 8 ou 12 acertos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por segundo
  restante.
- Na **metade da cota** os pesos sobem e o tempo da rodada
  aperta.
- **A** no título muda o nível (fácil / normal / difícil — tempo
  da rodada de 45 / 30 / 20 segundos, pesos e notas maiores nos
  níveis altos); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** e **A/Z** movem o cursor entre os 4
  cartões, **M** confirma. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem o cursor e o botão de fogo
  confirma.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/decision-maker.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e a
fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `decision-maker.wav` / `decision-maker.cas` | `decision-maker-basic.wav` / `decision-maker-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `decision-maker-mono.wav` / `decision-maker-mono.cas` | `decision-maker-mono-basic.wav` / `decision-maker-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `decision-maker-sg6.wav` / `decision-maker-sg6.cas` | `decision-maker-sg6-basic.wav` / `decision-maker-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `decision-maker` (CG6 gaming) | `$2C10` |
| `decision-maker-basic` (CG6 BASIC) | `$2DEE` |
| `decision-maker-mono` (RG6 gaming) | `$2C37` |
| `decision-maker-mono-basic` (RG6 BASIC) | `$2E15` |
| `decision-maker-sg6` (SG6 gaming) | `$2CD6` |
| `decision-maker-sg6-basic` (SG6 BASIC) | `$2EB4` |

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

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, pesos e notas válidos, somas ponderadas conferindo
com a maior soma única, confirmar errado tirando 5 s, movimento
por O/P/A/Z entre os cartões, piloto automático escolhendo a
opção de maior soma até cumprir a cota, metade da cota, bônus,
derrota parado no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/decision-maker.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
