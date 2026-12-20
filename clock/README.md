# Clock — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Wolf and the
Crane"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Clock**, de **Tony Abrahams**, de Camberley, Surrey;
- type-in **ZX81 16K** publicado na seção de iniciantes de
  *Sinclair Programs*, **janeiro de 1984, p. 15** (no sumário da
  edição, a seção de iniciantes ZX-81 lista *Clock* antes de
  *River Rescue* e *Hoppit*). A descrição pública diz que o
  programa é um relógio digital preciso a cerca de 30 segundos
  por hora, usando a variável de sistema FRAMES do ZX81.

O slug `clock` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen,
variantes de grafia e a fonte revista + edição + página). A pasta
reservada `the-wolf-and-the-crane/` foi renomeada para `clock/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O utilitário vira jogo de acertar as horas. O mostrador analógico
mostra os ponteiros de **hora** (grosso) e de **minuto** (fino,
passos de 5 minutos), com a marca do minuto pedido destacada e a
hora atual em digital embaixo (na versão SG6, sem o digital: a
hora pedida vai no placar). A **hora pedida** aparece no placar
(`A HH:MM`); gire os ponteiros até ela e confirme antes de o
tempo da rodada acabar. Acerto vale 50 pontos + 1 por segundo
restante.

- Confirmar a **hora errada tira 5 segundos** da rodada.
- O **tempo esgotado custa uma das 3 vidas**.
- **Cota: 8 ou 12 acertos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por segundo
  restante.
- Na **metade da cota** o relógio passa a andar sozinho (+5
  minutos a cada ~4 segundos) e o tempo da rodada aperta.
- **A** no título muda o nível (fácil / normal / difícil — tempo
  da rodada de 45 / 30 / 20 segundos); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** giram o ponteiro dos minutos, **A/Z** o
  das horas, **M** confirma. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita giram os minutos, cima/baixo
  as horas e o botão de fogo confirma.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/clock.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `clock.wav` / `clock.cas` | `clock-basic.wav` / `clock-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `clock-mono.wav` / `clock-mono.cas` | `clock-mono-basic.wav` / `clock-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `clock-sg6.wav` / `clock-sg6.cas` | `clock-sg6-basic.wav` / `clock-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `clock` (CG6 gaming) | `$29F2` |
| `clock-basic` (CG6 BASIC) | `$2BD0` |
| `clock-mono` (RG6 gaming) | `$2A14` |
| `clock-mono-basic` (RG6 BASIC) | `$2BF2` |
| `clock-sg6` (SG6 gaming) | `$2AAD` |
| `clock-sg6-basic` (SG6 BASIC) | `$2C8B` |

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

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, confirmação errada tirando 5 segundos, ajuste dos
ponteiros por O/P e A/Z, piloto automático acertando a hora
pedida até cumprir a cota, metade da cota, bônus, derrota por
tempos esgotados sucessivos no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive o
"baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/clock.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
