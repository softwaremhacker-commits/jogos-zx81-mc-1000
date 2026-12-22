# Catch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Horse and the
Mouse"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Catch**, de Scott Ford;
- type-in para **ZX81** (1K) em *ZX Computing*, **junho/julho
  de 1984**, **p. 39**, na seção 1K Corral ("Catch and
  Digger"; corpo da edição conferido: pôr a bola que cai no
  balde, com ventos cruzados aleatórios dificultando).

O slug `catch` estava livre no catálogo, no `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen e a fonte revista + edição + página; *Catcher*, *Catch a
Star* e *Catch 25* são outros jogos, já convertidos). A pasta
reservada `cogitado-horse-mouse/` foi renomeada para `catch/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você move o **balde** na fileira de baixo de uma grade de
**16×9**, sob bolas que caem empurradas pelo vento.

- **4 bolas** caem ao mesmo tempo, derivando conforme o
  **vento cruzado**, que muda de direção de tempos em tempos
  e aparece no placar (`<`, `-` ou `>`). Bola que pousa no
  balde vale **+50 pontos**; de vez em quando surge uma
  **bola dourada**, que vale **+150**. Bola que pousa no chão
  conta **queda**, e **3 quedas** custam uma das **3 vidas**.
- **M** (ou fogo) **sopra** e inverte o vento, com uma espera
  entre sopros.
- **Cota: 12 ou 20 bolas** (tecla **B** no título). Cumprir a
  cota dá bônus de 300 pontos, 100 por vida restante e 2 por
  segundo restante. Na **metade da cota** você ganha **uma
  vida extra** e as bolas caem mais depressa.
- Relógio por rodada conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e as bolas já pegas ficam. **H**
  mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: as 4 bolas simultâneas, a bola dourada,
o sopro que inverte o vento, as 3 quedas por vida, os pontos,
o relógio com 3 vidas, a vida extra e a aceleração na metade
da cota e a cota são acréscimos do molde sobre o type-in de 1K.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move o balde e **M** sopra o vento. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** movem o balde e o botão
  de fogo sopra o vento.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/catch.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `catch.wav` / `catch.cas` | `catch-basic.wav` / `catch-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `catch-mono.wav` / `catch-mono.cas` | `catch-mono-basic.wav` / `catch-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `catch-sg6.wav` / `catch-sg6.cas` | `catch-sg6-basic.wav` / `catch-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `catch` (CG6 gaming) | `$2EA6` |
| `catch-basic` (CG6 BASIC) | `$3084` |
| `catch-mono` (RG6 gaming) | `$2EC2` |
| `catch-mono-basic` (RG6 BASIC) | `$30A0` |
| `catch-sg6` (SG6 gaming) | `$2F4E` |
| `catch-sg6-basic` (SG6 BASIC) | `$312C` |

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

O smoke cobre título, A nível, B cota (12 e 20), H ajuda, Q
inerte no teclado, mover o balde com O/P sem sair do chão,
sopro invertendo o vento, bolas e vento registrados, tempo
por nível, piloto automático alinhando sob a bola mais baixa
até cumprir a cota, metade da cota, cena surgindo, bônus,
vidas se perdendo no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/catch.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.
