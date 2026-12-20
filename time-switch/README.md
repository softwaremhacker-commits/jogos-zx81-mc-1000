# Time Switch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fox and the
Woodcutter"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Time Switch**, de **Keith Bevan**, de Stevenage, Herts
  (14 anos);
- type-in **ZX81 16K**, *Program of the Month* de *Sinclair
  Programs*, **fevereiro de 1984, pp. 34–36** (no sumário da
  edição, a seção ZX-81 lista *Time Switch* na p. 34; a
  introdução da revista chama o jogo de *Timeslide* e descreve:
  a máquina do tempo cai no passado e é preciso consertar a nave
  coletando os objetos úteis pelo caminho).

Os slugs `time-switch` e `timeslide` estavam livres no catálogo,
no `repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia e a fonte
revista + edição + página). A pasta reservada
`the-fox-and-the-woodcutter/` foi renomeada para `time-switch/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte, listagem ou mapa foi copiado: a
mecânica foi recriada a partir do título e da descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

A aventura de texto vira coleta em tempo real numa clareira. A
**peça pedida** aparece na mensagem (bateria, plugue, chave,
lanterna, corda, manuscrito, anel, escada, pedra); pegue a peça
e leve-a à **máquina do tempo**, à esquerda, antes de o tempo da
rodada acabar. Entrega vale 100 pontos + 1 por segundo restante.

- O **cão de guarda** persegue você: contato custa uma das
  3 vidas — salvo se você tiver o **osso**, que ele come e fica
  atordoado (+25 pontos).
- **M** (ou fogo) **espanta o cão** se ele estiver na mesma
  fileira ou coluna, a até 3 casas (+10 pontos).
- **Pântano** tira 3 segundos e atrasa o passo.
- O **tempo esgotado custa uma vida**.
- **Cota: 6 ou 9 peças** (tecla **B** no título). Cumprir a cota
  dá bônus de 100 pontos por vida restante e 2 por segundo
  restante.
- Na **metade da cota** o cão acelera.
- **A** no título muda o nível (fácil / normal / difícil — tempo
  da rodada de 60 / 45 / 30 segundos e cão mais rápido);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** espanta o cão. A tecla **Q** é inerte no teclado, porque
  é o "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo espanta o cão.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/time-switch.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `time-switch.wav` / `time-switch.cas` | `time-switch-basic.wav` / `time-switch-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `time-switch-mono.wav` / `time-switch-mono.cas` | `time-switch-mono-basic.wav` / `time-switch-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `time-switch-sg6.wav` / `time-switch-sg6.cas` | `time-switch-sg6-basic.wav` / `time-switch-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `time-switch` (CG6 gaming) | `$3396` |
| `time-switch-basic` (CG6 BASIC) | `$3574` |
| `time-switch-mono` (RG6 gaming) | `$33BA` |
| `time-switch-mono-basic` (RG6 BASIC) | `$3598` |
| `time-switch-sg6` (SG6 gaming) | `$34AA` |
| `time-switch-sg6-basic` (SG6 BASIC) | `$3688` |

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

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (6 e 9), H ajuda, Q inerte
no teclado, movimento por O/P/A/Z, espanto longe sem contar,
pegar o osso, pisar no pântano, piloto automático pegando a peça
e entregando na máquina até cumprir a cota (desviando do cão e
espantando-o alinhado), metade da cota, bônus, derrota parado no
difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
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
`src/time-switch.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
