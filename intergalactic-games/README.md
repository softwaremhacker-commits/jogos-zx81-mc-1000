# Intergalactic Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"Zeus and the
Tortoise"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Intergalactic Games**, de **Daniel Isaaman e Jenny
  Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 6** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `intergalactic-games` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e a fonte livro + ano + página). A
pasta reservada `zeus-and-the-tortoise/` foi renomeada para
`intergalactic-games/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Trabalhando para a TV, lance o **satélite** no **anel
orbital** escolhendo o **ângulo** e a **velocidade** certos
para transmitir os Jogos Intergalácticos.

- Os **pontos** mostram a trajetória prevista: ajuste até
  eles passarem pelo anel e lance. A gravidade curva o voo,
  e a velocidade muda quanto ela age.
- Acertar o anel vale **150 pontos** e repõe **10 de tempo**;
  acertar o **centro** do anel vale **+50**.
- Passar do anel, bater no solo, sair pelo topo ou zerar o
  tempo custa uma das 3 vidas (o tempo repõe 30 ao zerar).
- **Cota: 4 ou 6 satélites** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** entram o **vento de deriva** (mostrado
  no placar como W-1/W+1, já incluído nos pontos) e um
  **asteroide** no caminho.
- **A** no título muda o nível (fácil / normal / difícil —
  anel mais tolerante ou mais estreito, voo mais rápido e
  menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: anel orbital em altura variável,
pontos de trajetória prevista, ângulo 1–12 e velocidade 1–5
ajustáveis, gravidade no voo, centro do anel +50, sucesso
+150 com reposição de tempo, vento e asteroide na metade da
cota e a própria cota são acréscimos do molde sobre a
descrição pública (lançar um satélite escolhendo o ângulo e a
velocidade certos para transmitir os Jogos).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** ajusta o ângulo, **O/P** a velocidade
  e **M** lança. A tecla **Q** é inerte no teclado, porque é
  o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** ajusta o ângulo,
  **esquerda/direita** a velocidade e o botão de fogo lança.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/intergalactic-games.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `intergalactic-games.wav` / `intergalactic-games.cas` | `intergalactic-games-basic.wav` / `intergalactic-games-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `intergalactic-games-mono.wav` / `intergalactic-games-mono.cas` | `intergalactic-games-mono-basic.wav` / `intergalactic-games-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `intergalactic-games-sg6.wav` / `intergalactic-games-sg6.cas` | `intergalactic-games-sg6-basic.wav` / `intergalactic-games-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `intergalactic-games` (CG6 gaming) | `$33ED` |
| `intergalactic-games-basic` (CG6 BASIC) | `$35CB` |
| `intergalactic-games-mono` (RG6 gaming) | `$340C` |
| `intergalactic-games-mono-basic` (RG6 BASIC) | `$35EA` |
| `intergalactic-games-sg6` (SG6 gaming) | `$34EF` |
| `intergalactic-games-sg6-basic` (SG6 BASIC) | `$36CD` |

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

- CG6: **90/90**
- RG6: **91/91** (checagem extra de preto sobre branco)
- SG6: **90/90**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, ajustar ângulo e velocidade, piloto
automático resolvendo ângulo/velocidade de cada anel (lendo
alvo, vento e asteroide da memória) até cumprir a cota,
metade da cota com vento e asteroide, sinal/centro, bônus,
lançamento raso batendo no solo perdendo vidas até a derrota
no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa
pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/intergalactic-games.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
