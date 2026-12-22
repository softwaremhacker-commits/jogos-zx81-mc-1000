# Least Squares Data Analysis with the ZX80/81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 437 da frente ZX 81 - MC 1000.
Análise de dados por mínimos quadrados:
ajustar a reta y = a x + b aos pontos.
O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Cyclists Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Least Squares Data Analysis with the
  ZX80/81**, type-in de **Alger Salt**, revista
  **SYNC**, vol. 2, n. 3, **maio/junho de 1982**,
  páginas **32–36**;
- programa ZX81/TS1000 de análise estatística:
  entra os pontos (x, y), calcula a reta de
  mínimos quadrados y = a x + b (inclinação e
  intercepto), lista os dados, desenha o
  gráfico e dá o coeficiente de correlação —
  não type-in só de Spectrum nem só de ZX80.

Anti-duplicado: slug
`least-squares-data-analysis`, título e fonte
revista+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): a inclinação da reta
  entre o ponto (0,3) e um segundo ponto; o
  intercepto dados a inclinação e o ponto de
  x = 3; a previsão y da reta a x + 4 num x dado;
  o resíduo (observado menos previsto); a soma
  dos quadrados de dois resíduos; a média de Y
  (soma dividida pelos pontos, exata); e a
  correlação r = 0,9d vezes 100.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas dos quadrados e da
  correlação. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é uma ferramenta de
  análise (entrada de até 20 pontos, menu,
  tabela, gráfico); virou partida solo curta:
  quiz de 4 cartões sobre inclinação,
  intercepto, previsão, resíduo, soma dos
  quadrados, média e correlação, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  original vêm o tema, a reta y = a x + b e a
  correlação.
- As contas usam valores inteiros redondos de
  exercício (ponto (0,3), intercepto 4 na
  previsão, resíduo 3 nos quadrados), declarados
  no enunciado de cada pergunta e na ajuda; o
  ponto decimal aparece como `.` na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/least-squares-data-analysis.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `least-squares-data-analysis.wav` / `.cas` | `least-squares-data-analysis-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `least-squares-data-analysis-mono.wav` / `.cas` | `least-squares-data-analysis-mono-basic.wav` / `.cas` |
| SG6 em blocos | `least-squares-data-analysis-sg6.wav` / `.cas` | `least-squares-data-analysis-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `least-squares-data-analysis` | `$3486` |
| `least-squares-data-analysis-basic` | `$3664` |
| `least-squares-data-analysis-mono` | `$34A9` |
| `least-squares-data-analysis-mono-basic` | `$3687` |
| `least-squares-data-analysis-sg6` | `$362A` |
| `least-squares-data-analysis-sg6-basic` | `$3808` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
