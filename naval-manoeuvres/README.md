# Naval Manoeuvres — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 569 da frente ZX 81 - MC 1000. Batalha naval
contra o computador: dois tabuleiros 10×10 lado a lado, a
sua frota visível à esquerda e a inimiga oculta à direita.
Salvas de 3 tiros de cada lado até uma frota afundar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Ironsidemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Naval Manoeuvres**, de **M. J. Downie**, type-in para
  **ZX81 16K**;
- publicado na ***ZX Computing***, **dezembro de
  1983/janeiro de 1984**, p. **75**;
- o corpo da edição confere a máquina e a mecânica: versão
  de *Battleships* contra o computador em grade 10×10, com
  1 encouraçado de 4 casas, 2 cruzadores de 3, 3
  destroyers de 2 e 4 submarinos de 1, e **três tiros por
  vez** de cada lado. Não é Spectrum nem ZX80 — na mesma
  edição, *Nuclear Attack* (p. 13) é o jogo de Spectrum, e
  foi descartado por isso.

Anti-duplicado: slug `naval-manoeuvres`, título, variantes
com e sem hífen, autor e fonte+edição+página foram
conferidos nos 3 catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/` — livres. É distinto de
*Manoeuvres* (*ZX Computing*, agosto/setembro de 1983, jogo
de tanque já convertido) e de *Battleships* (Meow Micros,
1983, já convertido), de outra fonte e outra mecânica. A
pasta reservada `cogitado-ironsidemen-apprentice-rat/` foi
renomeada para `naval-manoeuvres/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 frotas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor piscante sobre o mar
  inimigo e **M** (ou fogo) atira. No joystick 1, as
  direções e o fogo fazem o mesmo. Atirar numa casa já
  atingida não gasta o tiro.
- Cada **salva tem 3 tiros**, como no original: você atira
  3 e o computador responde com a salva dele, animada tiro
  a tiro, até uma das frotas de 20 casas afundar.
- **Nível fácil:** o computador sorteia os tiros.
  **Normal:** ele caça em volta do último acerto.
  **Difícil:** caça, busca em xadrez e atira **4 por salva**.
- Acerto vale **25 + 10 por nível**; afundar um navio dá
  bônus de **25 por casa** dele. Perder a batalha custa uma
  vida.
- **Cota:** 2 frotas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, frotas/cota e vidas, os tiros
  restantes da salva e as casas restantes de cada frota.

## Adaptações declaradas

- Do original vêm os dois tabuleiros 10×10, a composição
  da frota (1×4, 2×3, 3×2, 4×1) e as salvas de 3 tiros.
- As frotas são posicionadas pelo computador nos dois
  lados, sem digitar coordenadas casa a casa como no
  type-in; o tiro é por cursor, não por linha/coluna
  digitadas.
- Os níveis fácil/normal/difícil (inclusive os 4 tiros do
  difícil), pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/naval-manoeuvres.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `naval-manoeuvres.wav` / `naval-manoeuvres.cas` | `naval-manoeuvres-basic.wav` / `naval-manoeuvres-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `naval-manoeuvres-mono.wav` / `naval-manoeuvres-mono.cas` | `naval-manoeuvres-mono-basic.wav` / `naval-manoeuvres-mono-basic.cas` |
| SG6 em blocos | `naval-manoeuvres-sg6.wav` / `naval-manoeuvres-sg6.cas` | `naval-manoeuvres-sg6-basic.wav` / `naval-manoeuvres-sg6-basic.cas` |

Na CG6, o seu mar é azul e o inimigo verde, navios
amarelos, acertos vermelhos e cursor piscante. Na RG6,
desenho preto sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `naval-manoeuvres` | `$3C3A` |
| `naval-manoeuvres-basic` | `$3E18` |
| `naval-manoeuvres-mono` | `$3BBA` |
| `naval-manoeuvres-mono-basic` | `$3D98` |
| `naval-manoeuvres-sg6` | `$3AC8` |
| `naval-manoeuvres-sg6-basic` | `$3CA6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e próxima casa inimiga/água, atira na água,
  repete tiro, acerta, fecha a salva e confere a resposta
  de 3 tiros do computador, vence a cota de 2 frotas pelo
  teclado, perde uma batalha no difícil, além de pausa,
  cota 3 e derrota de batalha pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
