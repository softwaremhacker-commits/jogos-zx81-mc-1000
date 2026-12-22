# On Final — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 582 da frente ZX 81 - MC 1000. Você está na
aproximação final: a pista vem ao seu encontro, o vento
empurra o avião de lado e é preciso baixar o trem, segurar
a rampa e tocar no centro, devagar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Longbeachmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **On Final**, type-in **ZX81 em BASIC** de **Georges
  Bery**;
- revista ***The ZX Collection Magazine***, edição de
  **inverno de 1984**, página **92**;
- o corpo da edição foi conferido pela lista de type-ins
  ZX80/81 da *ZX Computing* (The Type Fantastic), que
  registra o programa como computador **81**, tipo jogo,
  linguagem BASIC — não é Spectrum nem ZX80. “On final” é o
  termo de aviação para o trecho final da aproximação de
  pouso, alinhado com a pista.

Anti-duplicado: slug `on-final`, título e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md` e
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados: Pelmanism (o corpo
da edição da *ZX Computing* de fevereiro/março de 1984,
p. 121, é Spectrum), Grand National e Yatzy (Spectrum),
Peg Solitaire (ZX80 na *ZX Computing* de outubro/novembro
de 1982), Pin the Tail, Ball and Bucket e Jaws (já
convertidos do *ZX81 Pocket Book*) e Three Dimensional
Cubes, Mini Bingo, Shootout, Weather Report, House Names,
Currency Converter e Auto-Lissajous (já convertidos). A
pasta reservada `cogitado-longbeachmen-apprentice-rat/` foi
renomeada para `on-final/` logo após confirmar o destino
livre, e as pastas das sequências 581/582 foram
reconferidas antes de finalizar, sem colisão de slug.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 pousos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **distância cai sozinha** e a **altitude também**: a
  altitude ideal é a metade da distância (`ALT IDEAL
  DIST/2`). **O/P** alinha o avião com o eixo da pista,
  **A** sobe perdendo velocidade, **Z** desce ganhando
  velocidade e **M** (ou fogo) baixa ou recolhe o **trem e
  os flaps** — com eles baixos, a velocidade tende a 70;
  recolhidos, tende a 110. No joystick 1, as direções e o
  fogo fazem o mesmo.
- O **vento** empurra de lado conforme o nível: fácil sem
  vento e distância 48, normal vento até 1 e distância 40,
  difícil vento até 2 e distância 32. A velocidade inicial
  é 110 e o desvio lateral inicial é sorteado.
- O pouso vale com **trem baixo**, **no centro** (tolerância
  lateral 2 no fácil, 1 nos outros), **altitude até 4** e
  **velocidade até 95**. Sem trem, fora da pista, rápido
  demais, passando da pista ou batendo no chão antes da
  hora custa uma vida. Cada trecho da aproximação vale 1
  ponto e o pouso vale 100 mais bônus de centro, altitude e
  velocidade.
- **Cota:** 4 pousos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as linhas de
  informação mostram distância/altitude (`DIST 28 ALT 13`)
  e velocidade/vento (`VEL71 VENTO0`), e a mensagem avisa
  `BAIXE O TREM!` ou `TREM BAIXO`.

## Adaptações declaradas

- Do original vêm o título, o tema da aproximação final e o
  formato type-in ZX81 em BASIC. A mecânica de distância que
  cai sozinha, altitude ideal igual a metade da distância,
  alinhamento O/P, rampa A/Z trocando altitude por
  velocidade, trem e flaps num só comando, vento por nível,
  tolerâncias de toque, pontos, cota de 4/6 pousos, vidas e
  bônus são acréscimos do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/on-final.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `on-final.wav` / `on-final.cas` | `on-final-basic.wav` / `on-final-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `on-final-mono.wav` / `on-final-mono.cas` | `on-final-mono-basic.wav` / `on-final-mono-basic.cas` |
| SG6 em blocos | `on-final-sg6.wav` / `on-final-sg6.cas` | `on-final-sg6-basic.wav` / `on-final-sg6-basic.cas` |

Na CG6, céu azul, pista e chão verdes, avião, nuvens,
luzes e textos amarelos, torre, biruta e textos de
informação vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `on-final` | `$31F4` |
| `on-final-basic` | `$33D2` |
| `on-final-mono` | `$3197` |
| `on-final-mono-basic` | `$3375` |
| `on-final-sg6` | `$3225` |
| `on-final-sg6-basic` | `$3403` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto de
  aproximação que baixa o trem, mantém a altitude perto de
  metade da distância e o desvio lateral perto de zero —
  fecha a cota de 4 pousos pelo teclado no fácil e pousa
  pelo joystick 1 no normal, além de trem baixa/recolhe, Q
  inerte, pausa, cota 6 e derrota por acidentes:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
