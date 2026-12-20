# Spot the Odd One Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 288 da frente ZX 81 - MC 1000. Uma grade de peças
iguais esconde uma única peça diferente: ache-a e marque-a
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Gnat and the
Bull”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Spot the Odd One Out**, de **Nick Godwin**, type-in
  **ZX81**;
- revista ***Home Computing Weekly***, **nº 35**, edição de
  **1 de novembro de 1983**, página **26**;
- o índice de type-ins da revista (levantamento feito sobre
  o corpo das edições) confere autor, página e máquina
  ZX81, ao lado dos demais programas curtos de Nick Godwin
  da mesma página (Day of the Week, Doodle Pad, Primes e
  Graph).

Anti-duplicado: slug `spot-the-odd-one-out`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Climber (já convertido, edição Unicorn), 1K
Link (no corpo da Sinclair Programs de maio de 1983 é o
Link 4, já convertido), Save the Fleet (Spectrum no corpo
da edição), Battle16 e ZX81 Micro Bowls (já convertidos) e
Hyper Drive (já convertido como Hyperdrive). A pasta
reservada `the-gnat-and-the-bull/` foi renomeada para
`spot-the-odd-one-out/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o cursor sobre a grade (com volta nas
  bordas) e **M** (ou fogo) marca a peça sob o cursor. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Todas as peças têm a mesma forma, menos uma. As 8 formas
  são **cheio, moldura, cruz, xis, triângulo, anel, barras
  verticais e barras horizontais**; a linha de informação
  diz a forma da maioria (`FORMA MOLDURA`) e o tamanho da
  grade com o tempo restante (`GRADE 5X3 T59`).
- **Níveis:** fácil grade **5×3** com **60** segundos,
  normal **6×4** com **45** e difícil **8×5** com **30** —
  no difícil, a peça diferente é sempre a forma do par
  parecido (cheio/moldura, cruz/xis, triângulo/anel,
  barras V/H).
- **Acerto** vale 100 pontos mais 2 por segundo restante.
  **Erro** ou **tempo esgotado** custa uma vida e revela a
  peça certa com moldura antes da próxima grade.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do título original vem a ideia central — achar a peça
  diferente na grade. Grade e tempo por nível, as 8 formas,
  o par parecido no difícil, o cursor com moldura, a
  revelação da peça no erro, cota de 6/10 acertos, níveis,
  vidas, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/spot-the-odd-one-out.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spot-the-odd-one-out.wav` / `spot-the-odd-one-out.cas` | `spot-the-odd-one-out-basic.wav` / `spot-the-odd-one-out-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spot-the-odd-one-out-mono.wav` / `spot-the-odd-one-out-mono.cas` | `spot-the-odd-one-out-mono-basic.wav` / `spot-the-odd-one-out-mono-basic.cas` |
| SG6 em blocos | `spot-the-odd-one-out-sg6.wav` / `spot-the-odd-one-out-sg6.cas` | `spot-the-odd-one-out-sg6-basic.wav` / `spot-the-odd-one-out-sg6-basic.cas` |

Na CG6, fundo azul, peças amarelas sobre painel verde,
cursor e textos de informação vermelhos. Na RG6, peças e
textos pretos sobre fundo branco. Na SG6, peças amarelas em
blocos sobre fundo preto, com o placar também em blocos; a
moldura do cursor vai na cor da peça para não esconder a
forma pelo choque de cor da célula.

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
| `spot-the-odd-one-out` | `$303F` |
| `spot-the-odd-one-out-basic` | `$321D` |
| `spot-the-odd-one-out-mono` | `$3043` |
| `spot-the-odd-one-out-mono-basic` | `$3221` |
| `spot-the-odd-one-out-sg6` | `$2DEE` |
| `spot-the-odd-one-out-sg6-basic` | `$2FCC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  posição da peça diferente, move o cursor até ela e marca —
  fecha a cota de 6 acertos pelo teclado e acerta pelo
  joystick 1, além de erro que perde vida, pausa, cota 10,
  derrota por três erros e tempo esgotado no difícil:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
