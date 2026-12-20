# Alphabet Chart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Eagle and the
Beetle"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não
convertido. (*Decision Maker*, da mesma edição da revista, foi
cogitado antes e abandonado: outro conversor da sequência 235
já ocupava esse slug.)

- **Alphabet Chart**, de **Philip Taylor**, de Rowlands Castle,
  Hampshire;
- type-in **ZX81 1K** publicado na seção Beginners de *Sinclair
  Programs*, **fevereiro de 1984, p. 17**. A descrição pública
  diz que o programa pode ser útil para quem estuda línguas ou
  quebra códigos: digita-se um texto sem pontuação nem números
  e o computador desenha o gráfico de barras da frequência das
  letras.

O slug `alphabet-chart` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes de grafia e a fonte revista + edição +
página; *Alphabet Invaders* e *Alphabet Game*, já convertidos,
são títulos distintos). A pasta reservada
`the-eagle-and-the-beetle/` foi renomeada para
`alphabet-chart/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O utilitário vira jogo de ler o gráfico. Cada rodada mostra uma
**frase** e o **gráfico de barras A–Z** da frequência das letras
nela (barra alta = letra frequente). A pergunta gira entre
quatro tipos: **letra que mais aparece**, **quantas vezes uma
letra aparece**, **letra que menos aparece** (entre as
presentes na frase) e **quantas letras distintas** há. Embaixo,
4 cartões com letras ou números: escolha a resposta certa antes
de o tempo da rodada acabar. Acerto vale 50 pontos + 1 por
segundo restante, e o cartão certo fica destacado no fim da
rodada.

- Confirmar o **cartão errado tira 5 segundos** da rodada.
- O **tempo esgotado custa uma das 3 vidas**.
- **Cota: 8 ou 12 acertos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por segundo
  restante.
- Na **metade da cota** os rótulos A–Z do gráfico somem e o
  tempo da rodada aperta.
- **A** no título muda o nível (fácil / normal / difícil — tempo
  da rodada de 45 / 30 / 20 segundos); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** e **A/Z** movem o cursor entre os 4
  cartões, **M** confirma. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem o cursor entre os cartões e o
  botão de fogo confirma.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/alphabet-chart.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e a
fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `alphabet-chart.wav` / `alphabet-chart.cas` | `alphabet-chart-basic.wav` / `alphabet-chart-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `alphabet-chart-mono.wav` / `alphabet-chart-mono.cas` | `alphabet-chart-mono-basic.wav` / `alphabet-chart-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `alphabet-chart-sg6.wav` / `alphabet-chart-sg6.cas` | `alphabet-chart-sg6-basic.wav` / `alphabet-chart-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `alphabet-chart` (CG6 gaming) | `$3193` |
| `alphabet-chart-basic` (CG6 BASIC) | `$3371` |
| `alphabet-chart-mono` (RG6 gaming) | `$31B5` |
| `alphabet-chart-mono-basic` (RG6 BASIC) | `$3393` |
| `alphabet-chart-sg6` (SG6 gaming) | `$3292` |
| `alphabet-chart-sg6-basic` (SG6 BASIC) | `$3470` |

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

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, frase/pergunta/frequências e resposta
conferidas contra o gráfico, cartão certo e cartões distintos,
confirmação errada tirando 5 segundos, cursor entre os cartões
por O/P e A/Z, piloto automático escolhendo o cartão certo até
cumprir a cota, metade da cota, bônus, derrota por tempos
esgotados sucessivos no difícil, pausa com ESPAÇO/ENTER/R/T e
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
`src/alphabet-chart.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
