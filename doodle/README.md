# Doodle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 320 da frente ZX 81 - MC 1000. Copie a figura
pintando os pontos em oito direções: PLOT desenha, UNPLOT
apaga, e nenhum erro pode sobrar na tela.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Spider and the
Fly”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Doodle**, de **Peter Wylie**, type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **25**;
- o corpo da edição confere a mecânica: desenhar em oito
  direções sob controle do cursor (teclas 5–8 e I/O/K/L para
  as diagonais); **W** dá UNPLOT e **Q** volta a PLOT; **0**
  limpa a tela e **Z** faz COPY na impressora; como listado,
  a rotina de 1K desenha só parte da tela, e com RAM pack
  trabalha na tela toda mudando os limites da listagem.

Anti-duplicado: slug `doodle`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Yankee Doodle
e Cock a Doodle Doo são outros títulos, já tratados em
sequências anteriores). Candidato descartado na mesma
edição: Prime Numbers, que no corpo da revista é Prime
Factors para ZX80 sem expansão. A pasta reservada
`cogitado-spider-fly/` foi renomeada para `doodle/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 figuras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor na grade 20×10; duas
  teclas juntas dão a **diagonal** — as oito direções do
  original. No joystick 1, as direções fazem o mesmo,
  inclusive diagonais.
- **M** (ou fogo) alterna **PLOT/UNPLOT**: em PLOT, andar
  pinta as casas por onde passa (e alternar para PLOT pinta
  a casa atual); em UNPLOT, andar apaga. No original era
  Q/W, mas aqui **Q é inerte no teclado**, pois é o “baixo”
  do joystick 1.
- A figura-alvo aparece como **pontos** (verdes na CG6):
  casa, barco, coração, estrela, árvore e peixe, em ciclo.
  Pintar um ponto vale **10** e ele vira bloco cheio; pintar
  fora da figura é **erro** (vermelho), que só sai apagando
  com UNPLOT — inclusive apagar ponto já pintado, que volta
  a ser ponto.
- A figura fecha quando **todos os pontos estão pintados e
  nenhum erro resta na tela**: vale **100 + 2 por segundo**
  restante do tempo.
- **Nível (A):** fácil 150 s e até 15 erros na tela, normal
  120 s/10, difícil 90 s/6. Estourar o tempo ou passar do
  limite de erros custa uma vida e vem a figura seguinte.
- **Cota:** 3 figuras (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, figuras/cota e vidas; as linhas
  de informação mostram o modo (PLOT/UNPLOT) e tempo/erros.

## Adaptações declaradas

- O utilitário de desenho do original virou jogo de copiar
  figura, com figuras próprias, tempo, limite de erros,
  pontos, vidas, níveis e cota — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o desenho
  em oito direções com cursor e o par PLOT/UNPLOT.
- Q/W do original virou M/fogo alternando PLOT/UNPLOT (Q é
  inerte no teclado do MC-1000); limpar a tela (0) e COPY
  (Z) não têm equivalente no jogo.
- Controles do MC-1000 (O/P/A/Z com diagonais, M ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/doodle.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `doodle.wav` / `doodle.cas` | `doodle-basic.wav` / `doodle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `doodle-mono.wav` / `doodle-mono.cas` | `doodle-mono-basic.wav` / `doodle-mono-basic.cas` |
| SG6 em blocos | `doodle-sg6.wav` / `doodle-sg6.cas` | `doodle-sg6-basic.wav` / `doodle-sg6-basic.cas` |

Na CG6, fundo azul, pontos da figura verdes, casas pintadas
e textos amarelos, cursor e erros vermelhos. Na RG6,
desenhos pretos sobre fundo branco (ponto, bloco cheio e
cruz de erro se distinguem pela forma). Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `doodle` | `$3196` |
| `doodle-basic` | `$3374` |
| `doodle-mono` | `$3188` |
| `doodle-mono-basic` | `$3366` |
| `doodle-sg6` | `$31F0` |
| `doodle-sg6-basic` | `$33CE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  viaja em UNPLOT até o ponto mais próximo, alterna para
  PLOT para pintar, apaga os erros restantes e fecha as
  figuras — cota de 3 pelo teclado (com erro pintado e
  apagado, diagonal, metade com vida extra), erros demais
  custando vida, pausa, cota 5, nível difícil e uma figura
  pelo joystick 1 até a derrota por erros:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
