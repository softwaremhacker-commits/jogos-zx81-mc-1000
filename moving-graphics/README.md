# Moving Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 384 da frente ZX 81 - MC 1000. Uma tira de filme
3×3 mostra uma bola andando de quadro em quadro, mas três
quadros estão borrados. Reconstrua a posição da bola em
cada quadro borrado seguindo a trajetória dos vizinhos,
antes de o tempo acabar e sem errar três palpites.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Watchman and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Moving Graphics** (na matéria *Getting into the
  Movies*), type-in **ZX81**;
- publicado na ***ZX Computing***, **verão de 1982**
  (nº 1), **p. 109**;
- o sumário de type-ins da revista registra o programa com
  o código de computador **1 = ZX81** (utilitário em BASIC
  de gráficos em movimento/animação) — ou seja, há edição
  ZX81 confirmada, e não Spectrum/ZX80.

Anti-duplicado: título, slug `moving-graphics` e variantes
`moving graphics`/`movinggraphics`, e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres. Candidatos
descartados na conferência: **Stopwatch** (*Sinclair
Programs*, maio/junho de 1982, p. 32) é ZX80 no corpo da
edição; **Maths Maze** colide com o *Math Maze* já
convertido; **Calculating VAT** colide com o *VAT* já
convertido; **Cheque Book Balancer** colide com o
*Checkbook Balance* já convertido. A pasta reservada
`cogitado-watchman-rat/` foi renomeada para
`moving-graphics/` só após confirmar que o destino não
existia; os irmãos da sequência 384 reivindicaram
`jupiter-lander`, `enemy-satellites` e `heavy-oval-plot`,
não este substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.
O original é um utilitário de animação; aqui ele vira jogo,
adaptação declarada.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 filmes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A tira tem 9 quadros em ordem de leitura. Em cada quadro
  a bola ocupa uma das 9 casas da mini grade 3×3 e anda
  para uma casa vizinha no quadro seguinte. Três quadros
  vêm borrados (**?**); deduza a casa da bola pela posição
  nos quadros anterior e seguinte.
- **O/P** e **A/Z** (ou direções do joystick) movem o
  cursor pela tira. **M** (ou fogo) entra no modo de edição
  do quadro borrado, **O/P** gira a casa da bola pelas 9
  posições e **M** confirma.
- Acerto vale **50 pontos** — **100** se a **estrela
  cadente** estiver cruzando o alto da tela. Palpite errado
  conta erro; **3 erros** ou o tempo esgotado custam uma
  vida. Completar o filme vale **50 + 25 por nível +
  segundos restantes**, além dos acertos.
- **Nível A:** fácil, 90 s e a bola anda só na ortogonal;
  normal, 75 s e diagonais entram; difícil, 60 s e a bola
  pode dar saltos maiores entre quadros.
- **Cota:** 6 filmes (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, filmes/cota e vidas; as barras
  CERTOS e ERROS acompanham a rodada, e a linha de
  informação mostra o número do filme, o tempo, quantos
  quadros faltam e os erros.

## Adaptações declaradas

- Do original vêm o tema de gráficos em movimento e a
  animação quadro a quadro de um desenho que se desloca
  pela tela.
- Acréscimos do padrão da frente para partida solo curta:
  tira de filme 3×3 com trajetória da bola, três quadros
  borrados para reconstruir, cursor e modo de edição
  girando a casa da bola, relógio da rodada, limite de 3
  erros, estrela cadente que dobra o acerto, passo da bola
  por nível, vidas, pontos, cota e bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/moving-graphics.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `moving-graphics.wav` / `moving-graphics.cas` | `moving-graphics-basic.wav` / `moving-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `moving-graphics-mono.wav` / `moving-graphics-mono.cas` | `moving-graphics-mono-basic.wav` / `moving-graphics-mono-basic.cas` |
| SG6 em blocos | `moving-graphics-sg6.wav` / `moving-graphics-sg6.cas` | `moving-graphics-sg6-basic.wav` / `moving-graphics-sg6-basic.cas` |

Na CG6, fundo azul, molduras e casas amarelas, bola
amarela nos quadros visíveis, vermelha ao editar o
borrado e verde no quadro reconstruído. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só o quadro alterado da tira e a
  estrela são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `moving-graphics` | `$38DD` |
| `moving-graphics-basic` | `$3ABB` |
| `moving-graphics-mono` | `$389B` |
| `moving-graphics-mono-basic` | `$3A79` |
| `moving-graphics-sg6` | `$3614` |
| `moving-graphics-sg6-basic` | `$37F2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os quadros borrados e a trajetória, move o cursor, edita
  e gira a bola até a casa certa — completa os 6 filmes da
  cota pelo teclado e resolve quadro pelo joystick 1, além
  de trajetória ortogonal no fácil conferida quadro a
  quadro, palpite errado contando erro, estrela cruzando,
  tempo esgotado, pausa, cota 10, difícil e derrota
  completa:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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

Preparado por Marcelo Coelho Silva.
