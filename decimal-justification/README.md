# Decimal Justification — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 325 da frente ZX 81 - MC 1000. No livro-caixa, um
número aparece fora da coluna: desloque-o até o **ponto
decimal** cair sob a guia V, como nas linhas já justificadas,
antes que as três chances acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Boys and the
Frogs"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ainda
não convertido:

- **Decimal Justification**, programa ZX81 de ***The ZX81
  Pocket Book***, de Trevor Toms, Phipps Associates, **1981**,
  página **65**;
- o sumário do livro foi conferido: Decimal Justification
  fica entre Become an Artist! (p. 62) e Standard Deviation
  (p. 70), todos programas ZX81 do mesmo livro — sem risco de
  programa de Spectrum/ZX80 de sumário de revista.

Anti-duplicado: slug `decimal-justification`, título, variantes
`decimal`/`justification` e a fonte livro+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres
(Numeric Conversion, do mesmo livro, é outro programa, já
convertido). A pasta reservada `cogitado-boys-frogs/` foi
renomeada para `decimal-justification/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 alinhamentos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de cima mostra a **guia V** na casa da coluna
  decimal; a de baixo, o número deslocado. **O/P** move o
  número de 1 em 1 casa, **A/Z** de 5 em 5 (a bandeira anda
  pela régua do livro) e **M** (ou fogo) confirma: a bola
  marcadora rola até a posição do ponto. No joystick 1, as
  direções e o fogo fazem o mesmo. O número começa sempre
  fora do centro, dentro dos limites da página.
- **Níveis:** fácil, 2–3 dígitos inteiros e 1–2 decimais;
  normal, 3–4 inteiros e 2 decimais; difícil, 4–5 inteiros e
  2–3 decimais.
- Errar devolve **DIREITA!** ou **ESQUERDA!** e uma nova
  chance no mesmo número. Na **terceira errada**, o centro é
  revelado com um X na guia e custa uma vida.
- **Pontos:** acerto vale 100 mais 25 por nível acima do
  fácil, menos 25 por tentativa extra.
- **Cota:** 6 alinhamentos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, alinhamentos/cota e vidas.

## Adaptações declaradas

- Do original vem o tema: justificar números pela casa
  decimal para imprimir colunas alinhadas. A forma de jogo —
  número sorteado fora da coluna, deslocamento casa a casa em
  vez de rotina de impressão, três chances com dica
  direita/esquerda, livro-caixa com guia, bandeira, bola
  marcadora, níveis, vidas, pontos e bônus — é acréscimo do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/decimal-justification.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `decimal-justification.wav` / `decimal-justification.cas` | `decimal-justification-basic.wav` / `decimal-justification-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `decimal-justification-mono.wav` / `decimal-justification-mono.cas` | `decimal-justification-mono-basic.wav` / `decimal-justification-mono-basic.cas` |
| SG6 em blocos | `decimal-justification-sg6.wav` / `decimal-justification-sg6.cas` | `decimal-justification-sg6-basic.wav` / `decimal-justification-sg6-basic.cas` |

Na CG6, página azul, capa do livro amarela de telhado
vermelho, guia e bandeira vermelhas, linhas e textos amarelos
e bola marcadora amarela. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só bandeira, bola e linhas alteradas
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `decimal-justification` | `$3041` |
| `decimal-justification-basic` | `$321F` |
| `decimal-justification-mono` | `$3068` |
| `decimal-justification-mono-basic` | `$3246` |
| `decimal-justification-sg6` | `$3112` |
| `decimal-justification-sg6-basic` | `$32F0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  dígitos inteiros/decimais, confere casas, guia e parte
  inteira, erra para a esquerda e para a direita de
  propósito, acerta na terceira, fecha a cota de 6 pelo
  teclado e uma rodada pelo joystick 1, além de limite da
  página, pausa, cota 10, níveis e derrota pelo centro
  revelado:
  - CG6: **111/111**;
  - RG6: **112/112** (checagem extra preto sobre branco);
  - SG6: **111/111**.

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
