# Simple Breakout — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 614 da frente ZX 81 - MC 1000. Quebre a parede de
tijolos cinzentos no topo da tela com a bola que ricocheteia,
rebatendo com a raquete de baixo. Você tem dez bolas ao todo:
cada bola que escapa consome uma.

## Origem e troca declarada

O cogitado reservado da sequência era **“Rollinsvillemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Simple Breakout**, de **Steven Harrison**, aged 14, de
  Blaydon, Newcastle upon Tyne;
- type-in **ZX81 16K** em ***Sinclair Programs***, edição de
  **abril de 1985**, seção **Beginner**, página não localizada
  no texto digitalizado da edição;
- o corpo da edição confere a mecânica: uma parede de tijolos
  cinzentos aparece no topo da tela e pode ser quebrada com
  uma bola que ricocheteia; a raquete de baixo é movida com
  as teclas **5** e **8**; cada vez que a bola é perdida, uma
  nova aparece, e são **dez bolas ao todo**.

Anti-duplicado: slug `simple-breakout`, título e fonte foram
conferidos no catálogo principal, em `catalogo-faixa-b.md`,
em `catalogo-faixa-c.md`, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`simplebreakout`) e as pastas já reservadas nas sequências
613 e 614 — livres. *Breakout*, *Double Breakout*,
*Breakout 3* e *Breaking Out* são outros programas, já
convertidos, de outras fontes. A pasta reservada
`cogitado-rollinsvillemen-apprentice-rat/` foi renomeada para
`simple-breakout/` só após confirmar que o destino não
existia, e reconferida logo após renomear.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (1 ou 2 muros), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** move a raquete para esquerda/direita (no original,
  teclas 5 e 8); no joystick 1, esquerda/direita fazem o
  mesmo. **Q** é inerte no teclado, pois é o “baixo” do
  joystick 1.
- O muro tem **40 tijolos cinzentos** em 4 fileiras de 10.
  A bola rebate nas paredes laterais, no teto, nos tijolos e
  na raquete. O ponto de contato na raquete dá o efeito:
  ponta esquerda manda a bola para a esquerda, centro manda
  reto e ponta direita manda para a direita.
- **M** (ou fogo do joystick 1) inverte o sentido horizontal
  da bola uma vez por subida — o efeito de emergência.
- Cada tijolo vale **5 pontos**; muro limpo vale **50** e
  conta 1 na cota. São **dez bolas ao todo**, como no
  original: bola que passa da raquete é perdida e outra é
  sacada, até acabarem.
- Na metade dos tijolos da cota ganha-se uma **bola extra**.
  Cumprir a cota dá bônus de **300 mais 100 por bola
  restante**.
- Nível fácil: bola lenta e raquete de 4 casas. Normal:
  raquete de 3. Difícil: bola rápida e raquete de 3.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, muros/cota e bolas (`V`); as
  linhas de informação mostram o muro atual, os tijolos
  restantes e os já quebrados no muro.

## Adaptações declaradas

- Do original vêm a parede de tijolos cinzentos no topo, a
  bola que ricocheteia, a raquete embaixo e as dez bolas ao
  todo.
- Acréscimos do padrão da frente para partida solo curta:
  muro de 40 tijolos em 4 fileiras, 5 pontos por tijolo,
  muro limpo de 50, cota de 1/2 muros, bola extra na metade
  da cota, bônus de 300 + 100 por bola restante, níveis com
  velocidade e largura de raquete, efeito pelo ponto de
  contato, inversão por M/fogo, pausa e ajuda.
- Controles do MC-1000 (O/P ou joystick 1) no lugar das
  teclas 5/8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/simple-breakout.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `simple-breakout.wav` / `simple-breakout.cas` | `simple-breakout-basic.wav` / `simple-breakout-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `simple-breakout-mono.wav` / `simple-breakout-mono.cas` | `simple-breakout-mono-basic.wav` / `simple-breakout-mono-basic.cas` |
| SG6 em blocos | `simple-breakout-sg6.wav` / `simple-breakout-sg6.cas` | `simple-breakout-sg6-basic.wav` / `simple-breakout-sg6-basic.cas` |

Na CG6, fundo verde, tijolos amarelos com miolo verde,
raquete, bola e paredes vermelhas. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `simple-breakout` | `$2C6F` |
| `simple-breakout-basic` | `$2E4D` |
| `simple-breakout-mono` | `$2C2B` |
| `simple-breakout-mono-basic` | `$2E09` |
| `simple-breakout-sg6` | `$2CF6` |
| `simple-breakout-sg6-basic` | `$2ED4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que segue
  a bola com a raquete, varia o ponto de contato para dar
  efeito e usa a inversão quando a subida não acerta tijolo —
  fecha a cota de 2 muros pelo teclado e um muro pelo
  joystick 1, além de nível, cota 1, ajuda, Q inerte, bola
  extra na metade, pausa, recomeço e derrota perdendo as dez
  bolas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
