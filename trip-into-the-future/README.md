# Trip into the Future — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Ass and the
Mule"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Trip into the Future**, de **Daniel Isaaman e Jenny
  Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **pp. 20–21** (sumário e texto da
  página conferidos; o texto diz: nave perto da velocidade
  da luz, o tempo passa mais devagar dentro da nave, o
  computador diz quantos anos devem passar na Terra e o
  jogador escolhe a distância em anos-luz e a velocidade
  como fração da velocidade da luz, sem viajar longe demais
  devagar e morrer de velhice no caminho).

O slug `trip-into-the-future` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e a fonte livro + ano + página).
A pasta reservada `the-ass-and-the-mule/` foi renomeada para
`trip-into-the-future/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O computador sorteia quantos **anos devem passar na Terra**
até o seu retorno. Ajuste a **velocidade** da nave (0,50 a
0,99 da velocidade da luz) e a **distância** da viagem (10 a
200 anos-luz) e lance: na ida e volta, os anos na Terra são
**2 × distância ÷ velocidade**, e dentro da nave o tempo
passa mais devagar pelo fator relativista. Voltar dentro da
**tolerância** do alvo cumpre a viagem; errar gasta uma
tentativa, com a dica **CEDO DEMAIS** ou **TARDE DEMAIS**;
envelhecer além do **limite da nave** mata o piloto.

- Viagem cumprida vale **100 pontos** mais **10 por ano de
  folga** dentro da tolerância.
- Tentativas por viagem: **6** (fácil), **5** (normal) ou
  **4** (difícil); esgotá-las ou morrer de velhice custa uma
  das 3 vidas.
- **Cota: 4 ou 6 viagens** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 10 por
  tentativa restante.
- Na **metade da cota** o alvo de anos fica maior.
- **A** no título muda o nível (fácil / normal / difícil —
  alvo maior, tolerância menor e limite da nave menor);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: ida e volta com as fórmulas acima,
ajuste de velocidade e distância por linhas com painel,
tolerância e limite de anos na nave por nível, tentativas
por viagem com dica cedo/tarde, pontos por precisão, alvo
maior na metade da cota e a cota são acréscimos do molde
sobre a descrição pública (escolher distância e velocidade
para voltar no ano certo sem morrer de velhice).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** escolhe a linha (velocidade ou
  distância), **O/P** ajusta o valor e **M** lança a nave.
  A tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **cima/baixo** escolhe a linha,
  **esquerda/direita** ajusta o valor e o botão de fogo
  lança a nave.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/trip-into-the-future.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `trip-into-the-future.wav` / `trip-into-the-future.cas` | `trip-into-the-future-basic.wav` / `trip-into-the-future-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `trip-into-the-future-mono.wav` / `trip-into-the-future-mono.cas` | `trip-into-the-future-mono-basic.wav` / `trip-into-the-future-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `trip-into-the-future-sg6.wav` / `trip-into-the-future-sg6.cas` | `trip-into-the-future-sg6-basic.wav` / `trip-into-the-future-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `trip-into-the-future` (CG6 gaming) | `$2F74` |
| `trip-into-the-future-basic` (CG6 BASIC) | `$3152` |
| `trip-into-the-future-mono` (RG6 gaming) | `$2F96` |
| `trip-into-the-future-mono-basic` (RG6 BASIC) | `$3174` |
| `trip-into-the-future-sg6` (SG6 gaming) | `$307C` |
| `trip-into-the-future-sg6-basic` (SG6 BASIC) | `$325A` |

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
inerte no teclado, escolher linha, ajustar velocidade e
distância, lançamento com anos na Terra e na nave conferidos,
piloto automático calculando velocidade e distância pelo
alvo até cumprir a cota, metade da cota, Terra e planeta
surgindo, bônus, morte de velhice no difícil até a derrota,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick
1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/trip-into-the-future.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
