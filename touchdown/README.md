# Touchdown — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Birds and
the Beasts"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido. O primeiro
substituto cogitado, *Trip into the Future*, foi abandonado
porque outro conversor criou a pasta com esse slug na mesma
sequência 245; o substituto final é:

- **Touchdown**, de **Daniel Isaaman e Jenny Tyler**;
- type-in com versão para **ZX81** em *Computer Spacegames*
  (Usborne, **1982**), **p. 32** (instruções nas pp. 28–29: a
  nave de pouso de dois lugares aproxima-se rapidamente da
  superfície da Lua, a velocidade tem de ser quase zero ao
  tocar, e o jogador controla o empuxo com **A** para aumentar
  e **D** para diminuir, vendo o progresso na tela o tempo
  todo; o índice do livro lista "Touchdown: ZX81 version" na
  p. 32, separada das versões TRS-80, VIC 20, Spectrum, BBC e
  Apple).

O slug `touchdown` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen — `touch-down` também livre — e a fonte livro +
ano + página; os vários `*-lander`/`*-landing` e `moonlander`
são outros jogos). A pasta reservada
`the-birds-and-the-beasts/` foi renomeada para `touchdown/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

A nave desce em direção à Lua. Regule o **empuxo** para a
velocidade chegar **quase zero** ao tocar na **plataforma de
pouso** entre as rochas: rápido demais, ou fora da
plataforma, a nave bate.

- O empuxo vai de **0 a 9** e consome **combustível** (600 no
  início de cada descida); sem combustível, a nave cai livre.
  O painel mostra velocidade, altitude, empuxo e combustível.
- Pouso suave vale **100 pontos**, mais **5 por ponto de
  folga** abaixo do limite de velocidade e **1 por 20 de
  combustível** restante.
- Limite de velocidade ao tocar: 14 (fácil), 11 (normal) ou 9
  (difícil); a gravidade também aperta com o nível e o tempo
  por pouso é 90/75/60. Bater ou zerar o tempo custa uma das
  3 vidas.
- **Cota: 4 ou 6 pousos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** entra **vento lateral** que empurra a
  nave e o limite de velocidade aperta em 2.
- **A** no título muda o nível (fácil / normal / difícil);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: empuxo 0–9 com **A** sobe e **Z**
desce (no original **D** diminui o empuxo), **O/P** corrige a
posição lateral, **M**/fogo põe o empuxo no máximo,
gravidade por nível, combustível, plataforma de pouso entre
rochas, pontos por suavidade e combustível, tempo por pouso,
vento lateral e limite mais apertado na metade da cota e a
cota são acréscimos do molde sobre a descrição pública
(controlar o empuxo para tocar com velocidade quase zero).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A** aumenta o empuxo, **Z** diminui, **O/P**
  corrige a lateral e **M** põe o empuxo no máximo. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** aumenta e diminui o empuxo,
  **esquerda/direita** corrige a lateral e o botão de fogo põe
  o empuxo no máximo.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/touchdown.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `touchdown.wav` / `touchdown.cas` | `touchdown-basic.wav` / `touchdown-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `touchdown-mono.wav` / `touchdown-mono.cas` | `touchdown-mono-basic.wav` / `touchdown-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `touchdown-sg6.wav` / `touchdown-sg6.cas` | `touchdown-sg6-basic.wav` / `touchdown-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `touchdown` (CG6 gaming) | `$31B6` |
| `touchdown-basic` (CG6 BASIC) | `$3394` |
| `touchdown-mono` (RG6 gaming) | `$31D5` |
| `touchdown-mono-basic` (RG6 BASIC) | `$33B3` |
| `touchdown-sg6` (SG6 gaming) | `$32BE` |
| `touchdown-sg6-basic` (SG6 BASIC) | `$349C` |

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

- CG6: **92/92**
- RG6: **93/93** (checagem extra de preto sobre branco)
- SG6: **92/92**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, subir/descer o empuxo, corrigir a lateral,
empuxo máximo, piloto automático regulando o empuxo pela
velocidade desejada para a altitude (corrigindo o vento) até
cumprir a cota, metade da cota com vento, plataforma e chama
surgindo, bônus, ficar sem empuxo batendo e perdendo vidas
até a derrota no difícil, pausa com ESPAÇO/ENTER/R/T e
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
`src/touchdown.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
