# Park Avenue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fox and the
Bust"** (fábula de Esopo/La Fontaine — a raposa e o busto).
Nas buscas não foi confirmada nenhuma edição ZX81/TS1000
desse título — só a fábula e materiais literários —, por
isso ele foi substituído, conforme a regra da frente, por
um type-in ZX81 confirmado ainda não convertido:

- **Park Avenue**, type-in **ZX81** em *Sinclair Programs*,
  **setembro de 1984, p. 24** (seção ZX-81 do índice da
  edição; lista ZX80/81 do Type Fantastic; autor não
  localizado nas buscas).

Os slugs `park-avenue` e `parkavenue` estavam livres no
catálogo, no `repo/` e em todas as pastas `sequencia-*/`
(conferido antes de fixar, com e sem hífen, variantes de
grafia e a fonte revista + edição + página). A pasta
reservada `the-fox-and-the-bust/` foi renomeada para
`park-avenue/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte, listagem ou mapa foi copiado: a
mecânica foi recriada a partir do título público, com as
adaptações declaradas abaixo.

## Como jogar

Você é o manobrista da avenida. O **carro pedido** aparece
na mensagem (Fusca, Kombi, Opala, Chevete, Brasília,
Variant, Corcel, Galaxie, Landau); pegue o carro e leve-o
à **vaga**, à esquerda, antes de o tempo da rodada acabar.
Entrega vale 100 pontos + 1 por segundo restante.

- O **fiscal de trânsito** persegue você: contato multa e
  custa uma das 3 vidas — salvo se você tiver a **moeda do
  parquímetro**, que ele aceita e fica atordoado
  (+25 pontos).
- **M** (ou fogo) é a **buzina**: espanta o fiscal se ele
  estiver na mesma fileira ou coluna, a até 3 casas
  (+10 pontos).
- **Óleo na pista** tira 3 segundos e atrasa o passo.
- **Carros estacionados** bloqueiam o caminho; cones
  decoram a avenida.
- O **tempo esgotado custa uma vida**.
- **Cota: 6 ou 9 carros** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante.
- Na **metade da cota** o fiscal acelera.
- **A** no título muda o nível (fácil / normal / difícil —
  tempo da rodada de 60 / 45 / 30 segundos e fiscal mais
  rápido); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** buzina. A tecla **Q** é inerte no teclado, porque é
  o "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo buzina.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/park-avenue.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`):
6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `park-avenue.wav` / `park-avenue.cas` | `park-avenue-basic.wav` / `park-avenue-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `park-avenue-mono.wav` / `park-avenue-mono.cas` | `park-avenue-mono-basic.wav` / `park-avenue-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `park-avenue-sg6.wav` / `park-avenue-sg6.cas` | `park-avenue-sg6-basic.wav` / `park-avenue-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do
projeto Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`,
que confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `park-avenue` (CG6 gaming) | `$33F3` |
| `park-avenue-basic` (CG6 BASIC) | `$35D1` |
| `park-avenue-mono` (RG6 gaming) | `$3416` |
| `park-avenue-mono-basic` (RG6 BASIC) | `$35F4` |
| `park-avenue-sg6` (SG6 gaming) | `$3507` |
| `park-avenue-sg6-basic` (SG6 BASIC) | `$36E5` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (6 e 9), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, buzina longe sem
contar, pegar a moeda, pisar no óleo, piloto automático
pegando o carro e entregando na vaga até cumprir a cota
(desviando do fiscal e buzinando alinhado), metade da
cota, bônus, derrota parado no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/park-avenue.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
