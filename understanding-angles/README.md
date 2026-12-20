# Understanding Angles — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fowler and the
Viper"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Understanding Angles** (autor não localizado no OCR do
  índice/descrição);
- type-in para **ZX81** em *Sinclair Programs*, **junho de
  1984, p. 55** (a descrição pública o apresenta como programa
  educacional infantil de ângulos e pontos da bússola, em
  quatro categorias: desenhar ângulos, adivinhar o tamanho de
  um ângulo e pontos da bússola).

O slug `understanding-angles` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen, variantes de grafia e a fonte revista +
edição + página). A pasta reservada
`the-fowler-and-the-viper/` foi renomeada para
`understanding-angles/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **transferidor** pede um **ângulo de 0 a 180 graus** (múltiplo
de 15, mostrado no placar e na mensagem). Mova a **ponta do
raio** pelo semicírculo e confirme: a direção certa vale **100
pontos** e repõe **5 de tempo**; errar por **15 graus** vale
**25**, mas troca o pedido. Erro maior custa **5 de tempo** e a
mensagem diz se o ângulo certo é **maior** ou **menor**. A cada
cinco pedidos, um é **ponto da bússola** (0, 90 ou 180 graus) e
vale **+50** extras.

- O **tempo** (90 / 75 / 60 conforme o nível) esgotado custa
  uma das 3 vidas.
- **Cota: 8 ou 12 ângulos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por unidade
  de tempo restante.
- Na **metade da cota** o relógio anda mais depressa.
- **A** no título muda o nível (fácil / normal / difícil —
  menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: as quatro categorias do original viram
um único modo de apontar o ângulo pedido no transferidor;
pontos da bússola como bônus, cota, vidas, tempo e a dica
maior/menor são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** confirma. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem a ponta e o botão de fogo
  confirma.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/understanding-angles.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e
12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `understanding-angles.wav` / `understanding-angles.cas` | `understanding-angles-basic.wav` / `understanding-angles-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `understanding-angles-mono.wav` / `understanding-angles-mono.cas` | `understanding-angles-mono-basic.wav` / `understanding-angles-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `understanding-angles-sg6.wav` / `understanding-angles-sg6.cas` | `understanding-angles-sg6-basic.wav` / `understanding-angles-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `understanding-angles` (CG6 gaming) | `$2F58` |
| `understanding-angles-basic` (CG6 BASIC) | `$3136` |
| `understanding-angles-mono` (RG6 gaming) | `$2F77` |
| `understanding-angles-mono-basic` (RG6 BASIC) | `$3155` |
| `understanding-angles-sg6` (SG6 gaming) | `$305D` |
| `understanding-angles-sg6-basic` (SG6 BASIC) | `$323B` |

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

- CG6: **85/85**
- RG6: **86/86** (checagem extra de preto sobre branco)
- SG6: **85/85**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, confirmação contada,
piloto automático levando a ponta à direção pedida até cumprir
a cota, metade da cota, bônus, derrota parado no difícil (tempo
esgotado), pausa com ESPAÇO/ENTER/R/T e partida completa pelo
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
`src/understanding-angles.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
