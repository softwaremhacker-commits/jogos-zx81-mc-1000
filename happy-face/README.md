# Happy Face — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 296 da frente ZX 81 - MC 1000. Um rosto sorridente
no palco: os olhos olham para um lado, depois um deles pisca
— responda a direção certa antes que o tempo da pergunta
acabe, sem perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Thirsty Pigeon"**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Happy Face**, de **Martin Bushell**, de Wokingham,
  Berkshire, em ***Sinclair Programs***, **julho/agosto de
  1982**, p. **34**. Sumário e corpo da edição foram
  conferidos: no corpo, dois olhos aparecem, olham em volta,
  surgem o nariz e a boca sorrindo e o olho esquerdo pisca
  sem parar — listagem ZX81, com gráficos deslocados do
  teclado do ZX81.

Anti-duplicado: slug `happy-face`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres
(`happy-letters` é outro jogo). Da mesma edição, dois
candidatos foram descartados pelo corpo da revista: o
"Fire Brigade" do sumário é o **Fire Escape** do corpo, já
convertido, e **Cover the Box** (p. 42) é o Shut the Box já
convertido. A pasta reservada `the-thirsty-pigeon/` foi
renomeada para `happy-face/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 16 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- As perguntas **alternam**: numa, as pupilas olham para
  esquerda, direita, cima ou baixo — responda **O/P/A/Z**
  (ou a direção do joystick 1); na seguinte, **um olho
  pisca** — responda **O** ou **P** do lado que piscou.
- Acerto de olhar vale **25 + 10 por nível**; de piscada,
  **40 + 10 por nível**, mais um bônus pelo tempo que sobrou.
  No acerto o rosto fecha os olhos e sorri largo, com
  brilhos ao redor.
- **Errar o lado** ou deixar o **tempo da pergunta** acabar
  custa uma vida; os acertos já feitos continuam contados.
- **M** (ou fogo) faz você **sorrir de volta** — gesto sem
  efeito no placar, como o piscar sem parar do original.
- **Nível fácil:** 7 s por pergunta. **Normal:** 5 s.
  **Difícil:** 3 s.
- **Cota:** 10 acertos (padrão) ou 16. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta
  da vez (olhar ou piscada) e o tempo restante.

## Adaptações declaradas

- Do original vêm o rosto, os olhos que olham em volta, o
  nariz, a boca sorrindo e o olho que pisca. Aqui a
  animação vira jogo de leitura e reflexo: perguntas
  alternadas de olhar e de piscada, com resposta por
  direção — adaptação declarada para o padrão da frente.
- Relógio por pergunta, pontos, cota de acertos, vida extra
  na metade e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/happy-face.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `happy-face.wav` / `happy-face.cas` | `happy-face-basic.wav` / `happy-face-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `happy-face-mono.wav` / `happy-face-mono.cas` | `happy-face-mono-basic.wav` / `happy-face-mono-basic.cas` |
| SG6 em blocos | `happy-face-sg6.wav` / `happy-face-sg6.cas` | `happy-face-sg6-basic.wav` / `happy-face-sg6-basic.cas` |

Na CG6, fundo azul, rosto amarelo, contorno, boca e
bochechas vermelhos, cabelo e cortinas verdes, olhos azuis
e pupila vermelha. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `happy-face` | `$3A41` |
| `happy-face-basic` | `$3C1F` |
| `happy-face-mono` | `$399E` |
| `happy-face-mono-basic` | `$3B7C` |
| `happy-face-sg6` | `$360B` |
| `happy-face-sg6-basic` | `$37E9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  resposta certa do estado do jogo e aperta a direção no
  teclado e no joystick 1, erra de propósito, deixa o tempo
  acabar no difícil, ganha a vida da metade, fecha a cota de
  10, além de pausa, cota 16 e derrota pelo joystick 1:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
