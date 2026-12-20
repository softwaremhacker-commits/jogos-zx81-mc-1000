# Matrix — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Rose and the
Amaranth"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Matrix**, de **T. J. Marrow** (Wirral, Merseyside);
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **junho de 1983**, **p. 40** (sumário da edição, na coluna
  ZX-81, e descrição no corpo conferidos; a descrição pública
  diz, em substância, que é um jogo de estratégia numa matriz
  de números: o jogador move o cursor na horizontal e o
  computador na vertical, coletando os valores mais altos e
  evitando dar ao computador acesso aos números altos; vence
  quem somar mais).

O slug `matrix` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-rose-and-the-amaranth/` foi renomeada para
`matrix/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Tabuleiro de **8×8** casas com números de **-5 a 12**, gerados
a cada partida. Na sua vez, mova o cursor **na fileira** e
pegue um número; o computador responde pegando um número **na
coluna** da casa que você pegou — e a sua próxima fileira é a
da casa que ele pegou. Some **mais que o computador** ao fim
da partida: cuidado para não abrir para ele uma coluna com um
número alto.

- Número pego soma o valor ao seu placar (negativo subtrai) e
  vale 10 pontos por unidade no placar geral.
- Vitória na partida: **300 pontos mais 10 por ponto de
  margem**. Empate repete a partida sem custo; derrota custa
  uma das **3 vidas**.
- **Cota: 1 ou 2 vitórias** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante.
- Nível (**A** no título) muda a força do computador e o
  relógio da partida: **fácil** — ele pega o menor da coluna,
  90 segundos; **normal** — pega o maior, 60 segundos;
  **difícil** — pesa também a sua melhor resposta na fileira,
  30 segundos. Tempo esgotado custa uma vida. Com **metade do
  tabuleiro pego** o relógio drena o dobro ("METADE TEMPO
  X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o tabuleiro 8×8 com valores de -5 a 12
gerados por partida, os três níveis de força do computador, o
relógio por partida com 3 vidas, a aceleração do relógio na
metade do tabuleiro, os pontos por vitória e a cota são
acréscimos do molde sobre a descrição pública (matriz de
números, jogador na horizontal, computador na vertical,
coletar os valores mais altos sem dar os altos ao computador).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move o cursor na fileira (pulando casas
  já pegas, com volta nas bordas) e **M** pega o número. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** movem o cursor e o botão
  de fogo pega o número.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/matrix.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `matrix.wav` / `matrix.cas` | `matrix-basic.wav` / `matrix-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `matrix-mono.wav` / `matrix-mono.cas` | `matrix-mono-basic.wav` / `matrix-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `matrix-sg6.wav` / `matrix-sg6.cas` | `matrix-sg6-basic.wav` / `matrix-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `matrix` (CG6 gaming) | `$2AC5` |
| `matrix-basic` (CG6 BASIC) | `$2CA3` |
| `matrix-mono` (RG6 gaming) | `$2AE5` |
| `matrix-mono-basic` (RG6 BASIC) | `$2CC3` |
| `matrix-sg6` (SG6 gaming) | `$2BC6` |
| `matrix-sg6-basic` (SG6 BASIC) | `$2DA4` |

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

- CG6: **86/86**
- RG6: **87/87** (checagem extra de preto sobre branco)
- SG6: **86/86**

O smoke cobre título, A nível, B cota (1 e 2), H ajuda, Q
inerte no teclado, mover o cursor com O/P, pegar número com M
e a resposta do computador na coluna, valores do tabuleiro,
casas pegas marcadas, tempo por nível, piloto automático
jogando pelo melhor saldo (valor menos a melhor resposta do
computador) até cumprir a cota, metade do tabuleiro, margem,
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
`src/matrix.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
