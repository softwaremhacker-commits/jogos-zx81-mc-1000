# Pigeon Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Crab and Her
Mother"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários/educacionais —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não convertido:

- **Pigeon Race**, de **Roy Kay**, de New Ferry, Wirral, Merseyside;
- type-in para o **ZX81 de 16K** publicado em *Sinclair Programs*,
  **julho/agosto de 1982, p. 38**.

Descrição pública da página da revista, em substância: uma corrida
com três pombos erráticos; o objetivo é começar com **£100** e
ganhar mais apostando no pombo vencedor de cada corrida, com uma
boa dose de sorte; os pombos partem da base da tela e o jogo acaba
quando um deles chega ao pombal correspondente no topo; o programa
precisa de 16K.

O slug `pigeon-race` estava livre no catálogo, no `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen,
e a fonte revista + edição + página). A pasta reservada
`the-crab-and-her-mother/` foi renomeada para `pigeon-race/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você começa com **100 libras**. Em cada corrida, escolha um dos
**três pombos** (raias da base da tela até os pombais numerados no
topo), ajuste a **aposta** de 10 em 10 libras e largue: os pombos
voam de forma errática — avançam, param, derivam de lado e às vezes
voltam um pouco — até um chegar ao pombal.

- **Acerto paga lucro de 2 para 1**; erro perde a aposta. Ficar com
  menos de 10 libras encerra o jogo.
- **Torcida (adaptação):** apertar o fogo durante a corrida dá um
  impulso ao seu pombo, até **15 torcidas** por corrida.
- **Cota: 400 ou 700 libras** (tecla **B** no título). Cumprir a
  cota dá bônus pelo que passar da cota e 50 pontos por corrida
  vencida.
- Na **metade da cota** os rivais voam mais rápido.
- **A** no título muda o nível (fácil / normal / difícil — no fácil
  o seu pombo é favorecido, no difícil os rivais); **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** escolhem o pombo e mudam a aposta, **M**
  confirma, larga e torce. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita escolhem e apostam, o botão de
  fogo confirma, larga e torce.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/pigeon-race.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `pigeon-race.wav` / `pigeon-race.cas` | `pigeon-race-basic.wav` / `pigeon-race-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `pigeon-race-mono.wav` / `pigeon-race-mono.cas` | `pigeon-race-mono-basic.wav` / `pigeon-race-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `pigeon-race-sg6.wav` / `pigeon-race-sg6.cas` | `pigeon-race-sg6-basic.wav` / `pigeon-race-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `pigeon-race` (CG6 gaming) | `$28C1` |
| `pigeon-race-basic` (CG6 BASIC) | `$2A9F` |
| `pigeon-race-mono` (RG6 gaming) | `$28D4` |
| `pigeon-race-mono-basic` (RG6 BASIC) | `$2AB2` |
| `pigeon-race-sg6` (SG6 gaming) | `$296C` |
| `pigeon-race-sg6-basic` (SG6 BASIC) | `$2B4A` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **74/74**
- RG6: **75/75** (checagem extra de preto sobre branco)
- SG6: **74/74**

O smoke cobre título, A nível, B cota (400 e 700), H ajuda, Q inerte
no teclado, escolha do pombo com O/P, ajuste da aposta, piloto
automático apostando e torcendo até cumprir a cota, metade da cota,
bônus, quebra no difícil sem torcer, torcida, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive o
"baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/pigeon-race.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.
