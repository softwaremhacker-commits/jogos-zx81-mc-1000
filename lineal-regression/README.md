# Lineal Regression — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 321 da frente ZX 81 - MC 1000. Ajuste a reta
Y=A+BX aos 6 pontos do gráfico: incline, suba ou desça a
reta até ela passar perto de todos os pontos, como quem
traça a reta de regressão à mão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tuna and the
Dolphin”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Lineal Regression**, type-in **ZX81** de **Martyn
  Whitwood**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **48**;
- o corpo da edição confere a mecânica: calculadora de
  regressão linear no ZX-81 que, a partir de pares de
  números, relaciona x com y e y com x e dá os erros
  prováveis, o coeficiente de correlação e o erro padrão
  da estimativa.

Anti-duplicado: slug `lineal-regression`, variante
`linear-regression`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo das edições: Fire Brigade do
sumário de julho/agosto de 1982 é o Fire Escape já
convertido (p. 28), Cover the Box é o Shut the Box já
convertido, Compound Interest colide com o Interest
Calculation já convertido e Ol'Faithful é programa de
ZX80. A pasta reservada `cogitado-tuna-dolphin/` foi
renomeada para `lineal-regression/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 retas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O gráfico tem **6 pontos** (X de 0 a 9, Y de 0 a 18)
  gerados em torno de uma reta verdadeira escondida, com
  ruído. **O/P** inclina a sua reta (**B** de 0 a 3, em
  passos de 0,5), **A/Z** sobe/desce (**A** de 0 a 12) e
  **M** (ou fogo) confirma. A linha de informação mostra
  a equação atual (ex.: `Y=1+1.5X`), as tentativas e o
  tempo.
- O **erro total** é a soma das distâncias verticais da
  reta aos 6 pontos. Confirmar com erro dentro do limite
  do nível fecha a reta: **fácil** 45 s e erro até 10,
  **normal** 35 s e erro até 9, **difícil** 25 s e erro
  até 7. Os pontos são gerados até existir reta dentro
  do limite, então toda rodada tem solução.
- Erro grande gasta uma tentativa (**3**, ou **2** no
  difícil) e dá a dica: incline mais/menos ou suba/desça
  a reta. Sem tentativas ou sem tempo, a reta verdadeira
  é revelada no gráfico e perde-se uma vida.
- Reta boa vale 100 + 50 por nível + 20 por tentativa
  restante + segundos restantes − 5 por ponto de erro.
- **Cota:** 6 retas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, retas/cota e vidas.

## Adaptações declaradas

- A calculadora do original (que recebia pares digitados
  e imprimia as duas retas, correlação e erros) virou
  jogo de ajustar a reta aos pontos no gráfico, com erro
  total, limites por nível, tentativas com dica, relógio,
  vidas, cota, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o tema
  da regressão linear, a relação x/y e a ideia de medir o
  erro do ajuste.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/lineal-regression.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lineal-regression.wav` / `lineal-regression.cas` | `lineal-regression-basic.wav` / `lineal-regression-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lineal-regression-mono.wav` / `lineal-regression-mono.cas` | `lineal-regression-mono-basic.wav` / `lineal-regression-mono-basic.cas` |
| SG6 em blocos | `lineal-regression-sg6.wav` / `lineal-regression-sg6.cas` | `lineal-regression-sg6-basic.wav` / `lineal-regression-sg6-basic.cas` |

Na CG6, fundo azul, eixos e textos amarelos, pontos
vermelhos com centro amarelo e reta vermelha. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: o gráfico só é redesenhado quando
  a reta muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lineal-regression` | `$31A4` |
| `lineal-regression-basic` | `$3382` |
| `lineal-regression-mono` | `$31C7` |
| `lineal-regression-mono-basic` | `$33A5` |
| `lineal-regression-sg6` | `$326A` |
| `lineal-regression-sg6-basic` | `$3448` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os 6 pontos, procura a melhor reta por força bruta,
  ajusta A/B pelo teclado e pelo joystick 1 e fecha a
  cota de 6 retas, além de erro com a pior reta, tempo
  esgotado, pausa, cota 10, nível difícil e derrota por
  erros:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
