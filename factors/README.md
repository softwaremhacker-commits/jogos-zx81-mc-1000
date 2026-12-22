# Factors — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 332 da frente ZX 81 - MC 1000. O quadro mostra um
número composto e o resto a fatorar: escolha, entre os 4
cartões de primos, o primo que divide o resto, até o resto
chegar a 1 e a fatoração prima ficar completa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kite and the
Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Factors**, de **Jason Minett**, de Birkenhead, Merseyside,
  type-in da revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **31** (1K ZX-81);
- o corpo da edição confere a mecânica: Jason Minett enviou
  dois programas para calcular fatores — o primeiro encontra
  todos os fatores de um número dado e o segundo fornece os
  seus fatores primos; nos dois, a máquina aguarda um número
  e imprime as respostas.

Anti-duplicado: slug `factors`, título e variantes
`factor`/`factors` foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres (as buscas só
retornaram falsos positivos como Factorio e Kabuto Factory).
Candidatos descartados nas buscas: Cover the Box é o Shut the
Box já convertido, o Fire Brigade do sumário é o Fire Escape
no corpo, Paintpad/Clearance/Amaze/Pattern Maker são
Spectrum, e Alphabetical Sorting e Bowling já foram
convertidos. A pasta reservada `cogitado-kite-snake/` foi
renomeada para `factors/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números fatorados), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O quadro mostra o número a fatorar, o resto corrente, o
  tempo restante e os erros (E0/3 a E2/3). Embaixo, os painéis
  NUMERO e RESTA e a cadeia de primos já achados (exemplo da
  ajuda: 60 = 2X2X3X5), e os 4 cartões de primos ficam em
  grade 2x2, com moldura vermelha no cartão escolhido.
  **O/P** muda a coluna, **A/Z** muda a fileira e **M** (ou
  fogo) confirma o cartão. No joystick 1, as direções e o
  fogo fazem o mesmo.
- Primo certo divide o resto, entra na cadeia e vale **10
  pontos**; os cartões são refeitos a cada passo, sempre com
  pelo menos um primo que divide o resto. Completar a
  fatoração (resto 1) fecha o número.
- **Níveis:** fácil, número produto de 3 primos de 2, 3, 5 e
  7 (12 a 120), com 45 segundos; normal, 4 primos até 11 (60
  a 600), com 60 segundos; difícil, 5 primos até 13 (120 a
  1500), com 75 segundos.
- Cartão que não divide o resto é marcado com **X** e gasta
  uma tentativa, com nova chance no mesmo número. Na
  **terceira errada**, ou quando o **tempo esgota**, o resto
  é mostrado no quadro e custa uma vida.
- **Pontos:** cada primo certo vale 10; fechar o número vale
  80 mais o tempo restante em segundos, menos 20 por
  tentativa errada (mínimo 40).
- **Cota:** 6 números fatorados (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fatorados/cota e vidas.

## Adaptações declaradas

- Do original vêm os dois utilitários de cálculo: achar os
  fatores de um número e os seus fatores primos. A forma de
  jogo — o computador propõe o número em vez de o jogador
  entrar o número, primo escolhido entre 4 cartões, cadeia
  de primos, cartão errado marcado, tempo por número, níveis,
  vidas, pontos e bônus — é acréscimo do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/factors.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `factors.wav` / `factors.cas` | `factors-basic.wav` / `factors-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `factors-mono.wav` / `factors-mono.cas` | `factors-mono-basic.wav` / `factors-mono-basic.cas` |
| SG6 em blocos | `factors-sg6.wav` / `factors-sg6.cas` | `factors-sg6-basic.wav` / `factors-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `factors` | `$329F` |
| `factors-basic` | `$347D` |
| `factors-mono` | `$32BB` |
| `factors-mono-basic` | `$3499` |
| `factors-sg6` | `$337D` |
| `factors-sg6-basic` | `$355B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere o número e o resto, erra cartões de propósito,
  fatora o número em cadeia de primos, fecha a cota de 6 pelo
  teclado, joga uma rodada pelo joystick 1, fatora no difícil
  e perde as vidas errando cartões, além de cartão marcado,
  pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
