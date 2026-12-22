# Meditations on a Hypotrochoid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 535 da frente ZX 81 - MC 1000. Uma caneta traça
sem parar a curva da hipotrocoide; mude o raio e a razão da
curva até a caneta passar pela estrela, antes que o tempo
da figura acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Deschutesmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Meditations on a Hypotrochoid**, de **Bradley Rogers**,
  type-in **ZX80/ZX81**;
- revista ***SYNC***, volume 2, número 6, edição de
  **novembro/dezembro de 1982**, página **39**;
- a descrição pública confere a mecânica: a capacidade de
  plotagem do ZX80(81) permite criar desenhos deslumbrantes
  com as fórmulas `x = n cos t + h cos(n/b t)` e
  `y = n sin t - h sin(n/b t)`, usando seno e cosseno.

Anti-duplicado: slug `meditations-on-a-hypotrochoid`,
título e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
Candidatos descartados: Keygame (o “A Keyboard Learning
Game” da mesma edição, já convertido na sequência 334),
Mousetrap (já convertido como Mouse Trap), Tourist Trap
(o corpo da edição prova que é ZX80) e Colourthello
(Spectrum). A pasta reservada
`cogitado-deschutesmen-apprentice-rat/` foi renomeada para
`meditations-on-a-hypotrochoid/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 figuras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A caneta traça a hipotrocoide em tempo real, deixando um
  rastro que apaga aos poucos. **O/P** muda a razão **K**
  (2 a 6), **A/Z** muda o raio **H** (0 a 4) e **M** (ou
  fogo) acelera a caneta enquanto segurado. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Cada **estrela** nasce sobre alguma combinação de H e K,
  logo sempre há uma curva que passa por ela: apanhe a
  estrela quando a caneta passar nela ou na célula ao
  lado. Estrela vale **50 pontos**.
- **Figura:** apanhar 5/6/8 estrelas conforme o nível, em
  60/50/40 segundos. Fechar a figura vale **500 pontos
  mais 5 por segundo restante**; o tempo esgotado custa
  uma vida.
- **Cota:** 2 figuras (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, figuras/cota e vidas; as linhas
  de informação mostram estrelas da figura (`ESTRELAS 2/5`)
  e os parâmetros com o tempo (`H2 K3 T52`).

## Adaptações declaradas

- O original é um programa de desenho por fórmulas; aqui a
  curva vira jogo em tempo real: caneta automática, estrela
  para apanhar sobre a curva, parâmetros H/K ajustáveis,
  aceleração, tempo e meta por nível, cota de figuras,
  vidas, pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm a hipotrocoide,
  as fórmulas com seno e cosseno e o desenho por plotagem.
- O parâmetro `n` da fórmula é fixo; o jogador varia `h`
  (raio H) e a razão `n/b` (K inteiro de 2 a 6), com tabela
  de senos de 32 passos própria desta conversão.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/meditations-on-a-hypotrochoid.c`)
gera três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `meditations-on-a-hypotrochoid.wav` / `meditations-on-a-hypotrochoid.cas` | `meditations-on-a-hypotrochoid-basic.wav` / `meditations-on-a-hypotrochoid-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `meditations-on-a-hypotrochoid-mono.wav` / `meditations-on-a-hypotrochoid-mono.cas` | `meditations-on-a-hypotrochoid-mono-basic.wav` / `meditations-on-a-hypotrochoid-mono-basic.cas` |
| SG6 em blocos | `meditations-on-a-hypotrochoid-sg6.wav` / `meditations-on-a-hypotrochoid-sg6.cas` | `meditations-on-a-hypotrochoid-sg6-basic.wav` / `meditations-on-a-hypotrochoid-sg6-basic.cas` |

Na CG6, fundo azul, rastro e eixo verdes, caneta e pinos
vermelhos, estrela, centro e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `meditations-on-a-hypotrochoid` | `$337C` |
| `meditations-on-a-hypotrochoid-basic` | `$355A` |
| `meditations-on-a-hypotrochoid-mono` | `$3328` |
| `meditations-on-a-hypotrochoid-mono-basic` | `$3506` |
| `meditations-on-a-hypotrochoid-sg6` | `$33B3` |
| `meditations-on-a-hypotrochoid-sg6-basic` | `$3591` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a estrela e os parâmetros, calcula a combinação H/K cuja
  curva passa pela estrela e acelera a caneta com o fogo —
  fecha a cota de 2 figuras pelo teclado e uma figura pelo
  joystick 1, além de mudança de H/K, aceleração, pausa,
  cota 3 e derrota por tempo esgotado (piloto inverso que
  escolhe combinação que não passa na estrela):
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
- Pasta completa com 40 itens.
