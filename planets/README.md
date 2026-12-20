# Planets — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Cock and the
Jewel"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Planets**, de **K. F. Williams** (New South Wales,
  Austrália);
- type-in/rotina educacional para **ZX81 16K** em *Sinclair
  Programs*, **janeiro/fevereiro de 1983**, **p. 10** (texto da
  edição conferido; a descrição pública diz, em substância,
  que apesar do título não é um jogo de invasores: é uma
  rotina educacional que apresenta uma descrição
  semieducacional de cada planeta, seguida de uma apresentação
  gráfica animada de sua órbita, indicada para estudantes e
  professores de ciências).

O slug `planets` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página;
`planet-defender`, `planet-destroyer`, `planet-of-death`,
`planet-raider` e `planetoids` são outros jogos). A pasta
reservada `the-cock-and-the-jewel/` foi renomeada para
`planets/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com dados
astronômicos de domínio público resumidos e as adaptações
declaradas abaixo.

## Como jogar

Cada cartão mostra os dados de um dos **9 planetas** do
sistema solar clássico (de Mercúrio a Plutão): a **ordem** a
partir do Sol, a **distância** em UA, o **número de luas**
(`L`) e o **período orbital** (`ORB`), com a cena do Sol, da
órbita e do planeta na posição correspondente. Abaixo vêm
**4 nomes candidatos** — mova o cursor e confirme o planeta
certo antes de o tempo acabar.

- Acerto vale **+100 pontos** mais o tempo restante do
  cartão.
- Erro ou tempo esgotado custa uma das **3 vidas** e revela o
  nome certo ("ERA ...").
- **Cota: 6 ou 10 acertos** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** a ordem some do cartão ("ORDEM ?") e
  o tempo por cartão cai.
- Tempo por cartão: 40/30/20 conforme o nível (fácil /
  normal / difícil), menos 10 na metade da cota. **A** no
  título muda o nível; **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a rotina educacional original vira
jogo de identificação — cartão de dados com ordem, distância,
luas e período orbital, cena do Sol com órbita e planeta, 4
nomes candidatos com cursor e confirmação, pontos por acerto
mais o tempo, erro/tempo custando vida e revelando o nome,
ordem oculta e menos tempo na metade da cota e a cota são
acréscimos do molde sobre a descrição pública (descrição de
cada planeta seguida da apresentação gráfica de sua órbita).
Os valores de distância, período e luas são os clássicos
resumidos (luas conhecidas à época: Júpiter 16, Saturno 17,
Urano 5).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** move o cursor entre os 4
  nomes e **M** confirma a resposta. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita/cima/baixo** move o
  cursor e o botão de fogo confirma a resposta.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/planets.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `planets.wav` / `planets.cas` | `planets-basic.wav` / `planets-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `planets-mono.wav` / `planets-mono.cas` | `planets-mono-basic.wav` / `planets-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `planets-sg6.wav` / `planets-sg6.cas` | `planets-sg6-basic.wav` / `planets-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `planets` (CG6 gaming) | `$2D8F` |
| `planets-basic` (CG6 BASIC) | `$2F6D` |
| `planets-mono` (RG6 gaming) | `$2DAF` |
| `planets-mono-basic` (RG6 BASIC) | `$2F8D` |
| `planets-sg6` (SG6 gaming) | `$2E28` |
| `planets-sg6-basic` (SG6 BASIC) | `$3006` |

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

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, mover o cursor com O/P e A/Z, cartão com
planeta válido e 4 opções distintas contendo a certa, piloto
automático identificando os planetas até cumprir a cota,
metade da cota, cena do Sol/órbita surgindo, bônus, errar de
propósito até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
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
`src/planets.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
