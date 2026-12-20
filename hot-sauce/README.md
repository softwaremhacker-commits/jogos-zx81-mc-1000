# Hot Sauce — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 290 da frente ZX 81 - MC 1000. O computador
pensa um número de 1 a 99 e você tem 12 palpites para
achá-lo: cada erro rende uma dica quente/frio, com a
direção — alto ou baixo demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hound and
the Hare”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Hot Sauce**, listagem ZX81 de **Tim Hartnell**;
- livro ***Making the Most of Your ZX81*** (Reston,
  1981), páginas **58–59** (sumário, p. 58);
- o corpo da edição confere a mecânica: o ZX81 pensa um
  número — o texto diz entre 1 e 100, mas o sorteio é
  `INT(99*RND)+1`, ou seja, de 1 a 99 — e o jogador tem
  **12 palpites**; a dica depende da direção e da
  distância: palpite acima, “fervendo” (menos de 5),
  “quente” (menos de 12), “morno” (menos de 25), “frio”
  (menos de 45) ou “congelando”; palpite abaixo, “muito
  perto”, “bem perto”, “mais ou menos”, “sem chance” ou
  “patético”, nas mesmas faixas. Acertar rende outra
  rodada; esgotar os palpites revela o número.

Anti-duplicado: slug `hot-sauce`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
de grafia com e sem hífen — livres (Hot Pursuit, já
convertido, é outro jogo). A pasta reservada
`the-hound-and-the-hare/` foi renomeada para `hot-sauce/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O palpite começa em **50**. **O/P** muda de 1 em 1,
  **A/Z** muda de 10 em 10 (preso entre 1 e 99) e **M**
  (ou fogo) dá o palpite. No joystick 1, as direções e o
  fogo fazem o mesmo.
- Errou, vem a dica do original, em português: acima do
  número, **FERVENDO / QUENTE / MORNO / FRIO /
  CONGELANDO**; abaixo, **PERTO! / BEM PERTO / QUASE LA /
  SEM CHANCE / PATETICO** — sempre com **ALTO** ou
  **BAIXO**, nas faixas de distância do original
  (menos de 5, 12, 25 e 45).
- A garrafa de molho fica no centro: o **termômetro** à
  esquerda sobe e as **chamas** crescem conforme o
  palpite chega perto; as pimentas à direita contam os
  palpites restantes e a **régua** embaixo marca os
  palpites já dados e o atual.
- **Palpites por rodada:** 12 no fácil (o original), 10
  no normal e 8 no difícil. Acertar vale **100 + 20 por
  palpite restante + 50 por nível**; esgotar os palpites
  revela o número e custa uma vida.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram a faixa do número e os palpites
  restantes.

## Adaptações declaradas

- O original pede o palpite digitado; aqui ele é ajustado
  com O/P e A/Z e confirmado com M ou fogo, nos controles
  do MC-1000.
- As frases da dica foram traduzidas e encurtadas para a
  tela, mantendo direção e faixas de distância do
  original; o número secreto é de 1 a 99, como no sorteio
  original, e não de 1 a 100 como diz o texto do livro.
- Garrafa, termômetro, chamas, pimentas e régua de
  palpites são desenho próprio; níveis com 10/8 palpites,
  pontos, vidas, cota 6/10 e bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o número de 1 a 99, os 12 palpites do nível fácil e
  as dicas quente/frio por direção e distância.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/hot-sauce.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hot-sauce.wav` / `hot-sauce.cas` | `hot-sauce-basic.wav` / `hot-sauce-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hot-sauce-mono.wav` / `hot-sauce-mono.cas` | `hot-sauce-mono-basic.wav` / `hot-sauce-mono-basic.cas` |
| SG6 em blocos | `hot-sauce-sg6.wav` / `hot-sauce-sg6.cas` | `hot-sauce-sg6-basic.wav` / `hot-sauce-sg6-basic.cas` |

Na CG6, fundo azul, garrafa e textos vermelhos, rótulo,
termômetro e textos amarelos, pimentas vermelhas com
cabinho verde e régua verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `hot-sauce` | `$32A8` |
| `hot-sauce-basic` | `$3486` |
| `hot-sauce-mono` | `$3237` |
| `hot-sauce-mono-basic` | `$3415` |
| `hot-sauce-sg6` | `$31FD` |
| `hot-sauce-sg6-basic` | `$33DB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o número secreto, ajusta o palpite de 10 em 10 e de 1 em
  1, confere teto 99 e piso 1, as dicas de faixa e direção
  (longe e perto), fecha a cota de 6 acertos pelo teclado
  com uma rodada esgotada no meio, testa pausa, cota 10,
  nível difícil com 8 palpites, um acerto pelo joystick 1
  e a derrota esgotando três rodadas:
  - CG6: **110/110**;
  - RG6: **111/111** (checagem extra preto sobre branco);
  - SG6: **110/110**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
