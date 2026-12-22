# Compound Interest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 325 da frente ZX 81 - MC 1000. Dado o capital, a
taxa anual, os anos e o modo (simples ou composto), acerte
o total final ajustando o palpite — juro sobre juro quando
o modo é composto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and His
Driver”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Compound Interest**, de **Stephen Booth** (Barnsley,
  South Yorkshire);
- type-in para **ZX81 1K** em ***Sinclair Programs***,
  edição de **julho/agosto de 1982**, **p. 40** (sumário;
  corpo da edição conferido);
- o corpo da edição confere a mecânica: informados o
  capital, a taxa anual e o número de anos, o programa
  calcula o juro composto automaticamente e também resolve
  juro simples, mostrando o juro e o total.

Anti-duplicado: slug `compound-interest`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Distinto de
Discounting (o inverso: valor presente) e de Interest
Calculation. Candidatos descartados na conferência do
corpo da edição: Fire Brigade (o sumário grafa assim, mas
o corpo traz Fire Escape, já convertido), Cover the Box
(é o Shut the Box, já convertido), Word Puzzler e Morse
Code (vizinhos de gênero já convertidos como
Wordsquare/Hidden Words e Morse Trainer). A pasta
reservada `cogitado-ass-driver/` foi renomeada para
`compound-interest/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra **CAP** (capital), **T** (taxa anual
  em %), os anos e o modo **SIMPLES** ou **COMPOSTO**, com
  barras do total ano a ano. O palpite começa no capital:
  **O/P** muda 10, **A/Z** muda 100 e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Simples:** cada ano soma o juro do capital inicial.
  **Composto:** cada ano rende sobre o total acumulado.
  O total certo é arredondado à dezena; acertar dentro da
  tolerância do nível vale 120 menos o erro e 25 por
  tentativa extra (mínimo 40).
- São **3 chances** por rodada, com dica **BAIXO DEMAIS!**
  ou **ALTO DEMAIS!**; na 3ª errada o cofre fecha,
  mostra o total certo e custa uma vida.
- **Nível (A):** fácil capital 200–800, taxa 5/10%, 2–3
  anos, tolerância 50; normal 400–1200, taxa 10/15%, 3–4
  anos, tolerância 30; difícil 800–2000, taxa 15/20%,
  4–5 anos, tolerância 10.
- **Cota (B):** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- O calculador original (capital, taxa, anos, simples ou
  composto, juro e total) virou jogo de palpite do total
  final com 3 chances, dicas, tolerância por nível, modos
  sorteados, pontos, vidas e cota — acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  capital, a taxa anual, os anos e os dois modos de juro.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/compound-interest.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `compound-interest.wav` / `compound-interest.cas` | `compound-interest-basic.wav` / `compound-interest-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `compound-interest-mono.wav` / `compound-interest-mono.cas` | `compound-interest-mono-basic.wav` / `compound-interest-mono-basic.cas` |
| SG6 em blocos | `compound-interest-sg6.wav` / `compound-interest-sg6.cas` | `compound-interest-sg6-basic.wav` / `compound-interest-sg6-basic.cas` |

Na CG6, céu azul, banco e barras verdes, moeda e textos
amarelos, telhado, marcador e cofre vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `compound-interest` | `$336C` |
| `compound-interest-basic` | `$354A` |
| `compound-interest-mono` | `$3390` |
| `compound-interest-mono-basic` | `$356E` |
| `compound-interest-sg6` | `$3448` |
| `compound-interest-sg6-basic` | `$3626` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  capital/taxa/anos/modo, calcula o total certo (simples
  ou composto), ajusta o palpite e confirma — fecha a
  cota de 6 pelo teclado e uma rodada pelo joystick 1,
  além de baixo/alto demais, limite, pausa, cota 10,
  níveis e derrota por cofre:
  - CG6: **111/111**;
  - RG6: **112/112** (checagem extra preto sobre branco);
  - SG6: **111/111**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
