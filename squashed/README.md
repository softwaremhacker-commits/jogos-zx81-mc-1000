# Squashed — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Hare and the
Fox"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Squashed**, type-in **ZX81 expandido** de *Sinclair
  Programs*, **setembro/outubro de 1982, p. 17** (autor não
  localizado nas fontes consultadas; descrição pública da
  revista: versão do Break Out numa quadra de squash cheia de
  garrafas de leite, com uma bola de aço maciço; quebre as
  garrafas movendo a raquete com S e Z; placar corrido e o jogo
  acaba ao destruir todos os alvos ou perder as três bolas).

O slug `squashed` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página; *Squash*, de outra edição, é outro jogo já convertido).
A pasta reservada `the-hare-and-the-fox/` foi renomeada para
`squashed/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

A **raquete** fica à direita da quadra e a **bola de aço**
rebate nas paredes e na raquete, quebrando as **36 garrafas de
leite** em quatro colunas à esquerda. Garrafa quebrada vale
**100 pontos**; as 4 **douradas** valem **+50** extras. O trecho
da raquete que rebate a bola define o ângulo da volta.

- Bola que **passa pela raquete** custa uma das 3 bolas.
- O **relógio por bola** (90 / 75 / 60 segundos conforme o
  nível) esgotado também custa a bola.
- **Cota: 18 ou 27 garrafas** (tecla **B** no título), no lugar
  de destruir todas. Cumprir a cota dá bônus de 100 pontos por
  bola restante e 2 por segundo restante.
- Na **metade da cota** a bola acelera.
- **A** no título muda o nível (fácil / normal / difícil — bola
  mais rápida e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: a raquete sobe e desce com A/Z (no
original, S/Z); cota 18/27 no lugar de destruir todas as
garrafas; garrafas douradas, relógio por bola e ângulo pelo
trecho da raquete; **M** lança a bola antes da saída automática.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** cima/baixo, **M** lança a bola. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** cima/baixo movem a raquete e o botão de fogo
  lança a bola.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/squashed.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `squashed.wav` / `squashed.cas` | `squashed-basic.wav` / `squashed-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `squashed-mono.wav` / `squashed-mono.cas` | `squashed-mono-basic.wav` / `squashed-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `squashed-sg6.wav` / `squashed-sg6.cas` | `squashed-sg6-basic.wav` / `squashed-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `squashed` (CG6 gaming) | `$2B8C` |
| `squashed-basic` (CG6 BASIC) | `$2D6A` |
| `squashed-mono` (RG6 gaming) | `$2BAD` |
| `squashed-mono-basic` (RG6 BASIC) | `$2D8B` |
| `squashed-sg6` (SG6 gaming) | `$2C99` |
| `squashed-sg6-basic` (SG6 BASIC) | `$2E77` |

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

- CG6: **84/84**
- RG6: **85/85** (checagem extra de preto sobre branco)
- SG6: **84/84**

O smoke cobre título, A nível, B cota (18 e 27), H ajuda, Q
inerte no teclado, movimento por A/Z (O/P não movem a raquete),
36 garrafas com 4 douradas, piloto automático prevendo a
fileira de chegada da bola e alternando o trecho do rebote até
cumprir a cota, metade da cota, bônus, derrota parado no
difícil (bolas perdidas e tempo), pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/squashed.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
